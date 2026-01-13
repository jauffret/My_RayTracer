#include "../includes/RayTracer/SpotLight.hpp"
#include "../includes/Utils/Math.hpp"
#include <cmath>

SpotLight::SpotLight() 
    : Light(), m_direction(0.0f, -1.0f, 0.0f), m_cutoffAngle(Math::PI / 4.0), 
      m_falloffAngle(Math::PI / 6.0), m_radius(0.1), m_attenuation(1.0) {}

SpotLight::SpotLight(const Vec3& position, const Vec3& direction, const Color& color, 
                    double intensity, double cutoffAngle, double falloffAngle, double radius)
    : Light(position, color, intensity), m_direction(direction.normalized()), 
      m_cutoffAngle(cutoffAngle), m_falloffAngle(falloffAngle), 
      m_radius(radius), m_attenuation(1.0) {}

SpotLight::~SpotLight() {}

bool SpotLight::intersect(const Ray& ray, LightHitInfo& hitInfo) const {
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
    
    // Vérification si le point est dans le cône du spot
    Vec3 lightToPoint = (hitInfo.point - m_position).normalized();
    double cosAngle = lightToPoint.dot(-m_direction);
    double cutoffCos = std::cos(m_cutoffAngle);
    double falloffCos = std::cos(m_falloffAngle);
    
    if (cosAngle < cutoffCos) {
        // En dehors du cône, pas d'éclairage
        return false;
    }
    
    hitInfo.color = m_color;
    
    // Calcul de l'intensité en tenant compte de la distance et de l'angle
    double distance = (hitInfo.point - m_position).length();
    double angleAttenuation = 1.0;
    
    // Appliquer l'atténuation angulaire si on est dans la zone de transition
    if (cosAngle < falloffCos) {
        // Interpolation linéaire entre l'angle de coupure et l'angle de transition
        angleAttenuation = (cosAngle - cutoffCos) / (falloffCos - cutoffCos);
    }
    
    hitInfo.intensity = m_intensity * angleAttenuation / (1.0 + m_attenuation * distance * distance);
    
    return true;
}

bool SpotLight::illuminate(const Vec3& point, LightHitInfo& hitInfo) const {
    // Calcul de la direction et de la distance entre le point et la source
    Vec3 lightToPoint = point - m_position;
    double distance = lightToPoint.length();
    Vec3 lightToPointDir = lightToPoint.normalized();
    
    // Vérification si le point est dans le cône du spot
    double cosAngle = lightToPointDir.dot(-m_direction);
    double cutoffCos = std::cos(m_cutoffAngle);
    double falloffCos = std::cos(m_falloffAngle);
    
    if (cosAngle < cutoffCos) {
        // En dehors du cône, pas d'éclairage
        return false;
    }
    
    hitInfo.hit = true;
    hitInfo.distance = distance;
    hitInfo.point = point;
    hitInfo.direction = -lightToPointDir; // Direction du point vers la lumière
    hitInfo.color = m_color;
    
    // Calcul de l'intensité en tenant compte de la distance et de l'angle
    double angleAttenuation = 1.0;
    
    // Appliquer l'atténuation angulaire si on est dans la zone de transition
    if (cosAngle < falloffCos) {
        // Interpolation linéaire entre l'angle de coupure et l'angle de transition
        angleAttenuation = (cosAngle - cutoffCos) / (falloffCos - cutoffCos);
    }
    
    hitInfo.intensity = m_intensity * angleAttenuation / (1.0 + m_attenuation * distance * distance);
    
    return true;
}

const Vec3& SpotLight::getDirection() const {
    return m_direction;
}

void SpotLight::setDirection(const Vec3& direction) {
    m_direction = direction.normalized();
}

double SpotLight::getCutoffAngle() const {
    return m_cutoffAngle;
}

void SpotLight::setCutoffAngle(double cutoffAngle) {
    m_cutoffAngle = cutoffAngle;
}

double SpotLight::getFalloffAngle() const {
    return m_falloffAngle;
}

void SpotLight::setFalloffAngle(double falloffAngle) {
    m_falloffAngle = falloffAngle;
}

double SpotLight::getRadius() const {
    return m_radius;
}

void SpotLight::setRadius(double radius) {
    m_radius = radius;
}

double SpotLight::getAttenuation() const {
    return m_attenuation;
}

void SpotLight::setAttenuation(double attenuation) {
    m_attenuation = attenuation;
}
