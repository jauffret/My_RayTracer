#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "Ray.hpp"
#include "../Utils/Vectors.hpp"
#include "../Utils/Color.hpp"
#include "Material.hpp"

// Structure pour stocker les informations d'intersection
struct HitInfo {
    bool hit;            // Si un rayon a touché l'objet
    double distance;      // Distance depuis l'origine du rayon
    Vec3 point;          // Point d'intersection
    Vec3 normal;         // Normale à la surface au point d'intersection
    Material* material; // Matériau de l'objet
};

// Classe abstraite de base pour tous les objets géométriques
class Object {
public:
    // Constructeur et destructeur
    Object();
    virtual ~Object();

    // Méthode abstraite pour tester l'intersection avec un rayon
    // Retourne vrai si le rayon intersecte l'objet, faux sinon
    // Remplit la structure HitInfo avec les informations d'intersection
    virtual bool intersect(const Ray& ray, HitInfo& hitInfo) const = 0;

    // Accesseurs
    const Vec3& getPosition() const;

    // Mutateurs
    void setPosition(const Vec3& position);

    // Méthode pour obtenir le matériau de l'objet
    Material* getMaterial() const;

    // Méthode pour définir le matériau de l'objet
    void setMaterial(Material* material);

protected:
    Vec3 m_position;     // Position de l'objet
    Material* m_material; // Matériau de l'objet
};

#endif // OBJECT_HPP
