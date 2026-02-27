#include <GL/freeglut.h>
#include <GL/glu.h>
#include <iostream>
#include "ObjLoader.h"
#include "GameObject.h"
#include "vec3.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "stb_image.h"

// Funções auxiliares para graus/radianos
inline float toRadians(float deg) { return deg * (3.14159265f / 180.0f); }
inline float toDegrees(float rad) { return rad * (180.0f / 3.14159265f); }

GameObject* gato = nullptr;

// Sistema de pepinos (array simples)
const int MAX_PEPINOS = 100;
GameObject* pepinos[MAX_PEPINOS];
int numPepinos = 0;
float tempoUltimoSpawn = 0.0f;
const float INTERVALO_SPAWN = 0.01f;
const float VELOCIDADE_QUEDA = 0.5f;
const float ALTURA_SPAWN = 30.0f;
const float AREA_SPAWN = 200.0f;

float anguloAlvo = 90.0f;

//Câmera
bool cameraFixa = false;
vec3 cameraPos;
vec3 cameraPosFixa(0,99,0);
vec3 lookAtFixa(0,0,0);
float camDist = 20.0f;
float yaw = 90.0f;
float pitch = 20.0f;

//Mouse e Teclado
int lastMouseX = 400;
int lastMouseY = 300;
bool firstMouse = true;
bool teclas[256] = {false};
bool fullscreen = false;
int windowWidth = 800;
int windowHeight = 600;
int windowPosX = 100;
int windowPosY = 100;

GLuint pepinoTex = 0;

