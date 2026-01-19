#ifndef _RTW_ONB_H_
#define _RTW_ONB_H_

#include "Vector3.h"

class ONB {
public:
    ONB(const Vector3 &n);
    
    inline const Vector3& u() const { return m_axes[0]; }
    inline const Vector3& v() const { return m_axes[1]; }
    inline const Vector3& w() const { return m_axes[2]; }

    Vector3 transform(const Vector3 &v) const;

private:
    Vector3 m_axes[3];
};

#endif