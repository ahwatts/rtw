#ifndef _RTW_INTERVAL_H_
#define _RTW_INTERVAL_H_

class Interval {
public:
    Interval();
    Interval(double min, double max);

    double size() const;
    bool contains(double x) const;
    bool surrounds(double x) const;
    double clamp(double x) const;

    double min, max;

    static const Interval empty, universe;
};

#endif
