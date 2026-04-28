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
}


#endif