#include "../includes/Utils/Int2.hpp"

Int2::Int2() : x(0), y(0) {}

Int2::Int2(int x, int y) : x(x), y(y) {}

Int2::Int2(const Int2& v) : x(v.x), y(v.y) {}

Int2::~Int2() {}

Int2& Int2::operator=(const Int2& v) {
    if (this != &v) {
        x = v.x;
        y = v.y;
    }
    return *this;
}

Int2& Int2::operator+=(const Int2& v) {
    x += v.x;
    y += v.y;
    return *this;
}

Int2& Int2::operator-=(const Int2& v) {
    x -= v.x;
    y -= v.y;
    return *this;
}

Int2& Int2::operator*=(int scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}

Int2& Int2::operator/=(int scalar) {
    if (scalar != 0) {
        x /= scalar;
        y /= scalar;
    }
    return *this;
}

Int2 Int2::operator+(const Int2& v) const {
    return Int2(x + v.x, y + v.y);
}

Int2 Int2::operator-(const Int2& v) const {
    return Int2(x - v.x, y - v.y);
}

Int2 Int2::operator*(int scalar) const {
    return Int2(x * scalar, y * scalar);
}

Int2 Int2::operator/(int scalar) const {
    if (scalar != 0) {
        return Int2(x / scalar, y / scalar);
    }
    return *this;
}

Int2 Int2::operator-() const {
    return Int2(-x, -y);
}

bool Int2::operator==(const Int2& v) const {
    return (x == v.x && y == v.y);
}

bool Int2::operator!=(const Int2& v) const {
    return !(*this == v);
}
