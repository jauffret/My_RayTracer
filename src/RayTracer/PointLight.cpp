#include "../includes/RayTracer/PointLight.hpp"
#include "../includes/Utils/Math.hpp"
#include <cmath>

PointLight::PointLight() : Light(), m_radius(0.1), m_attenuation(1.0) {}

PointLight::PointLight(const Vec3& position, const Color& color, double intensity, double radius)
    : Light(position, color, intensity), m_radius(radius), m_attenuation(1.0) {}

PointLight::~PointLight() {}

bool PointLight::intersect(const Ray& ray, LightHitInfo& hitInfo) const {
    // Implémentation similaire à l'intersection avec une sphère
    Vec3 oc = ray.getOrigin() - m_position;
    
    // Coefficients de l'équation quadratique
    double a = ray.getDirection().dot(ray.getDirection());
    double b = 2.0f * oc.dot(ray.getDirection());
    double c = oc.dot(oc) - m_radius * m_radius;
    
    // Calcul du discriminant
    double discriminant = b * b - 4 * a * c;
    
    // Si le discriminant est négatif, pas d'intersection
    if (discriminant < 0) {
        return false;
    }
    
    // Calcul des solutions de l'équation quadratique
    double sqrtDiscriminant = Math::fastSqrt(discriminant);
    double t1 = (-b - sqrtDiscriminant) / (2.0f * a);
    double t2 = (-b + sqrtDiscriminant) / (2.0f * a);
    
    // Détermination de la solution la plus proche
    double t = t1;
    if (t < 0.0001f) {  // Éviter les auto-intersections
        t = t2;
        if (t < 0.0001f) {
            return false;
        }
    }
    
    // Remplissage des informations d'intersection
    hitInfo.hit = true;
    hitInfo.distance = t;
    hitInfo.point = ray.getOrigin() + ray.getDirection() * t;
    
    // Direction de la lumière (du point d'intersection vers la source)
    Vec3 direction = (m_position - hitInfo.point).normalized();
    hitInfo.direction = direction;
    
    hitInfo.color = m_color;
    
    // Calcul de l'intensité en tenant compte de la distance
    double distance = (hitInfo.point - m_position).length();
    hitInfo.intensity = m_intensity / (1.0 + m_attenuation * distance * distance);
    
    return true;
}

bool PointLight::illuminate(const Vec3& point, LightHitInfo& hitInfo) const {
    // Calcul de la direction et de la distance entre le point et la source
    Vec3 lightToPoint = point - m_position;
    double distance = lightToPoint.length();
    
    hitInfo.hit = true;
    hitInfo.distance = distance;
    hitInfo.point = point;
    hitInfo.direction = -lightToPoint.normalized(); // Direction du point vers la lumière
    hitInfo.color = m_color;
    
    // Calcul de l'intensité en tenant compte de la distance (loi d'atténuation en 1/d²)
    hitInfo.intensity = m_intensity / (1.0 + m_attenuation * distance * distance);
    
    return true;
}

double PointLight::getRadius() const {
    return m_radius;
}

void PointLight::setRadius(double radius) {
    m_radius = radius;
}

double PointLight::getAttenuation() const {
    return m_attenuation;
}

void PointLight::setAttenuation(double attenuation) {
    m_attenuation = attenuation;
}
