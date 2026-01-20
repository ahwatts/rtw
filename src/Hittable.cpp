#include "Hittable.h"

#include "Ray.h"

void HitRecord::set_face_normal(const Ray &r, const Vector3 &outward_normal) {
    front_face = dot(r.direction(), outward_normal) < 0;
    normal = front_face ? outward_normal : -outward_normal;
}

double Hittable::pdfValue(const Vector3 &origin, const Vector3 &direction) const {
    return 0.0;
}

Vector3 Hittable::random(const Vector3 &origin) const {
    return Vector3{1, 0, 0};
}

bool Hittable::empty() const {
    return false;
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

RotateY::RotateY(std::shared_ptr<Hittable> object, double angle)
: m_object{object},
  m_sin_theta{},
  m_cos_theta{},
  m_bbox{}
{
    double radians = degreesToRadians(angle);
    m_sin_theta = std::sin(radians);
    m_cos_theta = std::cos(radians);

    AABB bbox = object->boundingBox();
    Vector3 min{RTW_INFINITY, RTW_INFINITY, RTW_INFINITY};
    Vector3 max{-RTW_INFINITY, -RTW_INFINITY, -RTW_INFINITY};

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                double x = i*bbox.x.max + (1 - i)*bbox.x.min;
                double y = j*bbox.y.max + (1 - j)*bbox.y.min;
                double z = k*bbox.z.max + (1 - k)*bbox.z.min;

                // Translate the corner from object space to world space.
                double newx = m_cos_theta*x + m_sin_theta*z;
                double newz = -m_sin_theta*x + m_cos_theta*z;
                Vector3 test{newx, y, newz};

                for (int l = 0; l < 3; ++l) {
                    min.e[l] = std::fmin(min.e[l], test.e[l]);
                    max.e[l] = std::fmax(max.e[l], test.e[l]);
                }
            }
        }
    }

    m_bbox = AABB{min, max};
}

bool RotateY::hit(const Ray &r, Interval ray_t, HitRecord &rec) const {
    // Translate r from world space to object space.
    const Vector3& ro = r.origin();
    Vector3 origin = Vector3{
        m_cos_theta*ro.x - m_sin_theta*ro.z,
        ro.y,
        m_cos_theta*ro.z + m_sin_theta*ro.x
    };

    const Vector3& rd = r.direction();
    Vector3 direction = Vector3{
        m_cos_theta*rd.x - m_sin_theta*rd.z,
        rd.y,
        m_cos_theta*rd.z + m_sin_theta*rd.x
    };
    Ray rot_r{origin, direction};

    // Test if the object was hit in object space.
    if (!m_object->hit(rot_r, ray_t, rec)) {
        return false;
    }

    // Translate the position and normal from object space back to world space.
    rec.p = Vector3{
        m_cos_theta*rec.p.x + m_sin_theta*rec.p.z,
        rec.p.y,
        m_cos_theta*rec.p.z - m_sin_theta*rec.p.x
    };

    // In the case of a non-uniform scale, we'd need to use the inverse
    // transpose of the rotation to transform the normal, but there's no
    // non-uniform scaling yet.
    rec.normal = Vector3{
        m_cos_theta*rec.normal.x + m_sin_theta*rec.normal.z,
        rec.normal.y,
        m_cos_theta*rec.normal.z - m_sin_theta*rec.normal.x
    };

    return true;
}

const AABB &RotateY::boundingBox() const {
    return m_bbox;
}
