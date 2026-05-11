//
// Created by Gal Kagarlitsky on 01/05/2026.
//

#ifndef RAY_TRACYING_HITABLE_H
#define RAY_TRACYING_HITABLE_H

#include "ray.h"
#include "interval.h"

class material;

class hit_record {
    public:
        float t;
        gal::vec3 p;
        gal::vec3 normal;
        gal::color attenuation;
        gal::ray scattered;
        material* mat_ptr;
};

class hitable {
public:
    virtual bool hit(const gal::ray& r, interval ray_t, hit_record& rec) const = 0;
};

#endif //RAY_TRACYING_HITABLE_H