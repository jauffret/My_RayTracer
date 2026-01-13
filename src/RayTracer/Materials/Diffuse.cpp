#include "../includes/RayTracer/Materials/Diffuse.hpp"
#include "../includes/RayTracer/Camera.hpp"
#include "../includes/Utils/MaterialUtils.hpp"

extern Camera* g_camera;

Diffuse::Diffuse(const Color& albedo)
    : Material(albedo, 0.0, 0.0, 0.0, 0.0, Color(0,0,0), 0.0, MaterialType::DIFFUSE)
{
    // Constructeur avec liste d'initialisation
}

Color Diffuse::indirectColor(const Ray& ray, 
                [[maybe_unused]]const Vec3& hitPoint, 
                const Vec3& normal, 
                const Color& indirectCol,
                const Color& reflectionCol) const
{

    Vec3 viewDir = (g_camera->getPosition() - hitPoint).normalized();

    // Calculer le terme de Fresnel pour déterminer la réflectivité en fonction de l'angle
    float fresnelFactor = FresnelTerm(viewDir, normal);
    
    // La couleur finale est la somme de la contribution diffuse et réfléchie
    return reflectionCol * clamp(fresnelFactor, 0.05f, 1.0f);
}

Color Diffuse::directColor([[maybe_unused]] const Vec3& hitPoint, 
                const Vec3& normal,
                const Ray& incidentRay,
                const Vec3& lightDir,
                [[maybe_unused]] const double& lightDist,
                const Color& lightCol) const
{
    // Lambertian diffuse
    double dot = std::max(0.0, normal.dot(lightDir));
    Color diffuse = m_albedo * lightCol * dot;

    // Simple specular (Blinn-Phong)
    Vec3 viewDir = -incidentRay.getDirection().normalized();
    Vec3 halfDir = (lightDir + viewDir).normalized();
    double specAngle = std::max(0.0, normal.dot(halfDir));
    double shininess = 600.0; // Hardcoded shininess
    Color specular = lightCol * std::pow(specAngle, shininess) * 0.5; // 0.5 = specular strength

    return diffuse + specular;
}
