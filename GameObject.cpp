#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "GameObject.h"
#include <GL/gl.h>
#include <GL/glu.h>
#include <iostream>

GameObject::GameObject(const std::string& path, float x_inicial, float y_inicial, float z_inicial, float s, const std::string& texturePath) {
    objPath = path;
    textureID = 0;
    this->texturePath = texturePath;
    if (!obj.carregar(path.c_str())) {
        std::cout << "Erro! " << path << std::endl;
    }
    x = x_inicial;
    y = y_inicial;
    z = z_inicial;
    escala = s;
    rotation = 0.0f;
    rotationX = 0.0f;
    if (!texturePath.empty()) {
        loadTexture();
    }
}

void GameObject::loadTexture() {
    if (texturePath.empty()) return;
    int width, height, channels;
    unsigned char* data = stbi_load(texturePath.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "Erro ao carregar textura: " << texturePath << std::endl;
        return;
    }
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);
}

void GameObject::draw() {
    if (textureID) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textureID);
    }
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotation + 180.0f, 0, 1, 0);
    glRotatef(rotationX, 1, 0, 0);
    glScalef(escala, escala, escala);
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
    if (textureID) {
        glDisable(GL_TEXTURE_2D);
    }
}

void GameObject::mover(float step) {
    float rad = (rotation) * (3.14159f / 180.0f);
    x += step * sin(rad);
    z += step * cos(rad);
}
