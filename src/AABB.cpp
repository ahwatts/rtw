#include "AABB.h"

#include "Interval.h"
#include "Ray.h"
#include "Vector3.h"

const AABB AABB::empty{Interval::empty, Interval::empty, Interval::empty};
const AABB AABB::universe{Interval::universe, Interval::universe, Interval::universe};

AABB::AABB()
: x{}, y{}, z{}
{
    padToMinimums();
}

AABB::AABB(const Interval &x, const Interval &y, const Interval &z)
: x{x}, y{y}, z{z}
{
    padToMinimums();
}

AABB::AABB(const Vector3 &a, const Vector3 &b) : AABB{} {
    x = (a.x <= b.x) ? Interval{a.x, b.x} : Interval{b.x, a.x};
    y = (a.y <= b.y) ? Interval{a.y, b.y} : Interval{b.y, a.y};
    z = (a.z <= b.z) ? Interval{a.z, b.z} : Interval{b.z, a.z};
}

AABB::AABB(const AABB &box1, const AABB &box2)
    : x{box1.x, box2.x}, y{box1.y, box2.y}, z{box1.z, box2.z}
{}

const Interval &AABB::axisInterval(int n) const {
    switch (n) {
    case 0:
        return x;
    case 1:
        return y;
    default:
        return z;
    }
}

bool AABB::hit(const Ray &r, Interval ray_t) const {
    const Vector3 &ray_origin = r.origin();
    const Vector3 &ray_dir = r.direction();
    for (int axis = 0; axis < 3; ++axis) {
        const Interval& ab = axisInterval(axis);
        const double dir_inv = 1.0 / ray_dir[axis];

        double t0 = (ab.min - ray_origin[axis]) * dir_inv;
        double t1 = (ab.max - ray_origin[axis]) * dir_inv;

        if (t0 < t1) {
            if (t0 > ray_t.min) ray_t.min = t0;
            if (t1 < ray_t.max) ray_t.max = t1;
        } else {
            if (t1 > ray_t.min) ray_t.min = t1;
            if (t0 < ray_t.max) ray_t.max = t0;
        }

        if (ray_t.max <= ray_t.min) {
            return false;
        }
    }
    return true;
}

int AABB::longestAxis() const
{
    if (x.size() > y.size()) {
        return x.size() > z.size() ? 0 : 2;
    } else {
        return y.size() > z.size() ? 1 : 2;
    }
}

void AABB::padToMinimums() {
    double delta = 1e-4;
    if (x.size() < delta) { x = x.expand(delta); }
    if (y.size() < delta) { y = y.expand(delta); }
    if (z.size() < delta) { z = z.expand(delta); }
}

AABB operator+(const AABB &box, const Vector3 &offset) {
    return AABB{box.x + offset.x, box.y + offset.y, box.z + offset.z};
}

AABB operator+(const Vector3 &offset, const AABB &box) {
    return box + offset;
}
