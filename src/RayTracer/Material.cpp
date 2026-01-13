#include "../includes/RayTracer/Material.hpp"
#include "../includes/RayTracer/Ray.hpp"
#include "../includes/Utils/Random.hpp"

Material::Material(
    const Color& albedo,
    [[maybe_unused]] double transparency,
    [[maybe_unused]] double refractiveIndex,
    double roughness,
    double metallic,
    const Color& emissionColor,
    double emissionStrength,
    MaterialType type)
    : m_albedo(albedo),
      m_roughness(roughness),
      m_metallic(metallic),
      m_emissionColor(emissionColor),
      m_emissionStrength(emissionStrength),
      m_type(type)
{
    // Constructeur avec liste d'initialisation
}

Material::~Material()
{
    // Destructeur vide
}

Color Material::indirectColor([[maybe_unused]] const Ray& ray, [[maybe_unused]] const Vec3& hitPoint, [[maybe_unused]] const Vec3& normal, [[maybe_unused]] const Color& indirectCol, [[maybe_unused]] const Color& reflectionCol) const
{
    return m_albedo;
}

Ray Material::indirectRay([[maybe_unused]] const Ray& ray, const Vec3& hitPoint, const Vec3& normal) const
{
    Vec3 direction = (normal + Random::getVec3OnUnitSphere()).normalized();

    // ajoute un Bias pour éviter les auto-intersections
    Vec3 biasedHitPoint = hitPoint + normal * 0.001f;
    
    return Ray(biasedHitPoint, direction);
}

Color Material::directColor([[maybe_unused]] const Vec3& hitPoint, [[maybe_unused]] const Vec3& normal, [[maybe_unused]] const Ray& incidentRay, [[maybe_unused]] const Vec3& lightDir, [[maybe_unused]] const double& lightDist, [[maybe_unused]] const Color& lightCol) const
{
    return Color(0, 0, 0, 1);
}

Ray Material::reflectionRay(const Ray& ray, const Vec3& hitPoint, const Vec3& normal) const
{
    // Perfect reflection direction
    Vec3 reflectDir = (ray.getDirection() - 2 * normal * (ray.getDirection().dot(normal))).normalized();

    // Add roughness: blend with random direction on unit sphere
    if (m_roughness > 0.0) {
        Vec3 randomDir = (reflectDir + Random::getVec3OnUnitSphere() * m_roughness).normalized();
        reflectDir = randomDir;
    }

    return Ray(hitPoint + normal * 0.001f, reflectDir);
}

Color Material::emit() const
{
    return m_emissionColor * m_emissionStrength;
}

// Getters et setters
Color Material::getAlbedo() const
{
    return m_albedo;
}

void Material::setAlbedo(const Color& albedo)
{
    m_albedo = albedo;
}

double Material::getMetallic() const
{
    return m_metallic;
}

void Material::setMetallic(double metallic)
{
    m_metallic = metallic;
}

double Material::getRoughness() const
{
    return m_roughness;
}

void Material::setRoughness(double roughness)
{
    m_roughness = roughness;
}

Color Material::getEmissionColor() const
{
    return m_emissionColor;
}

void Material::setEmissionColor(const Color& emissionColor)
{
    m_emissionColor = emissionColor;
}

double Material::getEmissionStrength() const
{
    return m_emissionStrength;
}

void Material::setEmissionStrength(double emissionStrength)
{
    m_emissionStrength = emissionStrength;
}

MaterialType Material::getType() const
{
    return m_type;
}

void Material::setType(MaterialType type)
{
    m_type = type;
}

// Méthodes pour gérer les flags de type de matériau
bool Material::hasType(MaterialType type) const
{
    return (m_type & type) != 0;
}

void Material::addType(MaterialType type)
{
    m_type = static_cast<MaterialType>(m_type | type);
}

void Material::removeType(MaterialType type)
{
    m_type = static_cast<MaterialType>(m_type & ~type);
}

void Material::clearTypes()
{
    m_type = MaterialType::NONE;
}
