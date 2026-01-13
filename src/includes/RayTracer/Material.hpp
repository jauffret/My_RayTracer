#pragma once

#include "Ray.hpp"
#include "../Utils/Vectors.hpp"
#include "../Utils/Color.hpp"
#include "../Utils/Random.hpp"

// Enum pour identifier le type de matériau avec des flags bitwise
enum MaterialType {
    NONE = 0,
    DIFFUSE = 1 << 0,     // Matériau diffus (mat)
    SPECULAR = 1 << 1,    // Matériau spéculaire (réfléchissant)
    TRANSPARENT = 1 << 2, // Matériau transparent (réfractif)
    EMISSIVE = 1 << 3,    // Matériau émissif (source de lumière)
    CUSTOM = 1 << 4       // Type personnalisé
};

class Material {

public:
    // Constructeur avec des valeurs par défaut
    Material(
        const Color& albedo = Color(1.0, 1.0, 1.0),
        double transparency = 0.0,
        double refractiveIndex = 1.0,
        double roughness = 0.0,
        double metallic = 0.0,
        const Color& emissionColor = Color(0.0, 0.0, 0.0),
        double emissionStrength = 0.0,
        MaterialType type = MaterialType::DIFFUSE
    );
    
    virtual ~Material();

    virtual Color indirectColor([[maybe_unused]] const Ray& incidentRay, 
                        [[maybe_unused]] const Vec3& hitPoint, 
                        [[maybe_unused]] const Vec3& normal, 
                        [[maybe_unused]] const Color& indirectCol,
                        [[maybe_unused]] const Color& reflectionCol) const;

    virtual Ray indirectRay([[maybe_unused]] const Ray& ray, 
                      const Vec3& hitPoint, 
                      [[maybe_unused]] const Vec3& normal) const;

    virtual Color directColor([[maybe_unused]]const Vec3& hitPoint, 
                    [[maybe_unused]] const Vec3& normal,
                    [[maybe_unused]] const Ray& incidentRay,
                    [[maybe_unused]] const Vec3& lightDir,
                    [[maybe_unused]] const double& lightDist,
                    [[maybe_unused]] const Color& lightCol) const;

    virtual Ray reflectionRay([[maybe_unused]] const Ray& ray, 
                        [[maybe_unused]] const Vec3& hitPoint, 
                        [[maybe_unused]] const Vec3& normal) const;

    virtual Color emit() const;

    // Getters et setters
    Color getAlbedo() const;
    void setAlbedo(const Color& albedo);

    double getMetallic() const;
    void setMetallic(double metallic);

    double getRoughness() const;
    void setRoughness(double roughness);

    Color getEmissionColor() const;
    void setEmissionColor(const Color& emissionColor);

    double getEmissionStrength() const;
    void setEmissionStrength(double emissionStrength);

    MaterialType getType() const;
    void setType(MaterialType type);
    
    // Méthodes pour gérer les flags de type de matériau
    bool hasType(MaterialType type) const;
    void addType(MaterialType type);
    void removeType(MaterialType type);
    void clearTypes();

protected:
    // Propriétés de base du matériau
    Color m_albedo;             // Couleur de base du matériau
    double m_roughness;         // Rugosité de la surface (0.0 pour parfaitement lisse)
    double m_metallic;          // Propriété métallique (0.0 pour non métallique, 1.0 pour métallique)
    
    // Propriétés d'émission
    Color m_emissionColor;      // Couleur émise par le matériau
    double m_emissionStrength;  // Force de l'émission
    
    // Type de matériau
    MaterialType m_type;        // Type de matériau
};