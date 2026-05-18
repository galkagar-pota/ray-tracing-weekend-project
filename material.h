//
// Created by Gal Kagarlitsky on 05/05/2026.
//

#ifndef RAY_TRACYING_MATERIAL_H
#define RAY_TRACYING_MATERIAL_H
#include "hitable.h"
#include "ray.h"
class material {
    public:
    virtual ~material() = default;

    virtual bool scatter(const gal::ray& r_in, const hit_record& hit_rec, gal::color& attenuation, gal::ray& scattered) const = 0;

};

class lambertian : public material {
    public:
        explicit lambertian(const gal::color& c) : albedo(c) {};
        bool scatter(const gal::ray& r_in, const hit_record& hit_rec, gal::color& attenuation, gal::ray& scattered) const override {
            auto scatter_direction = hit_rec.normal + gal::random_in_unit_sphere();
            if (near_zero(scatter_direction)) {
                scatter_direction = hit_rec.normal;
            }
            scattered = gal::ray(hit_rec.p, scatter_direction);
            attenuation = albedo;
            return true;
        }

    private:
        gal::color albedo;
};

class metal : public material {
    public:
    explicit metal (const gal::color& c, float f) : albedo(c) , fuzz(f < 1 ? f : 1) {};
    bool scatter(const gal::ray& r_in, const hit_record& hit_rec, gal::color& attenuation, gal::ray& scattered) const override {
        if (near_zero(r_in.direction())) {
            return false;
        }
        const auto reflected = gal::reflect(unit_vector(r_in.direction()) , hit_rec.normal);
        scattered = gal::ray(hit_rec.p, reflected + fuzz * gal::random_in_unit_sphere());
        attenuation = albedo;
        return (gal::dot(hit_rec.normal, scattered.direction()) > 0);
    }
private:
    gal::color albedo;
    float fuzz;
};

#endif //RAY_TRACYING_MATERIAL_H