void spawnPepino() {
    if (numPepinos >= MAX_PEPINOS) return;

    // Posição aleatória no chão (X e Z)
    float x = ((rand() % (int)AREA_SPAWN) - AREA_SPAWN / 2.0f);
    float z = ((rand() % (int)AREA_SPAWN) - AREA_SPAWN / 2.0f);

    GameObject* novoPepino = new GameObject(
        "/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/Pickle.obj",
        x, ALTURA_SPAWN, z, 30.0f
    );

    // Coloca o pepino na vertical
    novoPepino->rotationX = 90.0f;
    novoPepino->textureID = pepinoTex; // Compartilha a textura

    pepinos[numPepinos] = novoPepino;
    numPepinos++;
}
// Desenhar chão com textura
void desenharChao() {
    static GLuint chaoTex = 0;
    if (chaoTex == 0) {
        int w, h, c;
        unsigned char* data = stbi_load("/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/texture/grama.jpg", &w, &h, &c, 0);
        glGenTextures(1, &chaoTex);
        glBindTexture(GL_TEXTURE_2D, chaoTex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        GLenum format = (c == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, chaoTex);
    glPushMatrix();
    glBegin(GL_QUADS);
    float size = 100.0f;
    glTexCoord2f(0,0); glVertex3f(-size, 0, -size);
    glTexCoord2f(1,0); glVertex3f(size, 0, -size);
    glTexCoord2f(1,1); glVertex3f(size, 0, size);
    glTexCoord2f(0,1); glVertex3f(-size, 0, size);
    glEnd();
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void mouseMotion(int x, int y) {
    if (firstMouse) {
        lastMouseX = x;
        lastMouseY = y;
        firstMouse = false;
    }

    float xoffset = lastMouseX - x;
    float yoffset = lastMouseY - y;
    lastMouseX = x;
    lastMouseY = y;

    // Sensibilidade do mouse mantida baixa
    float sensitivity = 0.1f;
    yaw += xoffset * sensitivity;
    pitch += yoffset * sensitivity;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < 5.0f) pitch = 5.0f;

    glutPostRedisplay();
}

void tecladoApertado(unsigned char key, int x, int y) {
    if(key < 256) teclas[key] = true;

    if (key == 27) { // 27 = ESC
        delete gato;
        for (int i = 0; i < numPepinos; i++) {
            delete pepinos[i];
        }
        exit(0);
    }

    //alternar tela cheia
    if (key == 'f' || key == 'F') {
        fullscreen = !fullscreen;

        if (fullscreen) {

            windowPosX = glutGet(GLUT_WINDOW_X);
            windowPosY = glutGet(GLUT_WINDOW_Y);
            windowWidth = glutGet(GLUT_WINDOW_WIDTH);
            windowHeight = glutGet(GLUT_WINDOW_HEIGHT);

            glutFullScreen();
        } else {

            glutReshapeWindow(windowWidth, windowHeight);
            glutPositionWindow(windowPosX, windowPosY);
        }
    }

    //alternar câmera
    if (key == 'c') {
        cameraFixa = !cameraFixa;
        glutPostRedisplay();
    }
}

void tecladoSolto(unsigned char key, int x, int y) {
    if(key < 256) teclas[key] = false;
}

void gameLoop(int value) {
    float step = 0.15f;
    float velocidadeGiro = 2.0f;
    float compensacaoModelo = 90.0f;

    vec3 posGato(gato->x, gato->y, gato->z);

    if (cameraFixa) {
        float radRot = toRadians(gato->rotation);

        vec3 frente(-cos(radRot), 0.0f, sin(radRot));
        if (teclas['w']) posGato = posGato + (frente * step);
        if (teclas['s']) posGato = posGato - (frente * step);

        if (teclas['a']) gato->rotation += velocidadeGiro;
        if (teclas['d']) gato->rotation -= velocidadeGiro;

        gato->x = posGato.x;
        gato->z = posGato.z;
    } else {
        vec3 forward = (posGato - cameraPos).normalize();
        forward.y = 0.0f;
        forward = forward.normalize();

        vec3 up(0.0f, 1.0f, 0.0f);
        vec3 right = forward.cross(up).normalize();


        if (teclas['w']) {
            posGato = posGato + (forward * step);
            anguloAlvo = toDegrees(atan2(forward.x, forward.z)) + compensacaoModelo;
        }
        if (teclas['s']) {
            posGato = posGato - (forward * step);
            anguloAlvo = toDegrees(atan2(-forward.x, -forward.z)) + compensacaoModelo;
        }
        if (teclas['a']) {
            posGato = posGato - (right * step);
            anguloAlvo = toDegrees(atan2(-right.x, -right.z)) + compensacaoModelo;
        }
        if (teclas['d']) {
            posGato = posGato + (right * step);
            anguloAlvo = toDegrees(atan2(right.x, right.z)) + compensacaoModelo;
        }


        gato->x = posGato.x;
        gato->z = posGato.z;


        float diff = anguloAlvo - gato->rotation;


        while (diff < -180.0f) diff += 360.0f;
        while (diff > 180.0f) diff -= 360.0f;

        if (abs(diff) > velocidadeGiro) {
            if (diff > 0) {
                gato->rotation += velocidadeGiro;
            } else {
                gato->rotation -= velocidadeGiro;
            }
        } else {

            gato->rotation = anguloAlvo;
        }
    }

    tempoUltimoSpawn += 0.016f;
    if (tempoUltimoSpawn >= INTERVALO_SPAWN) {
        spawnPepino();
        tempoUltimoSpawn = 0.0f;
    }

    for (int i = 0; i < numPepinos; i++) {
        if (!pepinos[i]) continue;
        pepinos[i]->y -= VELOCIDADE_QUEDA; // Cai no eixo Y

        // Remove pepino
        if (pepinos[i]->y <= 0.0f) {
            delete pepinos[i];
            if (i != numPepinos - 1) {
                pepinos[i] = pepinos[numPepinos - 1];
                pepinos[numPepinos - 1] = nullptr;
            } else {
                pepinos[i] = nullptr;
            }
            numPepinos--;
            i--;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, gameLoop, 0);
}

void setCamera() {
    if (cameraFixa) {
        gluLookAt(cameraPosFixa.x, cameraPosFixa.y, cameraPosFixa.z,
                  lookAtFixa.x, lookAtFixa.y, lookAtFixa.z,
                  0, 0, 1);
    } else {
        float radYaw = toRadians(yaw);
        float radPitch = toRadians(pitch);
        cameraPos.x = gato->x + camDist * cos(radPitch) * sin(radYaw);
        cameraPos.y = gato->y + camDist * sin(radPitch);
        cameraPos.z = gato->z + camDist * cos(radPitch) * cos(radYaw);
        gluLookAt(
            cameraPos.x, cameraPos.y, cameraPos.z,
            gato->x, gato->y + 3.0f, gato->z,
            0.0f, 1.0f, 0.0f
        );
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    setCamera();
    desenharChao();
    gato->draw();

    // Desenhar todos os pepinos
    for (int i = 0; i < numPepinos; i++) {
        if (pepinos[i]) pepinos[i]->draw();
    }

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / (float)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    // global
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat light_pos[] = {0.0f, 200.0f, 0.0f, 1.0f};
    GLfloat light_ambient[] = {0.3f, 0.3f, 0.3f, 1.0f};
    GLfloat light_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat light_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);

    // Luz direcional extra para garantir iluminação uniforme
    glEnable(GL_LIGHT1);
    GLfloat dir_light_dir[] = {0.0f, -1.0f, 0.0f, 0.0f};
    GLfloat dir_light_diffuse[] = {0.6f, 0.6f, 0.6f, 1.0f};
    GLfloat dir_light_specular[] = {0.5f, 0.5f, 0.5f, 1.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, dir_light_dir);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, dir_light_diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, dir_light_specular);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, light_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 32.0f);


    gato = new GameObject(
        "/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/cat.obj",
        0.0f, 0.0f, 0.0f, 0.01f,
        "/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/texture/gato.jpeg"
    );
    gato->rotation = 90.0f;
    srand(time(NULL));

    // Carrega textura dos pepinos UMA VEZ
    int w, h, c;
    unsigned char* data = stbi_load("/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/texture/pepino.jpg", &w, &h, &c, 0);
    glGenTextures(1, &pepinoTex);
    glBindTexture(GL_TEXTURE_2D, pepinoTex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    GLenum format = (c == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gato e Pepino");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutKeyboardFunc(tecladoApertado);
    glutKeyboardUpFunc(tecladoSolto);
    glutPassiveMotionFunc(mouseMotion);

    glutTimerFunc(0, gameLoop, 0);

    glutMainLoop();

    // Limpeza de memória
    delete gato;
    for (int i = 0; i < numPepinos; i++) {
        if (pepinos[i]) {
            delete pepinos[i];
            pepinos[i] = nullptr;
        }
    }

    return 0;
}
