#include "Common.h"

#include <cmath>
#include <limits>
#include <numbers>
#include <random>

const double RTW_INFINITY = std::numeric_limits<double>::infinity();

int randomInt(int min, int max) {
    return static_cast<int>(randomDouble(min, max + 1));
}

double randomDouble() {
    static std::uniform_real_distribution<double> dist{0.0, 1.0};
    static std::random_device rand;
    static std::default_random_engine generator{rand()};
    return dist(generator);
}

double randomDouble(double min, double max) {
    return min + (max - min)*randomDouble();
}

double linearToGamma(double linear) {
    if (linear > 0) {
        return std::sqrt(linear);
    } else {
        return 0;
    }
}

double degreesToRadians(double degrees) {
    return degrees * std::numbers::pi / 180.0;
}
