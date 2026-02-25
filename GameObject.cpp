#include "GameObject.h"
#include <GL/gl.h>
#include <iostream>

GameObject::GameObject(const char* path, float x_inicial, float y_inicial, float z_inicial, float s ) {
    if (!obj.carregar(path)) {
        std::cout << "Erro! " << path << std::endl;
    }
    x = x_inicial;
    y = y_inicial;
    z = z_inicial;
    escala = s;
    rotation = 0.0f;
    rotationX = 0.0f;
}

void GameObject::draw() {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotation + 180.0f, 0, 1, 0);
    glRotatef(rotationX, 1, 0, 0);
    glScalef(escala, escala, escala);
    // Desenha o modelo carregado manualmente
    for (const auto& face : obj.faces) {
        glBegin(GL_POLYGON);
        for (const auto& vert : face) {
            if (vert.size() > 2 && vert[2] >= 0 && vert[2] < obj.normais.size()) {
                glNormal3fv(&obj.normais[vert[2]][0]);
            }
            if (vert.size() > 1 && vert[1] >= 0 && vert[1] < obj.texturas.size()) {
                glTexCoord2fv(&obj.texturas[vert[1]][0]);
            }
            if (vert[0] >= 0 && vert[0] < obj.vertices.size()) {
                glVertex3fv(&obj.vertices[vert[0]][0]);
            }
        }
        glEnd();
    }
    glPopMatrix();
}

void GameObject::mover(float step) {
    float rad = (rotation) * (3.14159f / 180.0f);
    x += step * sin(rad);
    z += step * cos(rad);
}
