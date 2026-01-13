#include "../includes/Utils/Random.hpp"
#include <cmath>
#include <chrono>

// Initialisation des membres statiques
uint64_t Random::m_state[2] = {0, 0};

void Random::init() {
    // Utiliser l'horloge système comme graine pour le générateur
    uint64_t seed = static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    init(seed);
}

void Random::init(uint64_t seed) {
    // Initialiser l'état du générateur avec la graine
    m_state[0] = seed;
    m_state[1] = seed ^ 14; // XOR avec une constante pour diversifier
    
    // "Chauffer" le générateur en générant quelques nombres
    for (int i = 0; i < 10; i++) {
        xorshift128plus();
    }
}

uint64_t Random::xorshift128plus() {
    // Implémentation de l'algorithme xorshift128+
    uint64_t s1 = m_state[0];
    uint64_t s0 = m_state[1];
    m_state[0] = s0;
    s1 ^= s1 << 23;
    s1 ^= s1 >> 17;
    s1 ^= s0;
    s1 ^= s0 >> 26;
    m_state[1] = s1;
    return s0 + s1;
}

double Random::getdouble() {
    // Générer un nombre aléatoire entre 0 et 1
    // Utiliser les 53 bits de poids fort pour une précision suffisante en double
    uint64_t x = xorshift128plus() >> 11;
    return static_cast<double>(x * INV_MAX);
}

double Random::getdouble(double min, double max) {
    // Générer un nombre aléatoire entre min et max
    return min + (max - min) * getdouble();
}

float Random::range(float min, float max) {
    // Générer un nombre aléatoire float entre min et max
    return min + (max - min) * static_cast<float>(getdouble());
}

int Random::range(int min, int max) {
    // Générer un nombre aléatoire int entre min et max inclus
    // Note: +1 sur max pour inclure la valeur max dans la plage possible
    return min + static_cast<int>((max - min + 1) * getdouble());
}

Vec3 Random::getVec3InUnitSphere() {
    while (true) {
        // Générer un point aléatoire dans le cube [-1,1]^3
        Vec3 p(
            getdouble(-1.0f, 1.0f),
            getdouble(-1.0f, 1.0f),
            getdouble(-1.0f, 1.0f)
        );
        
        // Vérifier si le point est dans la sphère unité
        if (p.lengthSquared() < 1.0f) {
            return p;
        }
        // Sinon, réessayer
    }
}

Vec3 Random::getVec3OnUnitSphere() {
    // Générer un point dans la sphère unité et le normaliser
    return getVec3InUnitSphere().normalized();
}

Vec3 Random::getVec3InHemisphere(const Vec3& normal) {
    // Générer un vecteur aléatoire sur la sphère unité
    Vec3 inUnitSphere = getVec3OnUnitSphere();
    
    // Si le vecteur est dans la même direction que la normale (produit scalaire > 0),
    // alors il est déjà dans la bonne hémisphère
    // Sinon, on l'inverse pour qu'il soit dans la bonne hémisphère
    if (inUnitSphere.dot(normal) > 0.0f) {
        return inUnitSphere;
    } else {
        return -inUnitSphere;
    }
}
