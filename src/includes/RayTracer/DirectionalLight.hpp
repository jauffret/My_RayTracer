#ifndef DIRECTIONAL_LIGHT_HPP
#define DIRECTIONAL_LIGHT_HPP

#include "Light.hpp"

// La lumière directionnelle émet des rayons parallèles dans une direction spécifique
// (comme le soleil par exemple)
class DirectionalLight : public Light {
public:
    // Constructeurs et destructeur
    DirectionalLight();
    DirectionalLight(const Vec3& direction, const Color& color, double intensity);
    virtual ~DirectionalLight();

    // Implémentation des méthodes virtuelles
    virtual bool intersect(const Ray& ray, LightHitInfo& hitInfo) const override;
    virtual bool illuminate(const Vec3& point, LightHitInfo& hitInfo) const override;

    // Accesseurs
    const Vec3& getDirection() const;

    // Mutateurs
    void setDirection(const Vec3& direction);

private:
    Vec3 m_direction;  // Direction de la lumière (vecteur normalisé)
};

#endif // DIRECTIONAL_LIGHT_HPP
