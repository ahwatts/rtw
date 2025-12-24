#include "HittableList.h"

HittableList::HittableList()
: objects{},
  m_bbox{}
{}

HittableList::HittableList(std::shared_ptr<Hittable> object)
: objects{},
  m_bbox{}
{
    add(object);
}

void HittableList::clear() {
    objects.clear();
}

void HittableList::add(std::shared_ptr<Hittable> object) {
    objects.push_back(object);
    m_bbox = AABB{m_bbox, object->boundingBox()};
}

bool HittableList::hit(const Ray &r, Interval ray_t, HitRecord &rec) const {
    HitRecord temp_record;
    bool hit_anything = false;
    double closest_so_far = ray_t.max;

    for (const auto& object : objects) {
        if (object->hit(r, Interval{ray_t.min, closest_so_far}, temp_record)) {
            hit_anything = true;
            closest_so_far = temp_record.t;
            rec = temp_record;
        }
    }

    return hit_anything;
}

const AABB& HittableList::boundingBox() const {
    return m_bbox;
}
