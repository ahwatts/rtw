#include "Vector3.h"

#include <cmath>

Vector3::Vector3()
: e{0.0, 0.0, 0.0}
{}

Vector3::Vector3(double e0, double e1, double e2)
: e{e0, e1, e2}
{}

double Vector3::operator[](int i) const {
    return e[i];
}

double& Vector3::operator[](int i) {
    return e[i];
}

Vector3 Vector3::operator-() const {
    return Vector3{-x, -y, -z};
}

Vector3 &Vector3::operator+=(const Vector3 &v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
}

Vector3& Vector3::operator*=(double t) {
    x *= t;
    y *= t;
    z *= t;
    return *this;
}

Vector3& Vector3::operator/=(double t) {
    x /= t;
    y /= t;
    z /= t;
    return *this;
}

double Vector3::length() const {
    return std::sqrt(lengthSquared());
}

double Vector3::lengthSquared() const {
    return dot(*this);
}

double Vector3::dot(const Vector3 &v) const {
    return ::dot(*this, v);
}

Vector3 Vector3::cross(const Vector3 &v) const {
    return ::cross(*this, v);
}

Vector3& Vector3::normalize() {
    return *this /= length();
}

Vector3 Vector3::normalized() const {
    return *this / length();
}

Vector3 operator+(const Vector3 &v1, const Vector3 &v2) {
    return Vector3{
        v1.x + v2.x,
        v1.y + v2.y,
        v1.z + v2.z,
    };
}

Vector3 operator-(const Vector3 &v1, const Vector3 &v2) {
    return Vector3{
        v1.x - v2.x,
        v1.y - v2.y,
        v1.z - v2.z,
    };
}

Vector3 operator*(const Vector3 &v1, const Vector3 &v2) {
    return Vector3{
        v1.x * v2.x,
        v1.y * v2.y,
        v1.z * v2.z,
    };
}

Vector3 operator*(const Vector3 &v, double d) {
    return Vector3{
        v.x * d,
        v.y * d,
        v.z * d,
    };
}

Vector3 operator*(double d, const Vector3 &v) {
    return v * d;
}

Vector3 operator/(const Vector3 &v, double d) {
    return Vector3{
        v.x / d,
        v.y / d,
        v.z / d,
    };
}

double dot(const Vector3 &v1, const Vector3 &v2) {
    return v1.x*v2.x + v1.y*v2.y + v1.z*v2.z;
}

Vector3 cross(const Vector3 &v1, const Vector3 &v2) {
    return Vector3{
        v1.y*v2.z - v1.z*v2.y,
        v1.z*v2.x - v1.x*v2.z,
        v1.x*v2.y - v1.y*v2.x,
    };
}
