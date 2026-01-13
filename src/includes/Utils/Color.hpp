#ifndef COLOR_HPP
#define COLOR_HPP

#include "Vectors.hpp"

class Color {
public:
    double r;
    double g;
    double b;
    double a;

    Color();
    Color(double r, double g, double b, double a = 1.0f);
    Color(const Vec3& v, double a = 1.0f);
    Color(const Color& c);
    ~Color();

    Color& operator=(const Color& c);
    Color& operator+=(const Color& c);
    Color& operator-=(const Color& c);
    Color& operator*=(double scalar);
    Color& operator/=(double scalar);

    Color operator+(const Color& c) const;
    Color operator-(const Color& c) const;
    Color operator*(double scalar) const;
    Color operator*(const Color& c) const; // Multiplication de deux couleurs (composante par composante)
    Color operator/(double scalar) const;
    Color operator-() const;

    bool operator==(const Color& c) const;
    bool operator!=(const Color& c) const;
    
    // Opérateurs de comparaison pour la fonction clamp
    bool operator<(const Color& c) const;
    bool operator>(const Color& c) const;
};

#endif // COLOR_HPP
