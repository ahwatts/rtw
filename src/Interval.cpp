#include "Interval.h"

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

double Interval::size() const {
    return max - min;
}

bool Interval::contains(double x) const {
    return min <= x && x <= max;
}

bool Interval::surrounds(double x) const {
    return min < x && x < max;
}

double Interval::clamp(double x) const
{
    if (x < min) return min;
    if (x > max) return max;
    return x;
}
