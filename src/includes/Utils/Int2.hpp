#ifndef INT2_HPP
#define INT2_HPP

class Int2 {
public:
    int x;
    int y;

    Int2();
    Int2(int x, int y);
    Int2(const Int2& v);
    ~Int2();

    Int2& operator=(const Int2& v);
    Int2& operator+=(const Int2& v);
    Int2& operator-=(const Int2& v);
    Int2& operator*=(int scalar);
    Int2& operator/=(int scalar);

    Int2 operator+(const Int2& v) const;
    Int2 operator-(const Int2& v) const;
    Int2 operator*(int scalar) const;
    Int2 operator/(int scalar) const;
    Int2 operator-() const; // Négation

    bool operator==(const Int2& v) const;
    bool operator!=(const Int2& v) const;
};

#endif // INT2_HPP
