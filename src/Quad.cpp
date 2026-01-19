#include "Quad.h"

#include "Common.h"

Quad::Quad(const Vector3 &q, const Vector3 &u, const Vector3 &v, std::shared_ptr<Material> mat)
: m_origin{q},
  m_u_axis{u},
  m_v_axis{v},
  m_mat{mat},
  m_bbox{},
  m_normal{},
  m_d{0},
  m_w{},
  m_area{0}
{
    Vector3 n = m_u_axis.cross(m_v_axis);
    m_normal = n.normalized();
    m_d = m_normal.dot(m_origin);
    m_w = n / (n.dot(n));
    m_area = n.length();
    setBoundingBox();
}

bool Quad::hit(const Ray &r, Interval ray_t, HitRecord &rec) const {
    double denom = m_normal.dot(r.direction());

    // Return false if the ray is parallel to the plane.
    if (std::fabs(denom) < 1e-8) {
        return false;
    }

    double t = (m_d - m_normal.dot(r.origin())) / denom;

    // Return false if the interval doesn't contain the hit parameter.
    if (!ray_t.contains(t)) {
        return false;
    }

    Vector3 intersection = r.at(t);
    Vector3 planar_hitpoint = intersection - m_origin;
    double alpha = m_w.dot(planar_hitpoint.cross(m_v_axis));
    double beta = m_w.dot(m_u_axis.cross(planar_hitpoint));

    if (!isInterior(alpha, beta, rec)) {
        return false;
    }

    rec.p = intersection;
    rec.t = t;
    rec.mat = m_mat;
    rec.set_face_normal(r, m_normal);

    return true;
}

const AABB &Quad::boundingBox() const {
    return m_bbox;
}

double Quad::pdfValue(const Vector3 &origin, const Vector3 &direction) const {
    HitRecord rec;

    // If a ray from the origin in the direction doesn't hit this Quad, return 0.
    if (!hit(Ray{origin, direction}, Interval{0.001, RTW_INFINITY}, rec)) {
        return 0.0;
    }

    double distance_squared = rec.t * rec.t * direction.lengthSquared();
    double cosine = std::abs(direction.dot(rec.normal) / direction.length());
    return distance_squared / (cosine * m_area);
}

Vector3 Quad::random(const Vector3 &origin) const {
    Vector3 p = m_origin + (randomDouble()*m_u_axis) + (randomDouble()*m_v_axis);
    return p - origin;
}

void Quad::setBoundingBox() {
    AABB bbox_diagonal_1{m_origin, m_origin + m_u_axis + m_v_axis};
    AABB bbox_diagonal_2{m_origin + m_u_axis, m_origin + m_v_axis};
    m_bbox = AABB{bbox_diagonal_1, bbox_diagonal_2};
}

bool Quad::isInterior(double a, double b, HitRecord &rec) const {
    Interval unit = Interval{0, 1};
    if (unit.contains(a) && unit.contains(b)) {
        rec.u = a;
        rec.v = b;
        return true;
    } else {
        return false;
    }
}

std::shared_ptr<HittableList> make_box(const Vector3 &a, const Vector3 &b, std::shared_ptr<Material> mat) {
    Vector3 min = Vector3{std::fmin(a.x, b.x), std::fmin(a.y, b.y), std::fmin(a.z, b.z)};
    Vector3 max = Vector3{std::fmax(a.x, b.x), std::fmax(a.y, b.y), std::fmax(a.z, b.z)};

    Vector3 dx = Vector3{max.x - min.x, 0, 0};
    Vector3 dy = Vector3{0, max.y - min.y, 0};
    Vector3 dz = Vector3{0, 0, max.z - min.z};

    auto sides = std::make_shared<HittableList>();
    sides->add(std::make_shared<Quad>(Vector3{min.x, min.y, max.z}, dx, dy, mat));  // front
    sides->add(std::make_shared<Quad>(Vector3{max.x, min.y, max.z}, -dz, dy, mat)); // right
    sides->add(std::make_shared<Quad>(Vector3{max.x, min.y, min.z}, -dx, dy, mat)); // back
    sides->add(std::make_shared<Quad>(Vector3{min.x, min.y, min.z}, dz, dy, mat));  // left
    sides->add(std::make_shared<Quad>(Vector3{min.x, max.y, max.z}, dx, -dz, mat)); // top
    sides->add(std::make_shared<Quad>(Vector3{min.x, min.y, min.z}, dx, dz, mat));  // bottom
    return sides;
}
