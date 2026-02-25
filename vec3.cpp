//
// Created by gabriel on 2/25/26.
//
#include "vec3.h"
#include <cmath>

vec3::vec3() : x(0), y(0), z(0) {}
vec3::vec3(float x, float y, float z) : x(x), y(y), z(z) {}

vec3 vec3::operator+(const vec3& other) const {
    return vec3(x + other.x, y + other.y, z + other.z);
}
vec3 vec3::operator-(const vec3& other) const {
    return vec3(x - other.x, y - other.y, z - other.z);
}
vec3 vec3::operator*(float scalar) const {
    return vec3(x * scalar, y * scalar, z * scalar);
}
vec3 vec3::normalize() const {
    float len = sqrt(x*x + y*y + z*z);
    if (len == 0) return vec3(0,0,0);
    return vec3(x/len, y/len, z/len);
}
vec3 vec3::cross(const vec3& other) const {
    return vec3(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
    );
}
