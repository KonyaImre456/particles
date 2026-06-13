#pragma once
#include <iostream>
#include <cmath>

struct Vec3 {

    double x, y, z;

    Vec3(double x = 0.0, double y = 0.0, double z = 0.0)
     : x(x), y(y), z(z) {}

};

inline Vec3 operator+(const Vec3& a, const Vec3& b) {

    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);

}

inline Vec3 operator-(const Vec3& a, const Vec3& b) {

    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);

}

inline Vec3 operator*(const Vec3& a, double s) {

    return Vec3(a.x *s, a.y * s , a.z * s);

}

inline Vec3 operator*(double s, const Vec3& a) {

    return a*s;

}

inline double dot(const Vec3& a, const Vec3& b){

    return a.x * b.x + a.y * b.y + a.z * b.z;
    
}

inline Vec3 cross(const Vec3& a, const Vec3& b){

    return Vec3(

        a.y*b.z -a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x

    );

}

inline double length(const Vec3& a){

    return std::sqrt(dot(a, a));

}

inline Vec3 normalize(const Vec3& a){

    double len = length(a);
    if (len < 1e-12)
        return Vec3(0, 0, 0);
    
    return (1.0 / len) * a;

}

inline std::ostream& operator<<(std::ostream& os, const Vec3& v) {
    os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
    return os;
}

struct Segment {

    Vec3 start, end;

    Segment(const Vec3& start = Vec3(), const Vec3& end = Vec3())
        : start(start), end(end) {}

};

inline double length(const Segment& s) {

    return length(s.end - s.start);

}

inline Vec3 midpoint(const Segment& s) {

    return 0.5 * (s.end + s.start);

}

struct AABB{

    Vec3 min, max;

    AABB(const Vec3& min = Vec3(), const Vec3& max = Vec3())
        : min(min), max(max) {}

};

inline bool contains(const AABB& box, const Vec3& p){

    return p.x >= box.min.x && p.x <= box.max.x &&
           p.y >= box.min.y && p.y <= box.max.y &&
           p.z >= box.min.z && p.z <= box.max.z;

}
