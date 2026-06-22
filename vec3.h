//
// Created by Gal Kagarlitsky on 23/03/2026.
//

#ifndef RAY_TRACYING_VEC_H
#define RAY_TRACYING_VEC_H

#include <iostream>
#include <math.h>
#include <stdlib.h>
#include <random>
namespace gal {
    class vec3 {
    public:
        vec3() = default;
        vec3(float x, float y, float z) {
            e[0]=x , e[1]=y , e[2]=z;
        }
        inline float x() const { return e[0]; }
        inline float y() const { return e[1]; }
        inline float z() const { return e[2]; }
        inline float r() const { return e[0]; }
        inline float g() const { return e[1]; }
        inline float b() const { return e[2]; }

        inline const vec3& operator+() const { return *this; }
        inline vec3 operator-() const { return vec3(-e[0], -e[1], -e[2]); }
        inline float operator[](int i) const { return e[i]; }
        inline float& operator[](int i) { return e[i]; }

        inline vec3& operator+=(const vec3& other);
        inline vec3& operator-=(const vec3& other);
        inline vec3& operator*=(const vec3& other);
        inline vec3& operator/=(const vec3& other);
        inline vec3& operator*=(const float t);
        inline vec3& operator/=(const float t);

        inline vec3 operator*(const float t) const;
        inline vec3 operator/(const float t) const;

        inline float length() const {
            return sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]);
        };
        inline float squared_length() const {
            return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];  }
        inline void make_unit();
        inline vec3 refelct(const vec3& v, const vec3& n) const;

    private:
        float e[3];
    };


    inline std::ostream& operator<<(std::ostream& os, const vec3& v) {
        os << v.x() << " " << v.y() << " " << v.z();
        return os;
    }

    inline std::istream& operator>>(std::istream& is, vec3& v) {
        is >> v[0] >> v[1] >> v[2];
        return is;
    }

    inline void vec3::make_unit() {
        const float len = this->length();
        if (len == 0.0f) {
            return;
        }
        float k = 1.0f / len;
        e[0]*=k, e[1]*=k, e[2]*=k;
    }

    inline vec3& vec3::operator+=(const vec3& other) {
        e[0]+=other.e[0], e[1]+=other.e[1], e[2]+=other.e[2];
        return *this;
    };

    inline vec3& vec3::operator-=(const vec3& other) {
        *this += -other;
        return *this;
    }

    inline vec3& vec3::operator*=(const vec3& other) {
        e[0] *= other.e[0], e[1] *= other.e[1], e[2] *= other.e[2];
        return *this;
    }

    inline vec3& vec3::operator/=(const vec3& other) {
        e[0] /= other.e[0], e[1] /= other.e[1], e[2] /= other.e[2];
        return *this;
    }

    inline vec3& vec3::operator/=(float c) {
        e[0] /= c, e[1] /= c, e[2] /= c;
        return *this;
    }

    inline vec3& vec3::operator*=(const float t) {
        e[0] *= t, e[1] *= t, e[2] *= t;
        return *this;
    }

    inline vec3 operator+(const vec3& u, const vec3& v) {
        return vec3(u[0]+v[0], u[1]+v[1], u[2]+v[2]);
    }

    inline vec3 operator-(const vec3& u, const vec3& v) {
        return vec3(u[0]-v[0], u[1]-v[1], u[2]-v[2]);
    }

    inline vec3 operator*(const vec3& u, const vec3& v) {
        return vec3(u[0]*v[0], u[1]*v[1], u[2]*v[2]);
    }

    inline vec3 operator/(const vec3& u, const vec3& v) {
        return vec3(u[0]/v[0], u[1]/v[1], u[2]/v[2]);
    }

    inline vec3 operator*(float t, const vec3& v) {
        const vec3 u = v * t;
        return u;
    }

    inline vec3 vec3::operator*(const float t) const{
        return vec3(t*e[0], t*e[1], t*e[2]);
    }


    inline vec3 vec3::operator/(const float t) const {
        if (t == 0.0f) {
            fprintf(stderr, "Division by zero\n");
        }
        const float k = 1.0f / t;
        return vec3(k*e[0], k*e[1], k*e[2]);
    }

    inline vec3 unit_vector(const vec3 v) {
        return v / v.length();
    }

    inline float dot(const vec3& u, const vec3& v) {
        return u[0]*v[0] + u[1]*v[1] + u[2]*v[2];
    }

    inline vec3 cross(const vec3& u, const vec3& v) {
        return vec3(u[1]*v[2] - u[2]*v[1], u[2]*v[0] - u[0]*v[2], u[0]*v[1] - u[1]*v[0]);
    }

    inline bool near_zero(const vec3& v) {
        auto s = 1e-8;
        return (abs(v[0]) < s && abs(v[1]) < s && abs(v[2]) < s );
    }

    inline vec3 random_in_unit_sphere() {
        vec3 p;
        do {
            p = 2.0*gal::vec3(drand48(), drand48(), drand48()) - gal::vec3(1, 1, 1);
        } while (p.squared_length() >= 1.0f);
        return p;
    }

    inline vec3 random_unit_vector() {
        return unit_vector(random_in_unit_sphere());
    }

    inline vec3 random_unit_disc() {
        vec3 p;
        do {
            p = 2.0f*vec3(drand48(), drand48(), 0) - vec3(1.0f, 1.0f, 0.0f);
        } while (p.squared_length() >= 1.0f);
        return p;
    }

    inline vec3 random_in_hemisphere(const vec3& normal) {
        vec3 on_unit_sphere = random_unit_vector();
        if (dot(on_unit_sphere, normal) > 0.0f) {
            return on_unit_sphere;
        }
        else {
            return -on_unit_sphere;
        }
    }

    inline vec3 reflect(const vec3& v, const vec3& n) {
        return v - 2.0f * dot (v, n) * n;
    }

    inline vec3 refract(const vec3& uv, const vec3& n, float etai_over_etat) {
        auto cos_theta = fmin(dot(-uv, n), 1.0f);
        vec3 r_out_prep = etai_over_etat * (uv + cos_theta * n);
        vec3 r_out_parallel = -sqrt(fabs(1.0f - r_out_prep.squared_length()))*n;
        return r_out_prep + r_out_parallel;
    }

    using color = vec3;
    using point3 = vec3;
}
#endif //RAY_TRACYING_VEC_H