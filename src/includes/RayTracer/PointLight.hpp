#ifndef POINT_LIGHT_HPP
#define POINT_LIGHT_HPP

#include "Light.hpp"

// La lumière ponctuelle émet des rayons dans toutes les directions à partir d'un point
// (comme une ampoule par exemple)
class PointLight : public Light {
public:
    // Constructeurs et destructeur
    PointLight();
    PointLight(const Vec3& position, const Color& color, double intensity, double radius = 0.1);
    virtual ~PointLight();

    // Implémentation des méthodes virtuelles
    virtual bool intersect(const Ray& ray, LightHitInfo& hitInfo) const override;
    virtual bool illuminate(const Vec3& point, LightHitInfo& hitInfo) const override;

    // Accesseurs
    double getRadius() const;
    double getAttenuation() const;

    // Mutateurs
    void setRadius(double radius);
    void setAttenuation(double attenuation);

private:
    double m_radius;       // Rayon physique de la source lumineuse (pour l'intersection)
    double m_attenuation;  // Facteur d'atténuation avec la distance
};

#endif // POINT_LIGHT_HPP
