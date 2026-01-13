#include "../includes/RayTracer/Materials/BRDF.hpp"
#include "../includes/RayTracer/Camera.hpp"
#include "../includes/Utils/MaterialUtils.hpp"

extern Camera* g_camera;

BRDF::BRDF(const Color& albedo, 
         double roughness,
         double metallic)
    : Material(albedo, 0.0, 0.0, roughness, metallic, Color(0,0,0), 0.0, MaterialType::DIFFUSE)
{
    // Constructeur avec liste d'initialisation
}

Color BRDF::indirectColor(const Ray& incidentRay, 
                const Vec3& hitPoint, 
                const Vec3& normal, 
                const Color& indirectCol,
                const Color& reflectionCol) const
{
    // Récupérer les vecteurs nécessaires
    Vec3 viewDir = -incidentRay.getDirection().normalized();
    // Paramètres de matériau
    float roughness = static_cast<float>(m_roughness);
    float metallic = static_cast<float>(m_metallic);
    
    // Pour éviter la division par zéro et les artefacts
    roughness = std::max(0.01f, roughness);
    
    // Facteurs de base pour le modèle PBR
    float NdotV = clamp(normal.dot(viewDir), 0.0001, 1.0);
    
    // -------- Calcul du facteur de Fresnel --------
    // Pour les matériaux métalliques, F0 est basé sur l'albedo
    // Pour les diélectriques (non-métaux), F0 est environ 0.04
    Color F0 = lerp(Color(0.04f, 0.04f, 0.04f), m_albedo, metallic);
    
    // Calcul du facteur de Fresnel directement à partir du viewDir et de la normale
    float fresnelFactor = SchlickFresnel(NdotV);
    
    Color F = F0 + (Color(1.0f, 1.0f, 1.0f) - F0) * fresnelFactor;
    
    // -------- Partie diffuse (éclairage ambiant) --------
    // Pour les métaux, la composante diffuse est réduite à zéro (les métaux n'ont pas de diffusion sous la surface)
    // Pour les non-métaux, l'albedo détermine la couleur diffuse
    Color diffuse = m_albedo * indirectCol * (1.0f - metallic);
    
    // -------- Partie spéculaire (réflexion) --------
    // Pour les métaux, la réflexion est teintée par l'albedo
    // Pour les non-métaux, la réflexion reste majoritairement blanche mais d'intensité réduite
    
    // Facteur d'atténuation de la réflexion basé sur la rugosité
    // Plus la surface est rugueuse, plus la réflexion est atténuée
    float reflectionFactor = 1.0f - roughness * 0.5f;
    
    // Pour les métaux, teintons la réflexion avec l'albedo
    // Pour les non-métaux, gardons la réflexion blanche mais atténuée par F
    Color modifiedReflection;
    if (metallic > 0.0f) {
        // Interpolation entre la réflexion pure et la réflexion teintée par l'albedo
        modifiedReflection = lerp(reflectionCol, reflectionCol * m_albedo, metallic);
    } else {
        modifiedReflection = reflectionCol;
    }
    
    // Application du facteur de Fresnel à la réflexion
    Color specular = modifiedReflection * F * reflectionFactor;
    
    Color oneMinusF = Color(1.0f, 1.0f, 1.0f) - F;

    // Le terme diffus est modulé par oneMinusF pour conserver l'énergie
    Color finalColor = diffuse * oneMinusF + specular;
    
    return finalColor;
}

