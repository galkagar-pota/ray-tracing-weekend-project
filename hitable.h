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
        std::shared_ptr<material> mat_ptr;
        bool front_face;

        void set_front_face(const gal::ray& r, const gal::vec3& out_ward_normal) {
            front_face = dot(r.direction(), out_ward_normal) < 0;
            normal = front_face ? out_ward_normal : -out_ward_normal;
        }
};

class hitable {
public:
    virtual bool hit(const gal::ray& r, interval ray_t, hit_record& rec) const = 0;
};

#endif //RAY_TRACYING_HITABLE_H