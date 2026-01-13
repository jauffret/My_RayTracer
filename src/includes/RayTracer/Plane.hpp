#ifndef PLANE_HPP
#define PLANE_HPP

#include "Object.hpp"

class Plane : public Object {
public:
    // Constructeurs et destructeur
    Plane();
    Plane(const Vec3& position, const Vec3& normal);
    virtual ~Plane();

    // Implémentation de la méthode d'intersection
    virtual bool intersect(const Ray& ray, HitInfo& hitInfo) const override;

    // Accesseurs
    const Vec3& getNormal() const;

    // Mutateurs
    void setNormal(const Vec3& normal);

private:
    Vec3 m_normal;  // Normale du plan (vecteur unitaire perpendiculaire à la surface)
};

#endif // PLANE_HPP
