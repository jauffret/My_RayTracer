#include "../includes/RayTracer/DirectionalLight.hpp"
#include "../includes/Utils/Math.hpp"
#include <limits>

DirectionalLight::DirectionalLight() : Light(), m_direction(0.0f, -1.0f, 0.0f) {}

DirectionalLight::DirectionalLight(const Vec3& direction, const Color& color, double intensity)
    : Light(Vec3(0.0f, 0.0f, 0.0f), color, intensity), m_direction(direction.normalized()) {}

DirectionalLight::~DirectionalLight() {}

bool DirectionalLight::intersect(const Ray& ray, LightHitInfo& hitInfo) const {
    // Une lumière directionnelle n'a pas de position physique réelle et ne peut pas être intersectée
    // par un rayon de manière traditionnelle, on retourne donc toujours false.
    (void)ray;
    (void)hitInfo;
    return false;
}

bool DirectionalLight::illuminate(const Vec3& point, LightHitInfo& hitInfo) const {
    // Pour une lumière directionnelle, la direction est constante quel que soit le point
    hitInfo.hit = true;
    hitInfo.distance = std::numeric_limits<double>::infinity(); // Distance infinie
    hitInfo.point = point;
    hitInfo.direction = -m_direction; // La direction d'éclairage est l'opposé de la direction de la lumière
    hitInfo.color = m_color;
    hitInfo.intensity = m_intensity; // Pas d'atténuation avec la distance pour une lumière directionnelle
    
    return true;
}

const Vec3& DirectionalLight::getDirection() const {
    return m_direction;
}

void DirectionalLight::setDirection(const Vec3& direction) {
    m_direction = direction.normalized();
}
