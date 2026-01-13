#include "../includes/Utils/Math.hpp"

double Math::fastSqrt(double x) {
    // Si x est 0 ou négatif, retourner 0
    if (x <= 0.0f) return 0.0f;
    
    // Utiliser l'inverse de la racine carrée rapide
    return x * fastInvSqrt(x);
}

double Math::fastInvSqrt(double x) {
    // Implémentation de l'algorithme de Fast Inverse Square Root
    // Célèbre pour son utilisation dans Quake III Arena
    
    // Constante magique pour l'approximation initiale
    const double threehalfs = 1.5;
    
    // Éviter la division par zéro
    if (x <= 0.0) return 0.0;
    
    // Pour les doubles, la méthode bit-hack originale ne fonctionne pas bien
    // donc on utilise une version modifiée pour les nombres à 64 bits
    double x2 = x * 0.5;
    
    // Version 64 bits du hack
    union {
        double f;
        uint64_t i;
    } conv;
    
    conv.f = x;
    // Constante magique pour double (64 bits)
    conv.i = 0x5fe6eb50c7b537a9 - (conv.i >> 1);
    
    // Itération de Newton-Raphson pour améliorer la précision
    double y = conv.f;
    y = y * (threehalfs - (x2 * y * y)); // Première itération
    y = y * (threehalfs - (x2 * y * y)); // Seconde itération pour plus de précision avec double
    
    return y;
}
