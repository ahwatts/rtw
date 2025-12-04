#include "Ray.h"
#include "Vector3.h"

Ray::Ray()
: orig{},
  dir{}
{}

Ray::Ray(const Vector3 &origin, const Vector3 &direction)
: orig{origin},
  dir{direction}
{}

const Vector3& Ray::origin() const {
    return orig;
}

const Vector3& Ray::direction() const {
    return dir;
}

Vector3 Ray::at(double t) const {
    return orig + t*dir;
}
