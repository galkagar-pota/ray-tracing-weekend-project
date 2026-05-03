//
// Created by Gal Kagarlitsky on 01/05/2026.
//

#ifndef RAY_TRACYING_HITABLE_H
#define RAY_TRACYING_HITABLE_H

#include "ray.h"

struct hit_record {
    float t;
    gal::vec3 p;
    gal::vec3 normal;
};

class hitable {
public:
    virtual bool hit(const gal::ray& r, float t_min, float t_max, hit_record& rec) const = 0;
};

#endif //RAY_TRACYING_HITABLE_H