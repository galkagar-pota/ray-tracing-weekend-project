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
        ray(const vec3& origin, const vec3& direction) : orig(origin), dir(direction) {};
        point3 origin() const { return orig; }
        vec3 direction() const { return dir; }
        point3 point_at_param(const float t) const {
            return orig + t*dir;
        }
    private:
        point3 orig;
        vec3 dir;
    };
    }


#endif