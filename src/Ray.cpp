#include "Ray.h"

Ray::Ray()
: orig{},
  dir{},
  tm{0}
{}

Ray::Ray(const Vector3 &origin, const Vector3 &direction)
: orig{origin},
  dir{direction},
  tm{0}
{}

Ray::Ray(const Vector3 &origin, const Vector3 &direction, double time)
: orig{origin},
  dir{direction},
  tm{time}
{}

const Vector3& Ray::origin() const {
    return orig;
}

const Vector3& Ray::direction() const {
    return dir;
}

double Ray::time() const {
    return tm;
}

Vector3 Ray::at(double t) const {
    return orig + t*dir;
}
