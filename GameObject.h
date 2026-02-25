//
// Created by gabriel on 2/14/26.
//

#ifndef TRABALHO_COMP_GRAFICA_GAMEOBJECT_H
#define TRABALHO_COMP_GRAFICA_GAMEOBJECT_H
#include "ObjLoader.h"
#include "cmath"

class GameObject {
public:
    ObjLoader obj;
    float x, y, z;
    float escala;
    float rotation;
    float rotationX;

    GameObject(const char* path, float x_inicial, float y_inicial, float z_inicial, float s );

    void draw();

    void mover(float step);
};


#endif //TRABALHO_COMP_GRAFICA_GAMEOBJECT_H