#include "Common.h"

#include <limits>
#include <random>

const double RTW_INFINITY = std::numeric_limits<double>::infinity();

double randomDouble() {
    static std::uniform_real_distribution<double> dist{0.0, 1.0};
    static std::default_random_engine generator;
    return dist(generator);
}

double randomDouble(double min, double max) {
    return min + (max - min)*randomDouble();
}
