#include "Hittable.h"

#include "Ray.h"

void HitRecord::set_face_normal(const Ray &r, const Vector3 &outward_normal) {
    front_face = dot(r.direction(), outward_normal) < 0;
    normal = front_face ? outward_normal : -outward_normal;
}

Translate::Translate(std::shared_ptr<Hittable> object, const Vector3 &offset)
: m_object{object},
  m_offset{offset},
  m_bbox{object->boundingBox() + offset}
{}

bool Translate::hit(const Ray &r, Interval ray_t, HitRecord &rec) const {
    Ray offset_r{r.origin() - m_offset, r.direction(), r.time()};
    if (!m_object->hit(offset_r, ray_t, rec)) {
        return false;
    }

    rec.p += m_offset;
    return true;
}

const AABB &Translate::boundingBox() const {
    return m_bbox;
}
