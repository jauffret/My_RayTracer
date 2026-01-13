#include "../includes/Utils/Vectors.hpp"
#include "../includes/Utils/Math.hpp"
#include <algorithm>

// Implémentation de Vec2
Vec2::Vec2() : x(0.0f), y(0.0f) {}

Vec2::Vec2(double x, double y) : x(x), y(y) {}

Vec2::Vec2(const Vec2& v) : x(v.x), y(v.y) {}

Vec2::~Vec2() {}

Vec2& Vec2::operator=(const Vec2& v) {
    if (this != &v) {
        x = v.x;
        y = v.y;
    }
    return *this;
}

Vec2& Vec2::operator+=(const Vec2& v) {
    x += v.x;
    y += v.y;
    return *this;
}

Vec2& Vec2::operator-=(const Vec2& v) {
    x -= v.x;
    y -= v.y;
    return *this;
}

Vec2& Vec2::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}

Vec2& Vec2::operator/=(double scalar) {
    if (scalar != 0.0f) {
        double invScalar = 1.0f / scalar;
        x *= invScalar;
        y *= invScalar;
    }
    return *this;
}

Vec2 Vec2::operator+(const Vec2& v) const {
    return Vec2(x + v.x, y + v.y);
}

Vec2 Vec2::operator-(const Vec2& v) const {
    return Vec2(x - v.x, y - v.y);
}

Vec2 Vec2::operator*(double scalar) const {
    return Vec2(x * scalar, y * scalar);
}

Vec2 Vec2::operator/(double scalar) const {
    if (scalar != 0.0f) {
        double invScalar = 1.0f / scalar;
        return Vec2(x * invScalar, y * invScalar);
    }
    return *this;
}

Vec2 Vec2::operator-() const {
    return Vec2(-x, -y);
}

bool Vec2::operator==(const Vec2& v) const {
    return (x == v.x && y == v.y);
}

bool Vec2::operator!=(const Vec2& v) const {
    return !(*this == v);
}

double Vec2::length() const {
    return std::sqrt(x * x + y * y);
}

double Vec2::lengthSquared() const {
    return x * x + y * y;
}

Vec2 Vec2::normalized() const {
    double len = length();
    if (len > 0.0f) {
        return *this / len;
    }
    return *this;
}

void Vec2::normalize() {
    double len = length();
    if (len > 0.0f) {
        *this /= len;
    }
}

Vec2 Vec2::lerp(const Vec2& v, double t) const {
    return (1.0f - t) * *this + t * v;
}

double Vec2::dot(const Vec2& v) const {
    return x * v.x + y * v.y;
}

double Vec2::distance(const Vec2& v) const {
    return (*this - v).length();
}

double Vec2::distanceSquared(const Vec2& v) const {
    return (*this - v).lengthSquared();
}

// Implémentation de Vec3
Vec3::Vec3() : x(0.0f), y(0.0f), z(0.0f) {}

Vec3::Vec3(double x, double y, double z) : x(x), y(y), z(z) {}

Vec3::Vec3(const Vec3& v) : x(v.x), y(v.y), z(v.z) {}

Vec3::Vec3(const Vec2& v, double z) : x(v.x), y(v.y), z(z) {}

Vec3::~Vec3() {}

Vec3& Vec3::operator=(const Vec3& v) {
    if (this != &v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }
    return *this;
}

Vec3& Vec3::operator+=(const Vec3& v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
}

Vec3& Vec3::operator-=(const Vec3& v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}

Vec3& Vec3::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    return *this;
}

Vec3& Vec3::operator/=(double scalar) {
    if (scalar != 0.0f) {
        double invScalar = 1.0f / scalar;
        x *= invScalar;
        y *= invScalar;
        z *= invScalar;
    }
    return *this;
}

Vec3 Vec3::operator+(const Vec3& v) const {
    return Vec3(x + v.x, y + v.y, z + v.z);
}

Vec3 Vec3::operator-(const Vec3& v) const {
    return Vec3(x - v.x, y - v.y, z - v.z);
}

Vec3 Vec3::operator*(double scalar) const {
    return Vec3(x * scalar, y * scalar, z * scalar);
}

Vec3 Vec3::operator/(double scalar) const {
    if (scalar != 0.0f) {
        double invScalar = 1.0f / scalar;
        return Vec3(x * invScalar, y * invScalar, z * invScalar);
    }
    return *this;
}

Vec3 Vec3::operator-() const {
    return Vec3(-x, -y, -z);
}

bool Vec3::operator==(const Vec3& v) const {
    return (x == v.x && y == v.y && z == v.z);
}

bool Vec3::operator!=(const Vec3& v) const {
    return !(*this == v);
}

double Vec3::length() const {
    return Math::fastSqrt(x * x + y * y + z * z);
}

double Vec3::lengthSquared() const {
    return x * x + y * y + z * z;
}

Vec3 Vec3::normalized() const {
    double lenSq = lengthSquared();
    if (lenSq > Math::EPSILON) {
        // Utiliser fastInvSqrt pour éviter la division coûteuse
        double invLen = Math::fastInvSqrt(lenSq);
        return Vec3(x * invLen, y * invLen, z * invLen);
    }
    return *this;
}

