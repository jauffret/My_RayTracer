#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include "includes/Utils/Vectors.hpp"
#include "includes/RayTracer/FrameBuffer.hpp"
#include "includes/Utils/Int2.hpp"
#include "includes/Utils/Color.hpp"
#include "includes/RayTracer/Camera.hpp"
#include "includes/RayTracer/Ray.hpp"
#include "includes/RayTracer/Object.hpp"
#include "includes/RayTracer/Sphere.hpp"
#include "includes/RayTracer/Cylinder.hpp"
#include "includes/RayTracer/Plane.hpp"
#include "includes/Utils/Random.hpp"
#include "includes/Utils/ImGuiManager.hpp"
#include "includes/RayTracer/RayTracer.hpp"
#include "includes/Debug/DebugRenderer.hpp"
#include "includes/RayTracer/Material.hpp"
#include "includes/RayTracer/Materials/Diffuse.hpp"
#include "includes/RayTracer/Materials/Emissive.hpp"
#include "includes/RayTracer/Light.hpp"
#include "includes/RayTracer/DirectionalLight.hpp"
#include "includes/RayTracer/PointLight.hpp"
#include "includes/RayTracer/SpotLight.hpp"
#include "includes/RayTracer/Materials/BRDF.hpp"

// Variables globales
FrameBuffer* g_frameBuffer = nullptr;
Camera* g_camera = nullptr;
ImGuiManager* g_imguiManager = nullptr;
std::vector<std::shared_ptr<Object>> g_objects;
std::vector<std::shared_ptr<Light>> g_lights;
std::atomic<bool> g_isRendering(false); // État du rendu en cours
std::atomic<bool> g_stopRendering(false); // Indicateur pour arrêter le rendu en cours
std::atomic<int> g_framesToRender(100); // Nombre d'itérations pour le rendu
std::atomic<int> g_sectionSize(255); // Taille des sections pour le rendu parallèle
std::atomic<double> g_lastRenderTime(0.0f); // Temps du dernier rendu en secondes

