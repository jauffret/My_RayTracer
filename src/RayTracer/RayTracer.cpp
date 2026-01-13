#include "RayTracer/RayTracer.hpp"
#include "RayTracer/Camera.hpp"
#include "RayTracer/FrameBuffer.hpp"
#include "Utils/Random.hpp"
#include "RayTracer/Ray.hpp"
#include "Debug/DebugRenderer.hpp"
#include <thread>
#include <mutex>
#include <limits>
#include <algorithm>

std::mutex g_bufferMutex;

Color ray_color(const Ray& ray, int depth) {
    // Chercher l'intersection la plus proche
    HitInfo closestHit;
    closestHit.hit = false;
    closestHit.distance = std::numeric_limits<double>::max();

    // Parcourir tous les objets pour trouver l'intersection la plus proche
    for (const auto& object : g_objects) {
        HitInfo hitInfo;
        if (object->intersect(ray, hitInfo) && hitInfo.distance < closestHit.distance) {
            closestHit = hitInfo;
        }
    }
    
    // Si on a touché un objet
    if (closestHit.hit) {

        if (closestHit.material->getType() == MaterialType::EMISSIVE) {
            // Si le matériau est émissif, retourner sa couleur
            return closestHit.material->indirectColor(
                ray,
                closestHit.point,
                closestHit.normal,
                closestHit.material->getAlbedo(),
                closestHit.material->getAlbedo()
            );
        }

        // Limite de profondeur de récursion pour éviter les boucles infinies
        if (depth >= 6) {
            // Si on atteint la profondeur maximale, retourner la couleur de base
            return closestHit.material->getAlbedo() * 0.0f;
        }
        
        // Calculer l'éclairage direct (direct illumination)
        Color directColor = Color(0.0f, 0.0f, 0.0f, 1.0f);
        
        // Pour chaque lumière, calculer sa contribution
        for (const auto& light : g_lights) {
            // Obtenir les informations d'éclairage pour cette lumière
            LightHitInfo lightInfo;
            if (light->illuminate(closestHit.point, lightInfo)) {
                // Créer un rayon d'ombre (shadow ray) du point vers la lumière
                Ray shadowRay(closestHit.point, lightInfo.direction);
                
                // Vérifier s'il y a un objet entre le point et la lumière
                bool inShadow = false;
                for (const auto& object : g_objects) {
                    HitInfo shadowHit;
                    if (object->intersect(shadowRay, shadowHit)) {
                        // Si la distance à l'objet est inférieure à la distance à la lumière,
                        // alors le point est dans l'ombre pour cette lumière
                        if (shadowHit.distance < lightInfo.distance) {
                            inShadow = true;
                            break;
                        }
                    }
                }
                
                // Si le point n'est pas dans l'ombre, ajouter la contribution de la lumière
                // en utilisant un modèle d'éclairage lambertien simple
                if (!inShadow) {
                    directColor += closestHit.material->directColor(
                        closestHit.point,
                        closestHit.normal,
                        ray,
                        lightInfo.direction,
                        lightInfo.distance,
                        lightInfo.color * lightInfo.intensity
                    );
                }
            }
        }
        
        // Calculer l'éclairage indirect (indirect illumination)
        Ray indirectRay = closestHit.material->indirectRay(ray, closestHit.point, closestHit.normal);
        Color indirectColor = ray_color(indirectRay, depth + 1);

        Color reflectionColor(0.0f, 0.0f, 0.0f, 1.0f);
        if (depth <= 3) {
            Ray reflectionRay = closestHit.material->reflectionRay(ray, closestHit.point, closestHit.normal);
            reflectionColor = ray_color(reflectionRay, depth + 1);
        }

        // Combiner l'éclairage direct et indirect
        Color indirectContrib = closestHit.material->indirectColor(ray, closestHit.point, closestHit.normal, indirectColor, reflectionColor);
        return directColor + indirectContrib;
    }
    
    //return Color(0.0f, 0.0f, 0.0f, 1.0f); // Couleur noire par défaut

    // Si aucun objet n'est touché, retourner la couleur du ciel (dégradé)
    Vec3 unit_direction = ray.getDirection().normalized();
    double a = 0.5f * (unit_direction.y + 1.0f);

    return Color(
        (1.0f - a) * 1.0f + a * 0.5f,  // R
        (1.0f - a) * 1.0f + a * 0.7f,  // G
        (1.0f - a) * 1.0f + a * 1.0f   // B
    );
}

