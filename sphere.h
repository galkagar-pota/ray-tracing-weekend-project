//
// Created by Gal Kagarlitsky on 01/05/2026.
//

#ifndef RAY_TRACYING_SPHERE_H
#define RAY_TRACYING_SPHERE_H

#include "hitable.h"

    class sphere: public hitable {
    public:
        sphere() : center(gal::vec3(0, 0, 0)), radius(0) {}
        sphere(gal::vec3 cen, float r) : center(cen), radius(r) {};
        virtual bool hit(const gal::ray& r, float t_min, float t_max, hit_record& rec) const;
        gal::vec3 center;
        float radius;
};

inline bool sphere::hit(const gal::ray& r, float t_min, float t_max , hit_record& rec) const {
    gal::vec3 oc = r.origin() - center;
    float a = dot(r.direction(), r.direction());
    float b = dot(oc, r.direction());
    float c = dot(oc , oc) - radius * radius;
    float discriminant = b * b - a * c;
    if (discriminant > 0) {
        float temp = (-b - sqrt(discriminant)) / a;
        if (temp > t_min && temp < t_max) {
            rec.t = temp;
            rec.p = r.point_at_param(rec.t);
            rec.normal = (rec.p - center) / radius;
            return true;
        }
        temp = (-b + sqrt(b*b - a*c)) / a;
        if (temp < t_max && temp > t_min) {
            rec.t = temp;
            rec.p = r.point_at_param(rec.t);
            rec.normal = (rec.p - center) / radius;
            return true;
        }
    }
    return false;
}

class hitable_list : public hitable {
    public:
    hitable_list() : list(NULL) , list_size(0) {}
    hitable_list(hitable **l , int n) {list = l; list_size = n;}
    virtual bool hit(const gal::ray& r , float t_min, float t_max, hit_record& rec) const;
    hitable **list;
    int list_size;
};

bool hitable_list::hit(const gal::ray& r , float t_min, float t_max, hit_record& rec) const {
    hit_record temp_rec;
    bool hit_anything = false;
    float closest_so_far = t_max;
    for (int i = 0 ; i < list_size ; i++) {
        if (list[i]->hit(r, t_min, closest_so_far, temp_rec)) {
            hit_anything = true;
            closest_so_far = temp_rec.t;
            rec = temp_rec;
        }
    }
    return hit_anything;
}

#endif //RAY_TRACYING_SPHERE_H