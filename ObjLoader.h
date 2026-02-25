#ifndef OBJLOADER_H
#define OBJLOADER_H

#include <vector>
#include <string>
#include <GL/gl.h>

class ObjLoader {
public:
    std::vector<std::vector<GLfloat>> vertices; // guarda os vertices
    std::vector<std::vector<GLfloat>> normais;  // guarda as normais
    std::vector<std::vector<GLfloat>> texturas; // guarda as texturas
    std::vector<std::vector<std::vector<GLint>>> faces; // guarda as faces

    ObjLoader();
    bool carregar(const char* caminho);
};

#endif // OBJLOADER_H

