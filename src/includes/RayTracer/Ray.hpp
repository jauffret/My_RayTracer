#ifndef RAY_HPP
#define RAY_HPP

#include "../Utils/Vectors.hpp"

class Ray {
public:
    // Constructeurs et destructeur
    Ray() : m_origin(Vec3(0.0f, 0.0f, 0.0f)), m_direction(Vec3(0.0f, 0.0f, 0.0f)) {}
    Ray(const Vec3& origin, const Vec3& direction) : m_origin(origin), m_direction(direction.normalized()) {}
    ~Ray() {}

    // Accesseurs
    const Vec3& getOrigin() const { return m_origin; }
    const Vec3& getDirection() const { return m_direction; }

    // Méthodes
    Vec3 getPointAt(double t) const { return m_origin + m_direction * t; }

private:
    Vec3 m_origin;    // Point d'origine du rayon
    Vec3 m_direction; // Direction normalisée du rayon
};

#endif // RAY_HPP
