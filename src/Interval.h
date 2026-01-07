#ifndef _RTW_INTERVAL_H_
#define _RTW_INTERVAL_H_

class Interval {
public:
    Interval();
    Interval(double min, double max);
    Interval(const Interval &a, const Interval &b);

    double size() const;
    bool contains(double x) const;
    bool surrounds(double x) const;
    double clamp(double x) const;
    Interval expand(double delta) const;

    double min, max;

    static const Interval empty, universe;
};

Interval operator+(const Interval &interval, double offset);
Interval operator+(double offset, const Interval &interval);

#endif
