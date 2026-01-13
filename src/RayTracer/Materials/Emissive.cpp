#include "../includes/RayTracer/Materials/Emissive.hpp"

Emissive::Emissive(const Color& albedo, double emissionStrength)
    : Material(albedo, 0.0, 0.0, 1.0, 0.0, albedo, emissionStrength, MaterialType::EMISSIVE)
{
    // Constructeur avec liste d'initialisation
}

Color Emissive::indirectColor([[maybe_unused]] const Ray& ray, 
               [[maybe_unused]] const Vec3& hitPoint, 
               [[maybe_unused]] const Vec3& normal, 
               [[maybe_unused]] const Color& indirectCol,
               [[maybe_unused]] const Color& reflectionCol) const
{
    return m_albedo * m_emissionStrength;
}
