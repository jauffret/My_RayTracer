#ifndef MATH_HPP
#define MATH_HPP

#include <cmath>
#include <cstdint>

class Math {
public:
    // Approximation rapide de la racine carrée
    // Beaucoup plus rapide que std::sqrt, avec une précision acceptable pour le ray tracing
    static double fastSqrt(double x);
    
    // Approximation rapide de l'inverse de la racine carrée (1/sqrt(x))
    // Algorithme célèbre de Quake III Arena
    static double fastInvSqrt(double x);
    
    // Constantes
    static constexpr double PI = 3.14159265358979323846f;
    static constexpr double EPSILON = 0.0001f;
};

#endif // MATH_HPP