Ray BRDF::reflectionRay(const Ray& incidentRay, 
                    const Vec3& hitPoint, 
                    const Vec3& normal) const
{
    Vec3 viewDir = -incidentRay.getDirection().normalized();

    // Calculer la direction de réflexion parfaite
    Vec3 perfectReflection = incidentRay.getDirection() - 2.0f * normal * (incidentRay.getDirection().dot(normal));
    perfectReflection = perfectReflection.normalized();
    
    // Si la rugosité est très faible, utiliser la réflexion parfaite
    if (m_roughness < 0.001)
        return Ray(hitPoint, perfectReflection);
    
    // Déterminer l'intensité de la perturbation basée sur la rugosité
    // Plus la rugosité est élevée, plus la perturbation est forte
    double roughnessFactor = m_roughness * m_roughness;
    
    // Génération d'une direction aléatoire dans l'hémisphère orientée autour de la réflexion parfaite
    // On crée un repère local où l'axe Z est la direction de réflexion parfaite
    Vec3 tangent, bitangent;
    
    // Choisir un vecteur non-colinéaire à perfectReflection pour créer la tangente
    if (fabs(perfectReflection.x) < 0.9)
        tangent = Vec3(1, 0, 0).cross(perfectReflection).normalized();
    else
        tangent = Vec3(0, 1, 0).cross(perfectReflection).normalized();
        
    bitangent = perfectReflection.cross(tangent);
    
    // Générer une perturbation aléatoire (distribution de loi en cosinus)
    // Plus la rugosité est élevée, plus la perturbation s'éloigne de la réflexion parfaite
    Vec3 randomVec = Random::getVec3OnUnitSphere();
    
    // Orienter la perturbation vers la réflexion (hémisphère orientée selon perfectReflection)
    if (randomVec.dot(perfectReflection) < 0.0)
        randomVec = -randomVec;
    
    // On ajoute un fresnel pour ameliorer la reflection sur les angles extrêmes
    double fresnel = SchlickFresnel(normal.dot(viewDir));

    // Interpoler entre la réflexion parfaite et la direction aléatoire selon la rugosité
    Vec3 finalDirection = perfectReflection.lerp(randomVec, std::max(roughnessFactor - fresnel, 0.0));
    finalDirection = finalDirection.normalized();
    
    // Assurer que la direction reste dans le bon hémisphère (au-dessus de la surface)
    if (finalDirection.dot(normal) < 0.0) {
        // Si la direction pointe sous la surface, la réfléchir par rapport à la surface
        finalDirection = finalDirection - 2.0f * normal * (finalDirection.dot(normal));
    }

    return Ray(hitPoint, finalDirection);
}

Color BRDF::directColor([[maybe_unused]] const Vec3& hitPoint, 
                const Vec3& normal,
                const Ray& incidentRay,
                const Vec3& lightDir,
                [[maybe_unused]] const double& lightDist,
                const Color& lightCol) const
{
    // Récupérer les vecteurs nécessaires
    Vec3 viewDir = -incidentRay.getDirection().normalized();
    Vec3 halfDir = (lightDir + viewDir).normalized();
    
    // Angles utilisés dans les calculs
    float NdotL = clamp(normal.dot(lightDir), 0.0, 1.0);
    float NdotV = clamp(normal.dot(viewDir), 0.0, 1.0);
    float NdotH = clamp(normal.dot(halfDir), 0.0, 1.0);
    float VdotH = clamp(viewDir.dot(halfDir), 0.0, 1.0);
    
    // Valeurs de rugosité et métallicité provenant des propriétés du matériau
    float roughness = static_cast<float>(m_roughness);
    float metallic = static_cast<float>(m_metallic);
    
    // Pour éviter la division par zéro et les artefacts
    roughness = std::max(0.01f, roughness);
    
    // -------- Partie diffuse - Diffuse Disney --------
    float energyFactor = lerp(0.0f, 0.5f, roughness);
    float fd90 = energyFactor + 2.0f * VdotH * VdotH * roughness;
    
    // Fresnel pour la diffusion
    float FL = SchlickFresnel(NdotL);
    float FV = SchlickFresnel(NdotV);
    
    // Partie diffuse
    float diffuseTerm = (1.0f + (fd90 - 1.0f) * FL) * (1.0f + (fd90 - 1.0f) * FV);
    Color diffuse = m_albedo * lightCol * NdotL * diffuseTerm * (1.0f - metallic);
    
    // -------- Partie spéculaire - Cook-Torrance --------
    // 1. Distribution (GGX/Trowbridge-Reitz)
    float alpha = roughness * roughness;
    float alphaSq = alpha * alpha;
    float denom = NdotH * NdotH * (alphaSq - 1.0f) + 1.0f;
    float D = alphaSq / (M_PI * denom * denom);
    
    // 2. Géométrie (Smith GGX)
    float k = ((roughness + 1.0f) * (roughness + 1.0f)) / 8.0f;
    float G1_L = NdotL / (NdotL * (1.0f - k) + k);
    float G1_V = NdotV / (NdotV * (1.0f - k) + k);
    float G = G1_L * G1_V;
    
    // 3. Fresnel (Schlick)
    Color F0 = lerp(Color(0.04, 0.04, 0.04), m_albedo, metallic);
    Color F = F0 + (Color(1.0, 1.0, 1.0) - F0) * pow(1.0f - VdotH, 5.0f);
    
    // Combinaison des termes pour obtenir la BRDF spéculaire de Cook-Torrance
    Color specular = (F * D * G) / (4.0f * NdotL * NdotV + 0.001f);
    
    // Combinaison des composantes diffuse et spéculaire
    return (diffuse + specular * lightCol * NdotL);
}
