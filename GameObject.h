//
// Created by gabriel on 2/14/26.
//

#ifndef TRABALHO_COMP_GRAFICA_GAMEOBJECT_H
#define TRABALHO_COMP_GRAFICA_GAMEOBJECT_H
#include "ObjLoader.h"
#include "cmath"
#include <GL/gl.h>
#include <string>

class GameObject {
public:
    ObjLoader obj;
    float x, y, z;
    float escala;
    float rotation;
    float rotationX;
    GLuint textureID;
    std::string objPath;
    std::string texturePath;

    GameObject(const std::string& objPath, float x_inicial, float y_inicial, float z_inicial, float s, const std::string& texturePath = "");
    void draw();
    void loadTexture();
    void mover(float step);
};


#endif //TRABALHO_COMP_GRAFICA_GAMEOBJECT_H