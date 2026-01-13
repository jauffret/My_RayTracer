#ifndef VECTORS_HPP
#define VECTORS_HPP

#include <cmath>
#include <iostream>

// Déclaration anticipée pour les opérations entre différents types de vecteurs
class Vec2;
class Vec3;
class Vec4;

// Classe Vec2 - vecteur 2D
class Vec2 {
public:
    // Attributs
    union {
        struct {
            double x;
            double y;
        };
        struct {
            double r;
            double g;
        };
    };

    // Constructeurs et destructeur
    Vec2();
    Vec2(double x, double y);
    Vec2(const Vec2& v);
    ~Vec2();

    // Opérateurs d'affectation
    Vec2& operator=(const Vec2& v);
    Vec2& operator+=(const Vec2& v);
    Vec2& operator-=(const Vec2& v);
    Vec2& operator*=(double scalar);
    Vec2& operator/=(double scalar);

    // Opérateurs arithmétiques
    Vec2 operator+(const Vec2& v) const;
    Vec2 operator-(const Vec2& v) const;
    Vec2 operator*(double scalar) const;
    Vec2 operator/(double scalar) const;
    Vec2 operator-() const; // Négation

    // Opérateurs de comparaison
    bool operator==(const Vec2& v) const;
    bool operator!=(const Vec2& v) const;

    // Méthodes
    double length() const;
    double lengthSquared() const;
    Vec2 normalized() const;
    void normalize();
    Vec2 lerp(const Vec2& v, double t) const;
    double dot(const Vec2& v) const;
    double distance(const Vec2& v) const;
    double distanceSquared(const Vec2& v) const;
};

// Classe Vec3 - vecteur 3D
class Vec3 {
public:
    // Attributs
    union {
        struct {
            double x;
            double y;
            double z;
        };
        struct {
            double r;
            double g;
            double b;
        };
    };

    // Constructeurs et destructeur
    Vec3();
    Vec3(double x, double y, double z);
    Vec3(const Vec3& v);
    Vec3(const Vec2& v, double z = 0.0f);
    ~Vec3();

    // Opérateurs d'affectation
    Vec3& operator=(const Vec3& v);
    Vec3& operator+=(const Vec3& v);
    Vec3& operator-=(const Vec3& v);
    Vec3& operator*=(double scalar);
    Vec3& operator/=(double scalar);

    // Opérateurs arithmétiques
    Vec3 operator+(const Vec3& v) const;
    Vec3 operator-(const Vec3& v) const;
    Vec3 operator*(double scalar) const;
    Vec3 operator/(double scalar) const;
    Vec3 operator-() const; // Négation

    // Opérateurs de comparaison
    bool operator==(const Vec3& v) const;
    bool operator!=(const Vec3& v) const;

    // Méthodes
    double length() const;
    double lengthSquared() const;
    Vec3 normalized() const;
    void normalize();
    double dot(const Vec3& v) const;
    Vec3 cross(const Vec3& v) const;
    Vec3 lerp(const Vec3& v, double t) const;
    Vec3 reflect(const Vec3& v) const;
    double distance(const Vec3& v) const;
    double distanceSquared(const Vec3& v) const;
    Vec2 toVec2() const;
    Vec4 toVec4(double w = 1.0f) const;
};

// Classe Vec4 - vecteur 4D
class Vec4 {
public:
    // Attributs
    union {
        struct {
            double x;
            double y;
            double z;
            double w;
        };
        struct {
            double r;
            double g;
            double b;
            double a;
        };
    };

    // Constructeurs et destructeur
    Vec4();
    Vec4(double x, double y, double z, double w);
    Vec4(const Vec4& v);
    Vec4(const Vec3& v, double w = 1.0f);
    Vec4(const Vec2& v, double z = 0.0f, double w = 1.0f);
    ~Vec4();

    // Opérateurs d'affectation
    Vec4& operator=(const Vec4& v);
    Vec4& operator+=(const Vec4& v);
    Vec4& operator-=(const Vec4& v);
    Vec4& operator*=(double scalar);
    Vec4& operator/=(double scalar);

    // Opérateurs arithmétiques
    Vec4 operator+(const Vec4& v) const;
    Vec4 operator-(const Vec4& v) const;
    Vec4 operator*(double scalar) const;
    Vec4 operator/(double scalar) const;
    Vec4 operator-() const; // Négation

    // Opérateurs de comparaison
    bool operator==(const Vec4& v) const;
    bool operator!=(const Vec4& v) const;

    // Méthodes
    double length() const;
    double lengthSquared() const;
    Vec4 normalized() const;
    void normalize();
    Vec4 lerp(const Vec4& v, double t) const;
    double dot(const Vec4& v) const;
    double distance(const Vec4& v) const;
    double distanceSquared(const Vec4& v) const;
    Vec2 toVec2() const;
    Vec3 toVec3() const;
};

// Opérateurs externes (non-membres)
// Pour Vec2
Vec2 operator*(double scalar, const Vec2& v);
std::ostream& operator<<(std::ostream& os, const Vec2& v);

// Pour Vec3
Vec3 operator*(double scalar, const Vec3& v);
std::ostream& operator<<(std::ostream& os, const Vec3& v);

// Pour Vec4
Vec4 operator*(double scalar, const Vec4& v);
std::ostream& operator<<(std::ostream& os, const Vec4& v);

#endif // VECTORS_HPP
