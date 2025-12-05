#include "Hittable.h"
#include "Ray.h"
#include "Vector3.h"

void HitRecord::set_face_normal(const Ray &r, const Vector3 &outward_normal) {
    front_face = dot(r.direction(), outward_normal);
    normal = front_face ? outward_normal : -outward_normal;
}
