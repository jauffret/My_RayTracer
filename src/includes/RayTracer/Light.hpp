#ifndef LIGHT_HPP
#define LIGHT_HPP

#include "Ray.hpp"
#include "../Utils/Vectors.hpp"
#include "../Utils/Color.hpp"

// Structure pour stocker les informations d'une intersection avec une lumière
struct LightHitInfo {
    bool hit;           // Si un rayon a touché la lumière
    double distance;    // Distance depuis l'origine du rayon
    Vec3 point;         // Point d'intersection
    Vec3 direction;     // Direction entre le point d'intersection et la source de lumière
    Color color;        // Couleur de la lumière
    double intensity;   // Intensité de la lumière à ce point
};

// Classe abstraite de base pour toutes les lumières
class Light {
public:
    // Constructeur et destructeur
    Light();
    Light(const Vec3& position, const Color& color, double intensity);
    virtual ~Light();

    // Méthode abstraite pour tester l'intersection avec un rayon
    // Retourne vrai si le rayon intersecte la lumière, faux sinon
    // Remplit la structure LightHitInfo avec les informations d'intersection
    virtual bool intersect(const Ray& ray, LightHitInfo& hitInfo) const = 0;

    // Méthode pour calculer l'éclairage à un point donné
    // Cette méthode sera implémentée différemment selon le type de lumière
    virtual bool illuminate(const Vec3& point, LightHitInfo& hitInfo) const = 0;

    // Accesseurs
    const Vec3& getPosition() const;
    const Color& getColor() const;
    double getIntensity() const;

    // Mutateurs
    void setPosition(const Vec3& position);
    void setColor(const Color& color);
    void setIntensity(double intensity);

protected:
    Vec3 m_position;     // Position de la lumière
    Color m_color;       // Couleur de la lumière
    double m_intensity;  // Intensité de la lumière
};

#endif // LIGHT_HPP
