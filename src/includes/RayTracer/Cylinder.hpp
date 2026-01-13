#ifndef CYLINDER_HPP
#define CYLINDER_HPP

#include "Object.hpp"

class Cylinder : public Object {
public:
    // Constructeurs et destructeur
    Cylinder();
    Cylinder(const Vec3& position, const Vec3& direction, float radius);
    virtual ~Cylinder();

    // Implémentation de la méthode d'intersection
    virtual bool intersect(const Ray& ray, HitInfo& hitInfo) const override;

    // Accesseurs
    const Vec4& getAxis() const;
    float getRadius() const;
    float getHeight() const;

    // Mutateurs
    void setAxis(const Vec4& axis);
    void setRadius(float radius);
    void setHeight(float height);

private:
    Vec4 m_axis;      // Axe du cylindre (direction et position)
    float m_radius;    // Rayon du cylindre
    float m_height;    // Hauteur du cylindre
};

#endif // CYLINDER_HPP
