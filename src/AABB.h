#ifndef _RTW_AABB_H_
#define _RTW_AABB_H_

#include "Interval.h"

class Ray;
class Vector3;

class AABB {
public:
    AABB();
    AABB(const Interval &x, const Interval &y, const Interval &z);
    AABB(const Vector3 &a, const Vector3 &b);
    AABB(const AABB &box1, const AABB &box2);

    friend AABB operator+(const AABB &box, const Vector3 &offset);

    const Interval& axisInterval(int n) const;
    bool hit(const Ray &r, Interval ray_t) const;
    int longestAxis() const;

    static const AABB empty, universe;

private:
    void padToMinimums();

    Interval x, y, z;
};

AABB operator+(const AABB &box, const Vector3 &offset);
AABB operator+(const Vector3 &offset, const AABB &box);

#endif
