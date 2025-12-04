#include <cmath>
#include <format>
#include <string>

#include "Vector3.h"

Vector3::Vector3()
: e{0.0, 0.0, 0.0}
{}

Vector3::Vector3(double e0, double e1, double e2)
: e{e0, e1, e2}
{}

Vector3 Vector3::operator-() const {
    return Vector3{-e[0], -e[1], -e[2]};
}

Vector3& Vector3::operator*=(double t) {
    e[0] *= t;
    e[1] *= t;
    e[2] *= t;
    return *this;
}

Vector3& Vector3::operator/=(double t) {
    e[0] /= t;
    e[1] /= t;
    e[2] /= t;
    return *this;
}

double Vector3::length() const {
    return std::sqrt(lengthSquared());
}

double Vector3::lengthSquared() const {
    return e[0]*e[0] + e[1]*e[1] + e[2]*e[2];
}
