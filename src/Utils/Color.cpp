#include "../includes/Utils/Color.hpp"
#include "../includes/Utils/Vectors.hpp"

Color::Color() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}

Color::Color(double r, double g, double b, double a) 
    : r(r), g(g), b(b), a(a) {}

Color::Color(const Vec3& v, double a) 
    : r(v.r), 
      g(v.g), 
      b(v.b), 
      a(a) {}

Color::Color(const Color& c) : r(c.r), g(c.g), b(c.b), a(c.a) {}

Color::~Color() {}

Color& Color::operator=(const Color& c) {
    if (this != &c) {
        r = c.r;
        g = c.g;
        b = c.b;
        a = c.a;
    }
    return *this;
}

Color& Color::operator+=(const Color& c) {
    r = r + c.r;
    g = g + c.g;
    b = b + c.b;
    return *this;
}

Color& Color::operator-=(const Color& c) {
    r = std::fmax(0.0, r - c.r);
    g = std::fmax(0.0, g - c.g);
    b = std::fmax(0.0, b - c.b);
    return *this;
}

Color& Color::operator*=(double scalar) {
    r = r * scalar;
    g = g * scalar;
    b = b * scalar;
    return *this;
}

Color& Color::operator/=(double scalar) {
    if (scalar != 0.0f) {
        double invScalar = 1.0f / scalar;
        return (*this *= invScalar);
    }
    return *this;
}

Color Color::operator+(const Color& c) const {
    Color result(*this);
    result += c;
    return result;
}

Color Color::operator-(const Color& c) const {
    Color result(*this);
    result -= c;
    return result;
}

Color Color::operator*(double scalar) const {
    Color result(*this);
    result *= scalar;
    return result;
}

Color Color::operator*(const Color& c) const {
    // Multiplication composante par composante
    return Color(
        r * c.r,
        g * c.g,
        b * c.b,
        a
    );
}

Color Color::operator/(double scalar) const {
    Color result(*this);
    result /= scalar;
    return result;
}

Color Color::operator-() const {
    return Color(1.0f - r, 1.0f - g, 1.0f - b, a);
}

bool Color::operator==(const Color& c) const {
    return (r == c.r && g == c.g && b == c.b && a == c.a);
}

bool Color::operator!=(const Color& c) const {
    return !(*this == c);
}

bool Color::operator<(const Color& c) const {
    if (r != c.r) return r < c.r;
    if (g != c.g) return g < c.g;
    if (b != c.b) return b < c.b;
    return a < c.a;
}

bool Color::operator>(const Color& c) const {
    if (r != c.r) return r > c.r;
    if (g != c.g) return g > c.g;
    if (b != c.b) return b > c.b;
    return a > c.a;
}
