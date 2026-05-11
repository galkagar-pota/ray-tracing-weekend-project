//
// Created by Gal Kagarlitsky on 05/05/2026.
//

#ifndef RAY_TRACYING_MATERIAL_H
#define RAY_TRACYING_MATERIAL_H
#include "hitable.h"
#include "ray.h"
class material;

// class lambertian : public material {
//     public:
//     lambertian(const vec3& a) : albedo(a) {}
//     virtual bool scatter(const gal::ray& r , const hit_record& rec,gal::vec3& attenation, ray& scattered) const {
//         vec3 target = rec.p + rec.normal + random_in_unit_shpere();
//     }
// };

#endif //RAY_TRACYING_MATERIAL_H