void RayTracingLoop(int iterations, int size_per_thread) {
    // Verrouiller le mutex pour protéger l'accès au buffer pendant le ray tracing
    std::lock_guard<std::mutex> lock(g_bufferMutex);
    
    // Configuration du viewport pour le ray tracing
    const double viewport_height = 2.0f;
    const double viewport_width = viewport_height * g_camera->getAspectRatio();

    // Vecteurs définissant le viewport dans l'espace 3D
    const Vec3 viewport_u(viewport_width, 0.0f, 0.0f);  // Vecteur horizontal
    const Vec3 viewport_v(0.0f, -viewport_height, 0.0f); // Vecteur vertical (inversé car Y+ est vers le haut)

    // Calcul du déplacement par pixel
    const Vec3 pixel_delta_u = viewport_u / static_cast<double>(g_frameBuffer->getWidth() - 1);
    const Vec3 pixel_delta_v = viewport_v / static_cast<double>(g_frameBuffer->getHeight() - 1);

    // Distance focale (utiliser 1.0 comme valeur par défaut)
    const double focal_length = 1.0f;
    
    // Calcul du coin supérieur gauche du viewport
    const Vec3 viewport_upper_left = g_camera->getPosition() - 
                                    Vec3(0.0f, 0.0f, focal_length) - 
                                    viewport_u / 2.0f - 
                                    viewport_v / 2.0f;
                                    
    // Position du premier pixel (coin supérieur gauche + décalage d'un demi-pixel)
    const Vec3 pixel00_loc = viewport_upper_left + 0.5f * (pixel_delta_u + pixel_delta_v);

    // Mutex pour protéger l'accès au buffer
    std::mutex buffer_mutex;
    
    // Déterminer le nombre de threads à utiliser (nombre de cœurs disponibles)
    unsigned int num_threads = std::thread::hardware_concurrency();
    // S'assurer qu'on a au moins 2 threads
    num_threads = std::max(2u, num_threads);
    
    // Calculer la taille de chaque section (nombre de lignes par thread)
    int width = g_frameBuffer->getWidth();
    int height = g_frameBuffer->getHeight();
    int section_height = size_per_thread;  // Hauteur fixe pour chaque tâche
    int section_width = size_per_thread;  // Largeur fixe pour chaque tâche

    // S'assurer que la section ne dépasse pas la taille de l'image
    section_height = std::min(section_height, height);
    section_width = std::min(section_width, width);
    // S'assurer que la section est au moins de 16 pixels
    section_height = std::max(section_height, 16);
    section_width = std::max(section_width, 16);

    
    // Fonction de rendu pour une section de l'image
    auto render_section = [&](const Int2& start, const Int2& end, int iterations) {

        int factor = g_frameBuffer->getFactor();

        // Instancie un Rectangle de Debug pour cette section
        auto rectangleID = DebugRenderer::getInstance().addRectangle(
            start * factor, end * factor,
            Color(0.0f, 1.0f, 0.0f, 0.5f), // Vert semi-transparent
            0.0f // Permanent
        );

        // Traiter toutes les lignes de cette section
        for (int j = start.y; j < end.y && j < g_frameBuffer->getHeight(); j++) {
            // Pour chaque pixel de la ligne
            for (int i = start.x; i < end.x && i < g_frameBuffer->getWidth(); i++) {
                Color accumulated_color(0.0f, 0.0f, 0.0f, 1.0f);
                
                // Effectuer plusieurs itérations pour le ray tracing
                for (int k = 0; k < iterations; k++) {
                    // Utiliser la méthode generateRay de la caméra pour créer le rayon
                    const Ray ray = g_camera->generateRay(
                        static_cast<double>(i) / static_cast<double>(g_frameBuffer->getWidth() - 1),
                        static_cast<double>(j) / static_cast<double>(g_frameBuffer->getHeight() - 1)
                    );
                    
                    // Calculer la couleur pour ce rayon
                    accumulated_color += ray_color(ray);
                }
                
                // Moyenne des couleurs accumulées
                accumulated_color /= static_cast<double>(iterations);
                
                // Mettre à jour le buffer avec un mutex pour éviter les conflits d'accès
                {
                    std::lock_guard<std::mutex> lock(buffer_mutex);
                    g_frameBuffer->setPixel(Int2(i, j), accumulated_color);
                }
                
                if (g_stopRendering.load()) {
                    break;
                }
            }
            
            if (g_stopRendering.load()) {
                break;
            }
        }

        DebugRenderer::getInstance().removeRectangle(rectangleID);

    };
    
    // Créer une file de tâches (sections à rendre)
    struct RenderTask {
        Int2 start;
        Int2 end;
    };
    
    std::vector<RenderTask> tasks;
    
    // Diviser l'image en petites sections et créer les tâches
    for (int y = 0; y < height; y += section_height) {
        for (int x = 0; x < width; x += section_width) {
            int end_y = std::min(y + section_height, height);
            int end_x = std::min(x + section_width, width);
            tasks.push_back({Int2(x, y), Int2(end_x, end_y)});
        }
    }
    
    // Variable pour suivre l'index de la prochaine tâche à traiter
    std::atomic<size_t> next_task_index(0);
    
    // Réinitialiser l'indicateur d'arrêt
    g_stopRendering.store(false);
    
    // Créer et lancer les threads
    std::vector<std::thread> threads;
    for (unsigned int t = 0; t < num_threads; t++) {
        threads.emplace_back([&, t]() {
            // Générer une couleur unique pour ce thread basée sur son ID
            Color threadColor(
                0.1f + 0.8f * ((t * 123) % 255) / 255.0f,
                0.1f + 0.8f * ((t * 45) % 255) / 255.0f,
                0.1f + 0.8f * ((t * 67) % 255) / 255.0f,
                1.0f
            );

            // Chaque thread prend des tâches jusqu'à ce qu'il n'y en ait plus
            while (!g_stopRendering.load()) {
                // Obtenir l'index de la prochaine tâche de manière atomique
                size_t task_index = next_task_index.fetch_add(1);
                
                // Vérifier si toutes les tâches ont été traitées
                if (task_index >= tasks.size()) {
                    break;
                }
                
                // Traiter la tâche
                const RenderTask& task = tasks[task_index];
                
                render_section(task.start, task.end, iterations);
            }
        });
    }
    
    // Attendre que tous les threads terminent
    for (auto& thread : threads) {
        thread.join();
    }
    
    g_frameBuffer->addFrame();
}
