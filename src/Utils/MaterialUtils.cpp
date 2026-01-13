#include "../includes/Utils/MaterialUtils.hpp"
#include <algorithm>
#include <cmath>

template <typename T>
T clamp(const T& v, const T& lo, const T& hi) {
    return (v < lo) ? lo : (v > hi) ? hi : v;
}

// Spécialisation explicite du template pour les types courants
template float clamp<float>(const float& v, const float& lo, const float& hi);
template double clamp<double>(const double& v, const double& lo, const double& hi);
template int clamp<int>(const int& v, const int& lo, const int& hi);
template Color clamp<Color>(const Color& v, const Color& lo, const Color& hi);

float FresnelTerm(const Vec3& incident, const Vec3& normal, float ior)
{
    // Calcul du cosinus de l'angle d'incidence
    float cosI = clamp(incident.dot(normal), -1.0, 1.0);
    bool entering = cosI > 0.0f;
    
    // forcer la valeur absolue de cosI
    cosI = std::fabs(cosI);
    
    // Indices de réfraction relatif (de/vers)
    float etai = 1.0f;    // Air (ou vide)
    float etat = ior;     // Matériau avec indice ior
    
    // Si le rayon sort du matériau (de l'intérieur vers l'extérieur)
    if (!entering) {
        // On inverse les indices
        std::swap(etai, etat);
    }
    
    float eta = etai / etat;
    
    // Calcul du sinus carré de l'angle de réfraction en utilisant la loi de Snell
    float sinT2 = eta * eta * (1.0f - cosI * cosI);
    
    // Vérification de la réflexion totale interne
    if (sinT2 >= 1.0f) {
        // Réflexion totale interne, le rayon est réfléchi à 100%
        return 1.0f;
    }
    
    // Calcul du cosinus de l'angle de réfraction
    float cosT = std::sqrt(1.0f - sinT2);
    
    // Calcul des coefficients de Fresnel pour la polarisation parallèle et perpendiculaire
    float rs = ((etat * cosI) - (etai * cosT)) / ((etat * cosI) + (etai * cosT));
    float rp = ((etai * cosI) - (etat * cosT)) / ((etai * cosI) + (etat * cosT));
    
    // Le coefficient de réflexion de Fresnel est la moyenne du carré des deux
    return (rs * rs + rp * rp) * 0.5f;
}

float SchlickFresnel(float cosTheta)
{
    // Approximation Schlick du terme de Fresnel
    float m = clamp(1.0f - cosTheta, 0.0f, 1.0f);
    return m * m * m * m * m;
}

float lerp(float a, float b, float t)
{
    return a + t * (b - a);
}

Color lerp(const Color& a, const Color& b, float t)
{
    return Color(
        a.r + t * (b.r - a.r),
        a.g + t * (b.g - a.g),
        a.b + t * (b.b - a.b)
    );
}
