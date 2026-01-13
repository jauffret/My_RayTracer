#ifndef SPHERE_HPP
#define SPHERE_HPP

#include "Object.hpp"

class Sphere : public Object {
public:
    // Constructeurs et destructeur
    Sphere();
    Sphere(const Vec3& center, double radius);
    virtual ~Sphere();

    // Implémentation de la méthode d'intersection
    virtual bool intersect(const Ray& ray, HitInfo& hitInfo) const override;

    // Accesseurs
    double getRadius() const;

    // Mutateurs
    void setRadius(double radius);

private:
    double m_radius;  // Rayon de la sphère
};

#endif // SPHERE_HPP
