#include <iostream>

#include "hitable.h"
#include "vec3.h"
#include "ray.h"
#include "sphere.h"

using namespace gal;

float hit_sphere(const vec3& center, float radius, const ray& r) {
    float a = dot(r.direction(), r.direction());
    float b = 2.0f * dot(r.origin() - center, r.direction());
    float c = dot(r.origin() - center , r.origin() - center) - radius * radius;
    float discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return -1.0f;
    }
    else {
        return (-b - sqrt(discriminant)) / (2.0f * a);
    }
}

vec3 random_in_unit_sphere() {
    vec3 p;
    do {
        p = 2.0*vec3(drand48(), drand48(), drand48()) - vec3(1, 1, 1);
    } while (p.squared_length() >= 1.0f);
    return p;
}

vec3 color(const ray& r, hitable* world) {
    hit_record rec;
    if (world->hit(r, 0.001f, INFINITY, rec)) {
        vec3 target = rec.p + rec.normal + random_in_unit_sphere();
        return 0.5f * color( ray(rec.p , target - rec.p), world);
    }
    else {
        vec3 unit_direction = unit_vector(r.direction());
        float t = 0.5f * (unit_direction.y() + 1.0);
        return (1.0f-t)*vec3(1.0,1.0,1.0) + t *vec3(0.5, 0.7, 1.0);
    }
}


int main() {
    int nx = 200;
    int ny = 100;
    int ns = 100;
    std::cout << "P3\n" << nx << " " << ny << "\n255\n";
    hitable *list[2];
    list[0] = new sphere(vec3(0,0,-1.0) , 0.5f);
    list[1] = new sphere(vec3(0,-100.5,-1.0), 100.0);
    hitable* world = new hitable_list(list, 2);
    camera cam;
    for (int j = ny - 1; j >= 0; j--) {
        for (int i = 0; i< nx ; i++) {
            vec3 col(0,0,0);
            for (int s = 0 ; s < ns; s++) {
                float u = float(i + drand48())/float(nx);
                float v = float(j + drand48())/float(ny);
                ray r = cam.get_ray(u, v);
                vec3 p = r.point_at_param(2.0);
                col += color(r, world);
            }
            col /= float(ns);
            col = vec3(sqrt(col[0]), sqrt(col[1]), sqrt(col[2]));
            int ir = int(255.99 * col[0]);
            int ig = int(255.99 * col[1]);
            int ib = int(255.99 * col[2]);
            std::cout << ir << " " << ig << " " << ib << "\n";
        }
    }
    return 0;
}