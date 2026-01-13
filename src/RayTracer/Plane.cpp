#include "../includes/RayTracer/Plane.hpp"
#include "../includes/Utils/Math.hpp"

Plane::Plane() : Object(), m_normal(0.0f, 1.0f, 0.0f) {
    // Par défaut, un plan horizontal avec la normale vers le haut
    m_normal.normalize();
}

Plane::Plane(const Vec3& position, const Vec3& normal) : Object() {
    m_position = position;
    m_normal = normal.normalized(); // Assurez-vous que la normale est unitaire
}

Plane::~Plane() {}

bool Plane::intersect(const Ray& ray, HitInfo& hitInfo) const {
    // Calcul du produit scalaire entre la direction du rayon et la normale du plan
    double denom = ray.getDirection().dot(m_normal);
    
    // Si le dénominateur est proche de zéro, le rayon est parallèle au plan
    if (std::abs(denom) < Math::EPSILON) {
        return false;
    }
    
    // Calcul de la distance entre l'origine du rayon et le point d'intersection
    Vec3 rayToPlane = m_position - ray.getOrigin();
    double t = rayToPlane.dot(m_normal) / denom;
    
    // Si t est négatif, l'intersection est derrière l'origine du rayon
    if (t < Math::EPSILON) {
        return false;
    }
    
    // Remplissage des informations d'intersection
    hitInfo.hit = true;
    hitInfo.distance = t;
    hitInfo.point = ray.getOrigin() + ray.getDirection() * t;
    
    // La normale est toujours la même pour un plan, mais on s'assure qu'elle pointe vers le rayon
    hitInfo.normal = denom < 0 ? m_normal : -m_normal;
    hitInfo.material = m_material;
    
    return true;
}

const Vec3& Plane::getNormal() const {
    return m_normal;
}

void Plane::setNormal(const Vec3& normal) {
    m_normal = normal.normalized();
}
