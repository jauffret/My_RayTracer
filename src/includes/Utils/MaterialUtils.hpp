#ifndef MATERIAL_UTILS_HPP
#define MATERIAL_UTILS_HPP

#include "../Utils/Color.hpp"
#include "../Utils/Vectors.hpp"

// Fonction utilitaire pour limiter une valeur dans un intervalle spécifique
template <typename T>
T clamp(const T& v, const T& lo, const T& hi);

// Calcul du terme de Fresnel pour la réflexion/réfraction
float FresnelTerm(const Vec3& incident, const Vec3& normal, float ior = 1.5f);

// Approximation de Schlick pour le terme de Fresnel
float SchlickFresnel(float cosTheta);

// Interpolation linéaire pour les valeurs flottantes
float lerp(float a, float b, float t);

// Interpolation linéaire pour les couleurs
Color lerp(const Color& a, const Color& b, float t);

#endif // MATERIAL_UTILS_HPP
