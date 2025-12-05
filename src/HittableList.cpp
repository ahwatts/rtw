#include <memory>
#include <vector>

#include "Hittable.h"
#include "HittableList.h"
#include "Ray.h"

HittableList::HittableList()
: objects{}
{}

HittableList::HittableList(std::shared_ptr<Hittable> object)
: objects{}
{
    add(object);
}

void HittableList::clear() {
    objects.clear();
}

void HittableList::add(std::shared_ptr<Hittable> object) {
    objects.push_back(object);
}

bool HittableList::hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &rec) const {
    HitRecord temp_record;
    bool hit_anything = false;
    double closest_so_far = ray_tmax;

    for (const auto& object : objects) {
        if (object->hit(r, ray_tmin, closest_so_far, temp_record)) {
            hit_anything = true;
            closest_so_far = temp_record.t;
            rec = temp_record;
        }
    }

    return hit_anything;
}
