//
// Created by Gal Kagarlitsky on 11/05/2026.
//

#ifndef RAY_TRACYING_CAMERA_H
#define RAY_TRACYING_CAMERA_H
#include <thread>

#include "color.h"
#include "framebuffer.h"
#include "ray.h"
#include "hitable.h"
#include "sphere.h"
#include "utility.h"
#include "framebuffer.h"

class camera {
public:
    double aspect_ratio = 1.0;
    double image_width = 100;
    int max_depth = 50;
    float vfov = 90.0f;
    gal::point3 lookfrom;
    gal::point3 lookat;
    gal::point3 vup;
    float defocus_angle;
    float focus_dist = 10.0f;
    int samples_per_pixel = 10;

    void render_rows(int j_start, int j_end, const hitable_list& world, framebuffer& fb) {
        for (int j = j_start ; j < j_end ; j++) {
            std::clog << "Scan lines remaining: " << (image_height - j) << std::endl;
            for (int i = 0 ; i<image_width ; i++) {
                gal::color pixel_color(0.0f, 0.0f, 0.0f);
                for (int k = 0 ; k < samples_per_pixel ; k++) {
                    gal::vec3 offset = sample_square();

                    auto pixel_center = pixel00_loc + ((i + offset.x())* pixel_delta_u) + ((j + offset.y()) * pixel_delta_v);
                    auto ray_origin = defocus_angle <= 0.0f? center : defocus_disk_sample();
                    auto ray_direction = pixel_center - ray_origin;
                    gal::ray r(ray_origin, ray_direction);

                    pixel_color += ray_color(r, world , max_depth);
                }
                fb.set(i, j, pixel_color / samples_per_pixel);
            }
        }
    }

    void render(const hitable_list& world) {
        initialize();

        int num_threads = static_cast<int>(std::thread::hardware_concurrency());
        const int cols_per_thread = image_height / num_threads;

        std::vector<std::thread> threads;
        framebuffer fb(image_width, image_height);

        for (int t = 0; t < num_threads; t++) {
            int j_start = t * cols_per_thread;
            int j_end = (t == (num_threads - 1)) ? image_height - 1 : j_start + cols_per_thread;
            threads.emplace_back(&camera::render_rows, this ,j_start, j_end, std::ref(world), std::ref(fb));
        }

        for (auto& t : threads) {
            t.join();
        }
        std::clog << "Done\n";
        fb.write_to(std::cout);
    }

private:
    int image_height;
    gal::point3 center;
    gal::point3 pixel00_loc;
    gal::vec3 pixel_delta_u;
    gal::vec3 pixel_delta_v;
    gal::vec3 w, v, u;
    gal::vec3 defocus_disk_u;
    gal::vec3 defocus_disk_v;

    void initialize() {
        // Calculate the image height, and ensure that it's at least 1.
        image_height = static_cast<int>(image_width / aspect_ratio);
        image_height = (image_height < 1) ? 1 : image_height;

        center = lookfrom; // Camera center

        // Determine viewport dimensions.
        // float focal_length = (lookfrom - lookat).length();
        float theta = vfov * M_PI / 180;
        float h = tan(theta/2);
        float viewport_height =h * 2.0f * focus_dist;

        w= unit_vector(lookfrom - lookat);
        u= unit_vector(cross(vup, w));
        v= cross(w,u);

        auto viewport_width = viewport_height * (static_cast<double>(image_width)/image_height);
        // Calculate the vectors across the horizontal and down the vertical viewport edges.
        auto viewport_u = viewport_width * u;
        auto viewport_v = viewport_height * -v;

        // Calculate the horizontal and vertical delta vectors from pixel to pixel.
        pixel_delta_u = viewport_u / image_width;
        pixel_delta_v = viewport_v / image_height;

        // Calculate the location of the upper left pixel.
        auto viewport_upper_left = center
                                 - (focus_dist * w)
                                 - viewport_u/2 - viewport_v/2;
        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        float defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
        defocus_disk_u = u * defocus_radius;
        defocus_disk_v = v * defocus_radius;
    }

    gal::color ray_color(const gal::ray& r, const hitable_list& world, int depth) {
        hit_record rec{};
        if (depth == 0) {
            return gal::color(0, 0, 0 );
        }
        if (world.hit(r, interval(0.001f, INFINITY), rec)) { // 0.001 for shadow acne problem
            gal::ray ray_scattered;
            gal::color attenuation;
            if (rec.mat_ptr->scatter(r , rec, attenuation, ray_scattered)) {
                return attenuation * ray_color(ray_scattered , world, depth - 1);
            } else {
                return {0, 0, 0};
            }
        }
        gal::vec3 unit_dir = unit_vector(r.direction());
        float t = 0.5f * (unit_dir.y() + 1);
        return (1.0f-t)* gal::color(1.0,1.0,1.0) + t * gal::color(0.5, 0.7, 1.0);
    }

    gal::point3 defocus_disk_sample() const {
        gal::point3 p = gal::random_unit_disc();
        return center + defocus_disk_u * p[0] + defocus_disk_v * p[1];
    }

    gal::vec3 sample_square() const {
        const gal::vec3 s(random_float(-0.5,0.5), random_float(-0.5,0.5) ,0);
        return s;
    }
};

#endif //RAY_TRACYING_CAMERA_H