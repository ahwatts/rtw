#ifndef _RTW_RAY_H_
#define _RTW_RAY_H_

#include "Vector3.h"

class Ray {
public:
    Ray();
    Ray(const Vector3 &origin, const Vector3 &direction);
    Ray(const Vector3 &origin, const Vector3 &direction, double time);

    const Vector3& origin() const;
    const Vector3& direction() const;
    double time() const;

    Vector3 at(double t) const;

private:
    Vector3 orig, dir;
    double tm;
};

#endif