void Vec3::normalize() {
    double lenSq = lengthSquared();
    if (lenSq > Math::EPSILON) {
        // Utiliser fastInvSqrt pour éviter la division coûteuse
        double invLen = Math::fastInvSqrt(lenSq);
        x *= invLen;
        y *= invLen;
        z *= invLen;
    }
}

Vec3 Vec3::lerp(const Vec3& v, double t) const {
    return (1.0f - t) * *this + t * v;
}

double Vec3::dot(const Vec3& v) const {
    return x * v.x + y * v.y + z * v.z;
}

Vec3 Vec3::cross(const Vec3& v) const {
    return Vec3(
        y * v.z - z * v.y,
        z * v.x - x * v.z,
        x * v.y - y * v.x
    );
}

double Vec3::distance(const Vec3& v) const {
    return (*this - v).length();
}

double Vec3::distanceSquared(const Vec3& v) const {
    return (*this - v).lengthSquared();
}

Vec2 Vec3::toVec2() const {
    return Vec2(x, y);
}

Vec4 Vec3::toVec4(double w) const {
    return Vec4(x, y, z, w);
}

Vec3 Vec3::reflect(const Vec3& v) const {
    return *this - 2.0f * this->dot(v) * v;
}

// Implémentation de Vec4
Vec4::Vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

Vec4::Vec4(double x, double y, double z, double w) : x(x), y(y), z(z), w(w) {}

Vec4::Vec4(const Vec4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}

Vec4::Vec4(const Vec3& v, double w) : x(v.x), y(v.y), z(v.z), w(w) {}

Vec4::Vec4(const Vec2& v, double z, double w) : x(v.x), y(v.y), z(z), w(w) {}

Vec4::~Vec4() {}

Vec4& Vec4::operator=(const Vec4& v) {
    if (this != &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
    }
    return *this;
}

Vec4& Vec4::operator+=(const Vec4& v) {
    x += v.x;
    y += v.y;
    z += v.z;
    w += v.w;
    return *this;
}

Vec4& Vec4::operator-=(const Vec4& v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    w -= v.w;
    return *this;
}

Vec4& Vec4::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    w *= scalar;
    return *this;
}

Vec4& Vec4::operator/=(double scalar) {
    if (scalar != 0.0f) {
        double invScalar = 1.0f / scalar;
        x *= invScalar;
        y *= invScalar;
        z *= invScalar;
        w *= invScalar;
    }
    return *this;
}

Vec4 Vec4::operator+(const Vec4& v) const {
    return Vec4(x + v.x, y + v.y, z + v.z, w + v.w);
}

Vec4 Vec4::operator-(const Vec4& v) const {
    return Vec4(x - v.x, y - v.y, z - v.z, w - v.w);
}

Vec4 Vec4::operator*(double scalar) const {
    return Vec4(x * scalar, y * scalar, z * scalar, w * scalar);
}

Vec4 Vec4::operator/(double scalar) const {
    if (scalar != 0.0f) {
        double invScalar = 1.0f / scalar;
        return Vec4(x * invScalar, y * invScalar, z * invScalar, w * invScalar);
    }
    return *this;
}

Vec4 Vec4::operator-() const {
    return Vec4(-x, -y, -z, -w);
}

bool Vec4::operator==(const Vec4& v) const {
    return (x == v.x && y == v.y && z == v.z && w == v.w);
}

bool Vec4::operator!=(const Vec4& v) const {
    return !(*this == v);
}

double Vec4::length() const {
    return std::sqrt(x * x + y * y + z * z + w * w);
}

double Vec4::lengthSquared() const {
    return x * x + y * y + z * z + w * w;
}

Vec4 Vec4::normalized() const {
    double len = length();
    if (len > 0.0f) {
        return *this / len;
    }
    return *this;
}

void Vec4::normalize() {
    double len = length();
    if (len > 0.0f) {
        *this /= len;
    }
}

Vec4 Vec4::lerp(const Vec4& v, double t) const {
    return (1.0f - t) * *this + t * v;
}

double Vec4::dot(const Vec4& v) const {
    return x * v.x + y * v.y + z * v.z + w * v.w;
}

double Vec4::distance(const Vec4& v) const {
    return (*this - v).length();
}

double Vec4::distanceSquared(const Vec4& v) const {
    return (*this - v).lengthSquared();
}

Vec2 Vec4::toVec2() const {
    return Vec2(x, y);
}

Vec3 Vec4::toVec3() const {
    return Vec3(x, y, z);
}

// Opérateurs externes
Vec2 operator*(double scalar, const Vec2& v) {
    return v * scalar;
}

std::ostream& operator<<(std::ostream& os, const Vec2& v) {
    os << "Vec2(" << v.x << ", " << v.y << ")";
    return os;
}

Vec3 operator*(double scalar, const Vec3& v) {
    return v * scalar;
}

std::ostream& operator<<(std::ostream& os, const Vec3& v) {
    os << "Vec3(" << v.x << ", " << v.y << ", " << v.z << ")";
    return os;
}

Vec4 operator*(double scalar, const Vec4& v) {
    return v * scalar;
}

std::ostream& operator<<(std::ostream& os, const Vec4& v) {
    os << "Vec4(" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")";
    return os;
}
