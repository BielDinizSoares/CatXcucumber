#include <GL/freeglut.h>
#include <GL/glu.h>
#include <iostream>
#include "ObjLoader.h"
#include "GameObject.h"
#include <cmath>

GameObject* gato = nullptr;
GameObject* pepino = nullptr;

float cameraX = 30.0f;
float cameraY = 20.0f;
float cameraZ = 30.0f;
float lookAtX = 0.0f;
float lookAtY = 5.0f;
float lookAtZ = 0.0f;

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
    glColor3f(1.0f, 1.0f, 1.0f);
}

void teclado(int key, int x, int y) {
    float step = 2.0f;
    float giro = 5.0f;

    switch (key) {
        case GLUT_KEY_LEFT:
            gato->rotation += giro;
            break;
        case GLUT_KEY_RIGHT:
            gato->rotation -= giro;
            break;
        case GLUT_KEY_UP:
            gato->mover(step);
            break;
        case GLUT_KEY_DOWN:
            gato->mover(-step);
            break;
    }


    lookAtX = gato->x;
    lookAtY = gato->y + 5.0f;
    lookAtZ = gato->z;

    glutPostRedisplay();
}

void mouse(int key, int x, int y) {

}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();


    gluLookAt(
        cameraX, cameraY, cameraZ,
        lookAtX, lookAtY, lookAtZ,
        0.0f, 1.0f, 0.0f
    );

    desenharChao();

    glPushMatrix();
    glTranslatef(gato->x, 1.0f, gato->z);
    float rad = gato->rotation * (3.14159f / 180.0f);
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex3f(0, 0, 0);
    glVertex3f(5.0f * cos(rad), 0, 5.0f * sin(rad));
    glEnd();
    glPopMatrix();

    gato->draw();
    pepino->draw();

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
    gato = new GameObject("/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/cat.obj", 0.0f, 0.0f, 0.0f, 0.03f);
    pepino = new GameObject("/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/Pickle.obj", 10.0f, 0.0f, 10.0f, 20.0f);

    // Inicializa o ponto para onde a câmera olha
    lookAtX = gato->x;
    lookAtY = gato->y + 5.0f;
    lookAtZ = gato->z;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gato e Pepino - Câmera Fixa");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(teclado);

    glutMainLoop();
    return 0;
}