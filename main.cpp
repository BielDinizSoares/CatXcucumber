#include <GL/freeglut.h>
#include <GL/glu.h>
#include <iostream>
#include "ObjLoader.h"
#include "GameObject.h"
#include "vec3.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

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

// --- Variáveis da Câmera ---
bool cameraFixa = false;
vec3 cameraPos;
vec3 cameraPosFixa(0,80,0);
vec3 lookAtFixa(0,0,0);
float camDist = 20.0f;
float yaw = 90.0f;
float pitch = 20.0f;

// --- Variáveis do Mouse e Teclado ---
int lastMouseX = 400;
int lastMouseY = 300;
bool firstMouse = true;
bool teclas[256] = {false};
bool fullscreen = false;
int windowWidth = 800;
int windowHeight = 600;
int windowPosX = 100;
int windowPosY = 100;

void spawnPepino() {
    if (numPepinos >= MAX_PEPINOS) return;

    // Posição aleatória no chão (X e Z)
    float x = ((rand() % (int)AREA_SPAWN) - AREA_SPAWN / 2.0f);
    float z = ((rand() % (int)AREA_SPAWN) - AREA_SPAWN / 2.0f);

    GameObject* novoPepino = new GameObject(
        "/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/Pickle.obj",
        x, ALTURA_SPAWN, z, 20.0f
    );

    // Coloca o pepino na vertical (90 graus no eixo X)
    novoPepino->rotationX = 90.0f;

    pepinos[numPepinos] = novoPepino;
    numPepinos++;
}
void desenharChao() {
    glPushMatrix();
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINES);
    for(float i = -100; i <= 100; i += 5) {
        glVertex3f(i, 0, -100);
        glVertex3f(i, 0, 100);
        glVertex3f(-100, 0, i);
        glVertex3f(100, 0, i);
    }
    glEnd();
    glPopMatrix();
    glColor3f(1.0f, 1.0f, 1.0f); // Corrigido para três argumentos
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
            // Salva posição e tamanho da janela antes de ir para tela cheia
            windowPosX = glutGet(GLUT_WINDOW_X);
            windowPosY = glutGet(GLUT_WINDOW_Y);
            windowWidth = glutGet(GLUT_WINDOW_WIDTH);
            windowHeight = glutGet(GLUT_WINDOW_HEIGHT);

            glutFullScreen();
        } else {
            // Restaura janela normal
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
        // A/D apenas rotacionam, não existe movimento lateral
        if (teclas['a']) gato->rotation += velocidadeGiro;
        if (teclas['d']) gato->rotation -= velocidadeGiro;
        // Atualiza a posição oficial do gato
        gato->x = posGato.x;
        gato->z = posGato.z;
    } else {
        // 1. ONDE ESTAMOS E PARA ONDE A CÂMERA OLHA?
        vec3 forward = (posGato - cameraPos).normalize();
        forward.y = 0.0f; // Zera o Y para ele não voar
        forward = forward.normalize();

        // 2. QUAL É A "DIREITA" DA TELA?
        vec3 up(0.0f, 1.0f, 0.0f);
        vec3 right = forward.cross(up).normalize();

        // 3. SE APERTAR TECLA, ANDA E DEFINE PARA ONDE DEVE OLHAR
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

        // Atualiza a posição oficial do gato
        gato->x = posGato.x;
        gato->z = posGato.z;

        // 4. A MÁGICA DA ROTAÇÃO LENTA (Velocidade Constante)
        float diff = anguloAlvo - gato->rotation;

        // Garante que a matemática não faça o gato dar uma volta completa à toa
        while (diff < -180.0f) diff += 360.0f;
        while (diff > 180.0f) diff -= 360.0f;

        // Se o gato ainda não chegou no ângulo alvo, gira devagar
        if (abs(diff) > velocidadeGiro) {
            if (diff > 0) {
                gato->rotation += velocidadeGiro; // Vira aos poucos pra um lado
            } else {
                gato->rotation -= velocidadeGiro; // Vira aos poucos pro outro
            }
        } else {
            // Se a diferença for minúscula, crava no alvo pra ele não ficar tremendo
            gato->rotation = anguloAlvo;
        }
    }

    // SISTEMA DE PEPINOS
    // Spawnar novos pepinos
    tempoUltimoSpawn += 0.016f; // ~16ms por frame (60 FPS)
    if (tempoUltimoSpawn >= INTERVALO_SPAWN) {
        spawnPepino();
        tempoUltimoSpawn = 0.0f;
    }

    // Atualizar pepinos (gravidade) usando array
    for (int i = 0; i < numPepinos; i++) {
        pepinos[i]->y -= VELOCIDADE_QUEDA; // Cai no eixo Y

        // Remove pepino se atingir o chão
        if (pepinos[i]->y <= 0.0f) {
            delete pepinos[i];

            // Move o último pepino para esta posição
            pepinos[i] = pepinos[numPepinos - 1];
            numPepinos--;
            i--; // Verifica este índice novamente
        }
    }

    glutPostRedisplay();

    // 5. O LOOP DE 60 FPS
    // Pede pro OpenGL rodar essa função de novo daqui a 16 milissegundos
    glutTimerFunc(16, gameLoop, 0);
}

void setCamera() {
    if (cameraFixa) {
        // Vetor up para visão de cima deve ser (0,0,1)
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

    // Desenhar todos os pepinos usando array
    for (int i = 0; i < numPepinos; i++) {
        pepinos[i]->draw();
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
    gato = new GameObject("/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/cat.obj", 0.0f, 0.0f, 0.0f, 0.01f);
    // Ajuste aqui o valor para o gato nascer de frente visualmente:
    // Teste 0.0f, 90.0f, -90.0f, 180.0f até alinhar com o "frente" do modelo
    gato->rotation = 90.0f;
    srand(time(NULL));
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
        delete pepinos[i];
    }

    return 0;
}
