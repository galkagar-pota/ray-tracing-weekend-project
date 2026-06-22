//
// Created by Gal Kagarlitsky on 10/05/2026.
//

#ifndef RAY_TRACYING_COLOR_H
#define RAY_TRACYING_COLOR_H

#include "vec3.h"
#include "interval.h"
#include <iostream>

inline float linear_to_gamma(float comp) {
    return sqrt(comp);
}

void write_color(std::ostream& out, gal::color color_pixel) {
    static const interval intensity(0.000f, 0.999f);

    out << static_cast<int>(256 * intensity.clamp(linear_to_gamma(color_pixel.x()))) << ' '
        << static_cast<int>(256 * intensity.clamp(linear_to_gamma(color_pixel.y()))) << ' '
        << static_cast<int>(256 * intensity.clamp(linear_to_gamma(color_pixel.z()))) << '\n';
}


#endif //RAY_TRACYING_COLOR_H