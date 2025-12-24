#include "BVH.h"

#include <algorithm>
#include <vector>
#include <memory>

#include "AABB.h"
#include "Common.h"
#include "Hittable.h"
#include "HittableList.h"
#include "Interval.h"
#include "Ray.h"

BVHNode::BVHNode(HittableList list)
    : BVHNode{list.objects, 0, list.objects.size()}
{}

BVHNode::BVHNode(std::vector<std::shared_ptr<Hittable>> &objects, size_t start, size_t end)
    : m_left{}, m_right{}, m_bbox{}
{
    m_bbox = AABB::empty;
    for (size_t i = start; i < end; ++i) {
        m_bbox = AABB{m_bbox, objects[i]->boundingBox()};
    }

    int axis = m_bbox.longestAxis();
    auto comparator = (axis == 0) ? boxXCompare
        : (axis == 1) ? boxYCompare
        : boxZCompare;

    size_t object_span = end - start;
    if (object_span == 1) {
        m_left = m_right = objects[start];
    } else if (object_span == 2) {
        m_left = objects[start];
        m_right = objects[start + 1];
    } else {
        std::sort(std::begin(objects) + start, std::begin(objects) + end, comparator);
        size_t mid = start + object_span / 2;
        m_left = std::make_shared<BVHNode>(objects, start, mid);
        m_right = std::make_shared<BVHNode>(objects, mid, end);
    }
}

bool BVHNode::hit(const Ray &r, Interval ray_t, HitRecord &rec) const {
    if (!m_bbox.hit(r, ray_t)) return false;
    
    bool hit_left = m_left->hit(r, ray_t, rec);
    // If we got a hit on the left side, only check nearer hits on the other side.
    if (hit_left) ray_t.max = rec.t;
    bool hit_right = m_right->hit(r, ray_t, rec);
    return hit_left || hit_right;
}

const AABB& BVHNode::boundingBox() const {
    return m_bbox;
}

bool BVHNode::boxCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b, int axis) {
    Interval a_axis_interval = a->boundingBox().axisInterval(axis);
    Interval b_axis_interval = b->boundingBox().axisInterval(axis);
    return a_axis_interval.min < b_axis_interval.min;
}

bool BVHNode::boxXCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
    return boxCompare(a, b, 0);
}

bool BVHNode::boxYCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
    return boxCompare(a, b, 1);
}

bool BVHNode::boxZCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b) {
    return boxCompare(a, b, 2);
}
