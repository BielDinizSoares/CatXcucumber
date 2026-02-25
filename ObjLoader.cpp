#include "ObjLoader.h"
#include <fstream>
#include <iostream>

ObjLoader::ObjLoader() {}

bool ObjLoader::carregar(const char* caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        std::cout << "Erro ao ler o arquivo: " << caminho << std::endl;
        return false;
    }
    char lido;
    arquivo.get(lido);
    while (arquivo) {
        if (lido == 'v') {
            arquivo.get(lido);
            float aux;
            GLfloat aux1;
            std::vector<GLfloat> vauxf;
            if (lido == 'n') {
                for (int i = 0; i < 3; ++i) {
                    arquivo >> aux;
                    vauxf.push_back(aux);
                }
                normais.push_back(vauxf);
            } else if (lido == 't') {
                for (int i = 0; i < 2; ++i) {
                    arquivo >> aux;
                    vauxf.push_back(aux);
                }
                texturas.push_back(vauxf);
            } else if (lido == ' ') {
                for (int i = 0; i < 3; ++i) {
                    arquivo >> aux;
                    vauxf.push_back(aux);
                }
                vertices.push_back(vauxf);
            }
        } else if (lido == 'f') {
            std::vector<std::vector<GLint>> face;
            arquivo.get(lido);
            if (lido == ' ') {
                std::string t;
                std::getline(arquivo, t);
                bool barras = true;
                int found = t.find("//");
                if (found != std::string::npos) {
                    barras = false;
                    std::vector<GLint> vert_normal;
                    GLint valor_inteiro;
                    int valor = 0;
                    int numero = 10;
                    for (size_t i = 0; i < t.size(); ++i) {
                        char ch = t[i];
                        if (ch >= '0' && ch <= '9') {
                            valor = valor * numero + (ch - '0');
                            if (i == t.size() - 1) {
                                valor_inteiro = valor - 1;
                                vert_normal.push_back(valor_inteiro);
                                valor = 0;
                                face.push_back(vert_normal);
                                vert_normal.clear();
                            }
                        } else if (ch == '/') {
                            valor_inteiro = valor - 1;
                            vert_normal.push_back(valor_inteiro);
                            i++;
                            vert_normal.push_back(-1);
                            valor = 0;
                        } else {
                            valor_inteiro = valor - 1;
                            vert_normal.push_back(valor_inteiro);
                            valor = 0;
                            face.push_back(vert_normal);
                            vert_normal.clear();
                        }
                    }
                    faces.push_back(face);
                } else if ((found = t.find("/")) != std::string::npos) {
                    std::vector<GLint> vert_textura;
                    GLint valor_inteiro;
                    int valor = 0;
                    int numero = 10;
                    for (size_t i = 0; i < t.size(); ++i) {
                        char ch = t[i];
                        if (ch >= '0' && ch <= '9') {
                            valor = valor * numero + (ch - '0');
                            if (i == t.size() - 1) {
                                valor_inteiro = valor - 1;
                                vert_textura.push_back(valor_inteiro);
                                vert_textura.push_back(-1);
                                valor = 0;
                                face.push_back(vert_textura);
                                vert_textura.clear();
                            }
                        } else if (ch == '/') {
                            valor_inteiro = valor - 1;
                            vert_textura.push_back(valor_inteiro);
                            valor = 0;
                        } else {
                            valor_inteiro = valor - 1;
                            vert_textura.push_back(valor_inteiro);
                            vert_textura.push_back(-1);
                            valor = 0;
                            face.push_back(vert_textura);
                            vert_textura.clear();
                        }
                    }
                    faces.push_back(face);
                } else {
                    std::vector<GLint> vertice_resto;
                    GLint valor_inteiro;
                    int valor = 0;
                    int numero = 10;
                    for (size_t i = 0; i < t.size(); ++i) {
                        char ch = t[i];
                        if (ch >= '0' && ch <= '9') {
                            valor = valor * numero + (ch - '0');
                            if (i == t.size() - 1) {
                                valor_inteiro = valor - 1;
                                vertice_resto.push_back(valor_inteiro);
                                vertice_resto.push_back(-1);
                                vertice_resto.push_back(-1);
                                valor = 0;
                                face.push_back(vertice_resto);
                                vertice_resto.clear();
                            }
                        } else {
                            valor_inteiro = valor - 1;
                            vertice_resto.push_back(valor_inteiro);
                            vertice_resto.push_back(-1);
                            vertice_resto.push_back(-1);
                            valor = 0;
                            face.push_back(vertice_resto);
                            vertice_resto.clear();
                        }
                    }
                    faces.push_back(face);
                }
            }
        }
        arquivo.get(lido);
    }
    return true;
}