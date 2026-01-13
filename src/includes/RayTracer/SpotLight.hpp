#ifndef SPOT_LIGHT_HPP
#define SPOT_LIGHT_HPP

#include "Light.hpp"

// La lumière spot émet des rayons dans un cône à partir d'un point
// (comme un projecteur par exemple)
class SpotLight : public Light {
public:
    // Constructeurs et destructeur
    SpotLight();
    SpotLight(const Vec3& position, const Vec3& direction, const Color& color, 
              double intensity, double cutoffAngle, double falloffAngle, double radius = 0.1);
    virtual ~SpotLight();

    // Implémentation des méthodes virtuelles
    virtual bool intersect(const Ray& ray, LightHitInfo& hitInfo) const override;
    virtual bool illuminate(const Vec3& point, LightHitInfo& hitInfo) const override;

    // Accesseurs
    const Vec3& getDirection() const;
    double getCutoffAngle() const;
    double getFalloffAngle() const;
    double getRadius() const;
    double getAttenuation() const;

    // Mutateurs
    void setDirection(const Vec3& direction);
    void setCutoffAngle(double cutoffAngle);
    void setFalloffAngle(double falloffAngle);
    void setRadius(double radius);
    void setAttenuation(double attenuation);

private:
    Vec3 m_direction;       // Direction du spot (vecteur normalisé)
    double m_cutoffAngle;   // Angle de coupure du spot (en radians)
    double m_falloffAngle;  // Angle de transition (falloff) du spot (en radians)
    double m_radius;        // Rayon physique de la source lumineuse (pour l'intersection)
    double m_attenuation;   // Facteur d'atténuation avec la distance
};

#endif // SPOT_LIGHT_HPP
