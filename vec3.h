//
// Created by gabriel on 2/25/26.
//

#ifndef TRABALHO_COMP_GRAFICA_VEC3_H
#define TRABALHO_COMP_GRAFICA_VEC3_H
#include <cmath>


struct vec3 {
    float x, y, z;

    vec3();
    vec3(float x, float y, float z);

    vec3 operator+(const vec3& other) const;
    vec3 operator-(const vec3& other) const;
    vec3 operator*(float scalar) const;
    vec3 normalize() const;
    vec3 cross(const vec3& other) const;
};


#endif //TRABALHO_COMP_GRAFICA_VEC3_H

