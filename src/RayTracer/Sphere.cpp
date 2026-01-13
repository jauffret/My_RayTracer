#include "../includes/RayTracer/Sphere.hpp"
#include "../includes/Utils/Math.hpp"
#include <cmath>

Sphere::Sphere() : Object(), m_radius(1.0f) {}

Sphere::Sphere(const Vec3& center, double radius) : m_radius(radius) {
    m_position = center;
}

Sphere::~Sphere() {}

bool Sphere::intersect(const Ray& ray, HitInfo& hitInfo) const {
    // Vecteur de l'origine du rayon au centre de la sphère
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
    hitInfo.normal = (hitInfo.point - m_position).normalized();
    hitInfo.material = m_material;
    
    return true;
}

double Sphere::getRadius() const {
    return m_radius;
}

void Sphere::setRadius(double radius) {
    m_radius = radius;
}
