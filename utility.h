//
// Created by Gal Kagarlitsky on 01/06/2026.
//

#ifndef RAY_TRACYING_UTILLITY_H
#define RAY_TRACYING_UTILLITY_H

#include <cmath>
#include <random>

const double pi = 3.1415926535897932385;

inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

inline float random_float() {
    static std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
    static std::mt19937 generator;
    return distribution(generator);
}

inline float random_float(float min, float max) {
    return min + (max - min) * random_float();
}

#endif //RAY_TRACYING_UTILLITY_H