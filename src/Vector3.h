#ifndef _RTW_VEC3_H_
#define _RTW_VEC3_H_

#include <format>
#include <string>

class Vector3 {
public:
    Vector3();
    Vector3(double e0, double e1, double e2);

    Vector3 operator-() const;
    Vector3& operator*=(double t);
    Vector3& operator/=(double t);

    double length() const;
    double lengthSquared() const;

    union {
        double e[3];
        struct {
            double x, y, z;
        };
        struct {
            double r, g, b;
        };
    };
};

template<typename CharType>
struct std::formatter<Vector3, CharType> : std::formatter<std::string, CharType>
{
    template<typename FormatContext>
    auto format(Vector3 v, FormatContext &ctx) const {
        return std::formatter<std::string, CharType>::format(
            std::format("[{}, {}, {}]", v.e[0], v.e[1], v.e[2]),
            ctx
        );
    }
};

#endif
