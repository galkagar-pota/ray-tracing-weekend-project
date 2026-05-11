//
// Created by Gal Kagarlitsky on 01/05/2026.
//

#ifndef RAY_TRACYING_SPHERE_H
#define RAY_TRACYING_SPHERE_H

#include "hitable.h"

    class sphere: public hitable {
    public:
        sphere() : center(gal::vec3(0, 0, 0)), radius(0) , albedo(gal::vec3(0, 0, 0)) , metal(false) {}
        sphere(gal::vec3 cen, float r, gal::color albedo, bool metal) : center(cen), radius(r), albedo(albedo) , metal(metal) {};
        virtual bool hit(const gal::ray& r, interval ray_t, hit_record& rec) const;
        gal::vec3 center;
        float radius;
        gal::color albedo;
        bool metal;
};

inline bool sphere::hit(const gal::ray& r, interval ray_t , hit_record& rec) const {
    gal::vec3 oc = r.origin() - center;
    float a = dot(r.direction(), r.direction());
    float b = dot(oc, r.direction());
    float c = dot(oc , oc) - radius * radius;
    float discriminant = b * b - a * c;
    if (discriminant > 0) {
        float temp = (-b - sqrt(discriminant)) / a;
        if (ray_t.surrounds(temp)) {
            rec.t = temp;
            rec.p = r.point_at_param(rec.t);
            rec.normal = (rec.p - center) / radius;
            rec.attenuation = albedo;
            gal::vec3 direction{};
            if (metal) {
                direction = reflect(r.direction(), rec.normal);
            } else {
                direction = rec.normal + gal::random_in_unit_sphere();
            }
            rec.scattered = gal::ray(rec.p , direction);
            return true;
        }
        temp = (-b + sqrt(b*b - a*c)) / a;
        if (ray_t. contains(temp)) {
            rec.t = temp;
            rec.p = r.point_at_param(rec.t);
            rec.normal = (rec.p - center) / radius;
            rec.attenuation = albedo;
            gal::vec3 direction{};
            if (metal) {
                direction = reflect(r.direction(), rec.normal);
            } else {
                direction = rec.normal + gal::random_in_unit_sphere();
            }
            rec.scattered = gal::ray(rec.p , direction);
            return true;
        }
    }
    return false;
}

class hitable_list : public hitable {
    public:
    hitable_list() : list_size(0) {}
    hitable_list(std::vector<std::shared_ptr<const hitable>>&  objects, int n) : objects(objects), list_size(n) { }
    virtual bool hit(const gal::ray& r , interval ray_t, hit_record& rec) const;

    void add(const std::shared_ptr<hitable>& object) {
        list_size++;
        objects.push_back(object);
    }

    std::vector<std::shared_ptr<const hitable>> objects;
    int list_size;
};

bool hitable_list::hit(const gal::ray& r , const interval ray_t, hit_record& rec) const {
    hit_record temp_rec;
    bool hit_anything = false;
    float closest_so_far = ray_t.max_;
    for (int i = 0 ; i < list_size ; i++) {
        if (objects[i]->hit(r, interval(ray_t.min_, closest_so_far) , temp_rec)) {
            hit_anything = true;
            closest_so_far = temp_rec.t;
            rec = temp_rec;
        }
    }
    return hit_anything;
}






#endif //RAY_TRACYING_SPHERE_H