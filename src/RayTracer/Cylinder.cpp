#include "../includes/RayTracer/Cylinder.hpp"
#include "../includes/Utils/Math.hpp"
#include <cmath>

Cylinder::Cylinder() : Object(), m_axis(0.0f, 1.0f, 0.0f, 0.0f), m_radius(1.0f), m_height(2.0f) {}

Cylinder::Cylinder(const Vec3& position, const Vec3& direction, float radius) 
    : Object(), m_radius(radius), m_height(2.0f) {
    m_position = position;
    Vec3 normalizedDir = direction.normalized();
    m_axis = Vec4(normalizedDir.x, normalizedDir.y, normalizedDir.z, 0.0f);
}

Cylinder::~Cylinder() {}

bool Cylinder::intersect(const Ray& ray, HitInfo& hitInfo) const {
    // Convertir l'axe du cylindre en Vec3
    Vec3 axis(m_axis.x, m_axis.y, m_axis.z);
    
    // Vecteur de l'origine du rayon au centre du cylindre
    Vec3 oc = ray.getOrigin() - m_position;
    
    // Projections pour l'intersection avec la surface courbe
    Vec3 rayDirProj = ray.getDirection() - axis * ray.getDirection().dot(axis);
    Vec3 ocProj = oc - axis * oc.dot(axis);
    
    // Coefficients de l'équation quadratique pour la surface courbe
    double a = rayDirProj.dot(rayDirProj);
    double b = 2.0f * ocProj.dot(rayDirProj);
    double c = ocProj.dot(ocProj) - m_radius * m_radius;
    
    double discriminant = b * b - 4 * a * c;
    double t = -1.0f;
    Vec3 normal;
    
    // Test d'intersection avec la surface courbe
    if (discriminant >= 0 && a > Math::EPSILON) {
        double sqrtDiscriminant = Math::fastSqrt(discriminant);
        double t1 = (-b - sqrtDiscriminant) / (2.0f * a);
        double t2 = (-b + sqrtDiscriminant) / (2.0f * a);
        
        // Vérifier si les intersections sont dans les limites de hauteur
        for (double candidate : {t1, t2}) {
            if (candidate > Math::EPSILON) {
                Vec3 point = ray.getPointAt(candidate);
                double height = (point - m_position).dot(axis);
                
                if (height >= -m_height/2 && height <= m_height/2) {
                    if (t < 0 || candidate < t) {
                        t = candidate;
                        Vec3 pointOnAxis = m_position + axis * height;
                        normal = (point - pointOnAxis).normalized();
                    }
                }
            }
        }
    }
    
    // Test d'intersection avec les caps (bases du cylindre)
    double axisDotRayDir = axis.dot(ray.getDirection());
    if (std::abs(axisDotRayDir) > Math::EPSILON) {
        // Cap inférieur
        double t_bottom = (m_position - axis * (m_height/2) - ray.getOrigin()).dot(axis) / axisDotRayDir;
        if (t_bottom > Math::EPSILON) {
            Vec3 point = ray.getPointAt(t_bottom);
            Vec3 centerToPoint = point - (m_position - axis * (m_height/2));
            if (centerToPoint.dot(centerToPoint) <= m_radius * m_radius) {
                if (t < 0 || t_bottom < t) {
                    t = t_bottom;
                    normal = -axis;
                }
            }
        }
        
        // Cap supérieur
        double t_top = (m_position + axis * (m_height/2) - ray.getOrigin()).dot(axis) / axisDotRayDir;
        if (t_top > Math::EPSILON) {
            Vec3 point = ray.getPointAt(t_top);
            Vec3 centerToPoint = point - (m_position + axis * (m_height/2));
            if (centerToPoint.dot(centerToPoint) <= m_radius * m_radius) {
                if (t < 0 || t_top < t) {
                    t = t_top;
                    normal = axis;
                }
            }
        }
    }
    
    // Si aucune intersection valide
    if (t < 0) {
        return false;
    }
    
    // Remplissage des informations d'intersection
    hitInfo.hit = true;
    hitInfo.distance = t;
    hitInfo.point = ray.getPointAt(t);
    hitInfo.normal = normal;
    hitInfo.material = m_material;
    
    return true;
}

const Vec4& Cylinder::getAxis() const {
    return m_axis;
}

float Cylinder::getRadius() const {
    return m_radius;
}

float Cylinder::getHeight() const {
    return m_height;
}

void Cylinder::setAxis(const Vec4& axis) {
    // Normaliser seulement les composantes x, y, z
    Vec3 axisVec3(axis.x, axis.y, axis.z);
    axisVec3.normalize();
    m_axis = Vec4(axisVec3.x, axisVec3.y, axisVec3.z, axis.w);
}

void Cylinder::setRadius(float radius) {
    m_radius = radius;
}

void Cylinder::setHeight(float height) {
    m_height = height;
}