// Fonction pour traiter les entrées (fermeture avec Echap)
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main() {
    // Initialisation de GLFW
    Random::init();

    if (!glfwInit()) {
        std::cerr << "Échec de l'initialisation de GLFW" << std::endl;
        return -1;
    }
    
    // Création de la fenêtre
    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Window", NULL, NULL);
    if (!window) {
        std::cerr << "Échec de la création de la fenêtre GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    
    // Définir le contexte actuel
    glfwMakeContextCurrent(window);
    
    int window_width, window_height;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &window_width, &window_height);

    // Création du buffer
    FrameBuffer buffer(window_width, window_height);
    g_frameBuffer = &buffer;

    // Création de la caméra (positionnée légèrement en arrière et en hauteur)
    Camera camera(Vec3(3.0f, 1.5f, 3.2f), Vec3(-0.6f, -1.8f, -1.0f), Vec3(0.0f, 1.0f, 0.0f), 70.0f, 8.0f / 6.0f, 0.1f, 1000.0f);
    g_camera = &camera;
    
    // Créer un tableau de pointeurs pour le stockage dans le user pointer de la fenêtre
    void** userData = new void*[2];
    userData[0] = &buffer;
    userData[1] = &camera;
    
    // Stocker les pointeurs dans le user pointer de la fenêtre
    glfwSetWindowUserPointer(window, userData);
    
    // Configurer le callback de redimensionnement en utilisant la nouvelle méthode statique de FrameBuffer
    glfwSetFramebufferSizeCallback(window, FrameBuffer::framebuffer_size_callback);
    
    // Initialiser ImGui
    g_imguiManager = new ImGuiManager(window);
    g_imguiManager->init();
    g_frameBuffer = &buffer;

    BRDF redDiffuse = BRDF(Color(1.0f, 0.1f, 0.1f), 0.4f, 1.0f);
    BRDF blueDiffuse = BRDF(Color(0.1f, 0.1f, 1.0f), 0.2f, 0.0f);
    Diffuse greenDiffuse = Diffuse(Color(0.1f, 1.0f, 0.1f));
    BRDF gold = BRDF(Color(0.992f, 0.941f, 0.708f), 0.1f, 1.0f);
    BRDF silver = BRDF(Color(0.75f, 0.75f, 0.75f), 0.3f, 1.0f);
    BRDF whiteDiffuse = BRDF(Color(0.1f, 0.1f, 0.1f), 0.8f, 0.0f);
    Emissive sunEmissive = Emissive(Color(1.0f, 1.0f, 1.0f), 2.0f);
    
    // Création des objets de la scène
    // Ajouter une sphère rouge au centre
    std::shared_ptr<Sphere> sphere1 = std::make_shared<Sphere>(Vec3(0.0f, 0.0f, -1.0f), 0.5f);
    sphere1->setMaterial(&whiteDiffuse);
    g_objects.push_back(sphere1);
    
    // Ajouter une sphère bleue à droite
    std::shared_ptr<Cylinder> sphere2 = std::make_shared<Cylinder>(Vec3(1.0f, 0.0f, -1.0f), Vec3(0.0f, 1.0f, 0.0f), 0.5f);
    sphere2->setMaterial(&blueDiffuse);
    g_objects.push_back(sphere2);
    
    // Ajouter une sphère verte à gauche
    std::shared_ptr<Sphere> sphere3 = std::make_shared<Sphere>(Vec3(-1.0f, 0.0f, -1.0f), 0.5f);
    sphere3->setMaterial(&gold);
    g_objects.push_back(sphere3);
    
    // Ajouter un plan gris comme sol
    std::shared_ptr<Plane> plane = std::make_shared<Plane>(Vec3(0.0f, -0.5f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    plane->setMaterial(&whiteDiffuse);
    g_objects.push_back(plane);

    // on ajoute ici une 10 aine de petites spheres au positions aléatoires autour des 3 sphere
    const int numSmallSpheres = 100;
    const float smallSphereRadius = 0.15f; // Petit rayon pour les sphères supplémentaires
    const float floorY = -0.5f; // Position Y du sol
    const float minDistance = 2.5f; // Distance minimale entre les centres des sphères
    const float positionRange = 4.0f; // Zone dans laquelle les sphères peuvent être placées

    // Stockage des positions des sphères existantes pour vérifier les collisions
    std::vector<Vec3> existingSpherePositions = {
        Vec3(0.0f, 0.0f, -1.0f),
        Vec3(1.0f, 0.0f, -1.0f),
        Vec3(-1.0f, 0.0f, -1.0f)
    };
    std::vector<float> existingSphereRadii = {0.5f, 0.5f, 0.5f};

    // Tableau des matériaux disponibles
    std::vector<Material*> availableMaterials = {
        &redDiffuse, 
        &blueDiffuse, 
        &greenDiffuse, 
        &whiteDiffuse,
        &gold,
        &silver,
        &sunEmissive
    };

    for (int i = 0; i < numSmallSpheres; ++i) {
        bool validPosition = false;
        Vec3 position;
        
        // Essayer de trouver une position valide sans collision
        int attempts = 0;
        while (!validPosition && attempts < 100) {
            // Générer une position aléatoire dans la plage spécifiée
            float x = Random::range(-positionRange, positionRange);
            float z = Random::range(-positionRange, positionRange);
            
            // Placer la sphère sur le sol en tenant compte de son rayon
            position = Vec3(x, floorY + smallSphereRadius, z);
            
            // Vérifier s'il y a collision avec les sphères existantes
            bool hasCollision = false;
            
            // Vérifier les collisions avec les sphères principales
            for (size_t j = 0; j < existingSpherePositions.size(); ++j) {
                float distance = (position - existingSpherePositions[j]).length();
                float minRequiredDistance = smallSphereRadius + existingSphereRadii[j];
                
                if (distance < minRequiredDistance * 1.1f) { // 10% de marge supplémentaire
                    hasCollision = true;
                    break;
                }
            }
            
            // Vérifier les collisions avec les petites sphères déjà créées
            for (size_t j = g_objects.size() - 1; j >= 4; --j) { // Commencer à partir des petites sphères déjà ajoutées
                std::shared_ptr<Sphere> otherSphere = std::dynamic_pointer_cast<Sphere>(g_objects[j]);
                if (otherSphere) {
                    float distance = (position - otherSphere->getPosition()).length();
                    float minRequiredDistance = smallSphereRadius + otherSphere->getRadius();
                    
                    if (distance < minRequiredDistance * 1.1f) { // 10% de marge supplémentaire
                        hasCollision = true;
                        break;
                    }
                }
            }
            
            if (!hasCollision) {
                validPosition = true;
            }
            
            attempts++;
        }
        
        // Si on a trouvé une position valide, créer la sphère
        if (validPosition) {
            // Choisir un matériau aléatoire parmi les disponibles
            int materialIndex = Random::range(0, static_cast<int>(availableMaterials.size() - 1));
            Material* randomMaterial = availableMaterials[materialIndex];
            
            // Créer la sphère
            std::shared_ptr<Sphere> smallSphere = std::make_shared<Sphere>(position, smallSphereRadius);
            smallSphere->setMaterial(randomMaterial);
            g_objects.push_back(smallSphere);
        }
    }
    

    std::shared_ptr<DirectionalLight> sun = std::make_shared<DirectionalLight>(
        Vec3(-0.5f, -1.0f, -0.3f),  // Direction de la lumière
        Color(1.0f, 1.0f, 1.0f),    // Couleur blanche
        1.0f                        // Intensité
    );
    g_lights.push_back(sun);

    std::shared_ptr<PointLight> light = std::make_shared<PointLight>(
        Vec3(-0.5f, 1.0f, -0.3f),  // Position de la lumière
        Color(1.0f, 0.5f, 0.5f),    // Couleur légèrement jaunâtre pour simuler la lumière du soleil
        1.0f                        // Intensité
    );
    g_lights.push_back(light);
    

    std::shared_ptr<PointLight> additionalLight = std::make_shared<PointLight>(
        Vec3(0.5f, 1.0f, -0.3f),
        Color(0.5f, 1.0f, 0.5f),
        0.5f
    );
    g_lights.push_back(additionalLight);

    // SpotLight ne fonctionnent pas encore
    // std::shared_ptr<SpotLight> spot = std::make_shared<SpotLight>(
    //     Vec3(0.0f, 2.0f, 0.0f),     // Position de la lumière (centrée au-dessus de la scène)
    //     Vec3(0.0f, -1.0f, 0.0f),    // Direction de la lumière (vers le bas)
    //     Color(1.0f, 1.0f, 1.0f),    // Couleur blanche
    //     5.0f,                       // Intensité augmentée
    //     3.141592 / 3.0,            // Angle de coupure (60 degrés - plus large)
    //     3.141592 / 4.0,            // Angle de transition (45 degrés)
    //     0.1f                        // Rayon physique de la source lumineuse
    // );
    // g_lights.push_back(spot);

    // Boucle principale
    while (!glfwWindowShouldClose(window)) {
        // Traitement des entrées
        processInput(window);
        
        // Commencer une nouvelle frame ImGui
        g_imguiManager->newFrame();
        
        // Creer une fenetre ImGui pour les controles
        ImGui::Begin("Ray Tracer Controls");
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
        ImGui::Text("Frames rendus: %d", buffer.getNumberOfFrames());
        ImGui::Text("Dernier temps de rendu: %.2f secondes", g_lastRenderTime.load());
        
        // Utiliser une variable temporaire pour le slider ImGui (qui ne peut pas utiliser directement std::atomic)
        int tempFramesToRender = g_framesToRender.load();
        if (ImGui::SliderInt("Samples", &tempFramesToRender, 1, 1000)) {
            g_framesToRender.store(tempFramesToRender);
        }

        int tempSectionSize = g_sectionSize.load();
        if (ImGui::SliderInt("Section Size", &tempSectionSize, 16, 255)) {
            g_sectionSize.store(tempSectionSize);
        }
        
        // Sélection du facteur de résolution (x1, x2, x4, x8)
        static int currentFactor = 0; // 0=x1, 1=x2, 2=x4, 3=x8
        static const char* factorLabels[] = { "x1", "x2", "x4", "x8" };
        static const int factorValues[] = { 1, 2, 4, 8 };
        
        if (ImGui::Combo("Résolution", &currentFactor, factorLabels, IM_ARRAYSIZE(factorLabels))) {
            // Lorsque l'utilisateur change la résolution
            buffer.setFactor(factorValues[currentFactor]);
            // Redimensionner le buffer avec le nouveau facteur
            int window_width, window_height;
            glfwGetFramebufferSize(window, &window_width, &window_height);
            buffer.resize(window_width / factorValues[currentFactor], window_height / factorValues[currentFactor]);
            buffer.clear(Color(0.0f, 0.0f, 0.0f, 1.0f));
        }
        
        // Ajout d'un bouton pour lancer le rendu
        if (ImGui::Button("Render") && !g_isRendering.load()) {
            // Clear du buffer avant de commencer le rendu
            buffer.clear(Color(0.0f, 0.0f, 0.0f, 1.0f)); // Effacer le buffer avant de commencer le rendu
            // Lancer le rendu dans un thread séparé
            std::thread([iterations = g_framesToRender.load(), sectionSize = g_sectionSize.load()]() {
                g_isRendering.store(true);
                
                // Mesurer le temps de début du rendu
                auto startTime = std::chrono::high_resolution_clock::now();
                
                // Utiliser une copie locale de la valeur pour éviter les problèmes de concurrence
                // Appel à la fonction RayTracingLoop définie dans notre nouveau module
                ::RayTracingLoop(iterations, sectionSize);
                
                // Mesurer le temps de fin du rendu et calculer la durée
                auto endTime = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> duration = endTime - startTime;
                g_lastRenderTime.store(duration.count());
                
                g_isRendering.store(false);
                
                // Réinitialiser le flag d'arrêt après la fin du rendu
                g_stopRendering.store(false);
            }).detach(); // Détacher le thread pour qu'il s'exécute en arrière-plan
        }
        
        // Afficher l'état du rendu et le bouton d'arrêt
        if (g_isRendering.load()) {
            ImGui::SameLine();
            ImGui::Text("Rendering...");
            
            // Ajouter le bouton Stop Rendering qui n'est actif que pendant le rendu
            if (ImGui::Button("Stop Rendering")) {
                g_stopRendering.store(true);
            }
        }
        
        // Options de débogage visuel
        ImGui::Separator();
        ImGui::Text("Debug Options:");
        
        // Bouton pour activer/désactiver le débogage visuel
        bool debugEnabled = DebugRenderer::getInstance().isEnabled();
        if (ImGui::Checkbox("Show Debug Overlays", &debugEnabled)) {
            DebugRenderer::getInstance().setEnabled(debugEnabled);
        }
        
        // Bouton pour effacer tous les éléments de debug
        if (ImGui::Button("Clear Debug Overlays")) {
            DebugRenderer::getInstance().clear();
        }
        
        ImGui::End();

        buffer.sendBuffer();
        
        // Render debug overlays
        int windowWidth, windowHeight;
        glfwGetFramebufferSize(window, &windowWidth, &windowHeight);
        DebugRenderer::getInstance().render(windowWidth, windowHeight);
        
        // Rendu de l'interface ImGui
        g_imguiManager->render();
        
        // Échange des buffers et traitement des événements
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Réinitialiser les pointeurs globaux avant de détruire les objets
    delete g_imguiManager;
    g_imguiManager = nullptr;
    g_frameBuffer = nullptr;
    g_camera = nullptr;
    g_objects.clear();
    
    // Nettoyage
    glfwTerminate();
    return 0;
}
