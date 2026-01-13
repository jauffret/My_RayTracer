#ifndef RANDOM_HPP
#define RANDOM_HPP

#include "Vectors.hpp"
#include <cstdint>
#include <chrono>

class Random {
public:
    // Initialisation du générateur avec une graine aléatoire
    static void init();
    
    // Initialisation du générateur avec une graine spécifique
    static void init(uint64_t seed);
    
    // Génère un nombre aléatoire entre 0 et 1
    static double getdouble();
    
    // Génère un nombre aléatoire entre min et max
    static double getdouble(double min, double max);
    
    // Génère un nombre aléatoire float entre min et max
    static float range(float min, float max);
    
    // Génère un nombre aléatoire int entre min et max inclus
    static int range(int min, int max);
    
    // Génère un vecteur aléatoire dans une sphère unité
    static Vec3 getVec3InUnitSphere();
    
    // Génère un vecteur aléatoire normalisé dans une sphère unité
    static Vec3 getVec3OnUnitSphere();
    
    // Génère un vecteur aléatoire dans une demi-sphère orientée selon la normale
    // (distribution de Lambert)
    static Vec3 getVec3InHemisphere(const Vec3& normal);

private:
    // Générateur rapide de nombres aléatoires (xorshift128+)
    static uint64_t m_state[2];
    
    // Génère un entier aléatoire 64 bits
    static uint64_t xorshift128plus();
    
    // Constante pour convertir uint64_t en double [0,1)
    static constexpr double INV_MAX = 1.0 / (1ULL << 53);
};

#endif // RANDOM_HPP