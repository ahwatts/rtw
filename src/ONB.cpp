#include "ONB.h"

#include <cmath>

ONB::ONB(const Vector3 &n) {
    m_axes[2] = n.normalized();

    // Cross n with the x axis, unless it's nearly parallel to the x axis, in 
    // which case use the y axis.
    Vector3 a = std::abs(m_axes[2].x) > 0.9 ? Vector3{0, 1, 0} : Vector3{1, 0, 0};

    m_axes[1] = m_axes[2].cross(a);
    m_axes[0] = m_axes[2].cross(m_axes[1]);
}

Vector3 ONB::transform(const Vector3 &v) const {
    return v[0]*m_axes[0] + v[1]*m_axes[1] + v[2]*m_axes[2];
}
