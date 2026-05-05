//
// Created by Gal Kagarlitsky on 27/04/2026.
//

#ifndef RAY_H
#define RAY_H
#include "vec3.h"
namespace gal {
    class ray {
    public:
        ray() = default;
        ray(const vec3& origin, const vec3& direction) : A(origin), B(direction) {};
        vec3 origin() const { return A; }
        vec3 direction() const { return B; }
        vec3 point_at_param(const float t) const {
            return A + t*B;
        }
    private:
        vec3 A;
        vec3 B;
    };

    class camera {
        public:
        camera() {
            lower_left_corner = vec3(-2.0, -1.0, -1.0);
            horizontal = vec3(4.0, 0.0, 0.0);
            vertical = vec3(0.0, 2.0, 0.0);
            origin = vec3(0.0, 0.0, 0.0);
        }
        ray get_ray(float u, float v) const {
            return ray(origin, lower_left_corner + u*horizontal + v*vertical - origin);
        }
        vec3 origin;
        vec3 lower_left_corner;
        vec3 horizontal;
        vec3 vertical;
        };
    }


#endif