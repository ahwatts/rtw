#include "Vector3.h"

#include <cmath>
#include <numbers>

#include "Common.h"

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

Vector3 Vector3::reflect(const Vector3 &normal) const
{
    return *this - 2.0*this->dot(normal)*normal;
}

Vector3 Vector3::refract(const Vector3 &normal, double eta) const {
    Vector3 normThis = normalized();
    double cosTheta = -normThis.dot(normal);
    Vector3 perp = eta*(normThis + cosTheta*normal);
    Vector3 para = normal * -std::sqrt(std::fabs(1.0 - perp.lengthSquared()));
    return perp + para;
}

Vector3& Vector3::normalize() {
    return *this /= length();
}

Vector3 Vector3::normalized() const {
    return *this / length();
}

bool Vector3::nearZero() const {
    static double min = 1e-8;
    return (std::fabs(x) < min && std::fabs(y) < min && std::fabs(z) < min);
}

Vector3 Vector3::random() {
    return Vector3{randomDouble(), randomDouble(), randomDouble()};
}

Vector3 Vector3::random(double min, double max) {
    return Vector3{randomDouble(min, max), randomDouble(min, max), randomDouble(min, max)};
}

Vector3 Vector3::randomUnit() {
    while (true) {
        // In the unit cube from all -1's to all +1's.
        Vector3 p = Vector3::random(-1, 1);

        // Reject anything not inside the unit sphere, so we don't favor the
        // directions that point towards the corners. Also rule out the area
        // near the center of the sphere, as it will yield a bogus result with a
        // magnitude near 0.
        double m2 = p.lengthSquared();
        if (m2 <= 1 && m2 >= 1e-160) {
            // Normalize the result.
            return p.normalized();
        }
    }
}

Vector3 Vector3::randomOnHemisphere(const Vector3 &normal) {
    Vector3 p = Vector3::randomUnit();
    if (p.dot(normal) > 0.0) {
        return p;
    } else {
        return -p;
    }
}

Vector3 Vector3::randomInUnitDisk() {
    while (true) {
        Vector3 p = Vector3{randomDouble(-1, 1), randomDouble(-1, 1), 0};
        if (p.lengthSquared() < 1) {
            return p;
        }
    }
}

Vector3 Vector3::randomCosineDirection() {
    double r1 = randomDouble();
    double r2 = randomDouble();
    double phi = 2.0 * std::numbers::pi * r1;
    double sqrtr2 = std::sqrt(r2);
    return Vector3{
        std::cos(phi) * sqrtr2,
        std::sin(phi) * sqrtr2,
        std::sqrt(1.0 - r2),
    };
}

Vector3 Vector3::randomToSphere(double radius, double distance_squared) {
    double r1 = randomDouble();
    double r2 = randomDouble();
    double z = 1 + r2*(std::sqrt(1 - radius*radius/distance_squared) - 1);
    double phi = 2*std::numbers::pi*r1;
    double x = std::cos(phi)*std::sqrt(1 - z*z);
    double y = std::sin(phi)*std::sqrt(1 - z*z);
    return Vector3{x, y, z};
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
