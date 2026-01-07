#include "Interval.h"

#include <algorithm>

#include "Common.h"

const Interval Interval::empty{+RTW_INFINITY, -RTW_INFINITY};
const Interval Interval::universe{-RTW_INFINITY, +RTW_INFINITY};

Interval::Interval()
: min{+RTW_INFINITY},
  max{-RTW_INFINITY}
{}

Interval::Interval(double min, double max)
: min{min},
  max{max}
{}

Interval::Interval(const Interval &a, const Interval &b)
: min{std::min(a.min, b.min)},
  max{std::max(a.max, b.max)}
{}

double Interval::size() const {
    return max - min;
}

bool Interval::contains(double x) const {
    return min <= x && x <= max;
}

bool Interval::surrounds(double x) const {
    return min < x && x < max;
}

double Interval::clamp(double x) const {
    if (x < min) return min;
    if (x > max) return max;
    return x;
}

Interval Interval::expand(double delta) const {
    double padding = delta / 2;
    return Interval{min - padding, max + padding};
}

Interval operator+(const Interval &interval, double offset) {
    return Interval{interval.min + offset, interval.max + offset};
}

Interval operator+(double offset, const Interval &interval) {
    return interval + offset;
}
