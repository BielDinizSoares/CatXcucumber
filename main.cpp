#include <GL/freeglut.h>
#include <GL/glu.h>
#include <iostream>
#include "ObjLoader.h"

ObjLoader obj1;
ObjLoader obj2;

float gatoX = -6.0f;
float gatoY = 0.0f;
float gatoZ = 0.0f;
float pepinoZ = 0.0f;

float anguloX = 0.0f;



void teclado(int key, int x, int y) {
    float step = 0.5f;

    switch (key) {
        case GLUT_KEY_UP:
            gatoY += step;
            break;
        case GLUT_KEY_DOWN:
            gatoY -= step;
            break;
        case GLUT_KEY_LEFT:
            gatoX -= step;
            break;
        case GLUT_KEY_RIGHT:
            gatoX += step;
            break;
    }

    glutPostRedisplay();

}



void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        gatoX, gatoY + 5.0f, gatoZ + 25.0f,
        gatoX, gatoY, gatoZ,
        0.0f, 1.0f, 0.0f
    );


    glPushMatrix();
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINES);
    for(float i = -50; i <= 50; i += 2) {
        glVertex3f(i, -1.0f, -50); glVertex3f(i, -1.0f, 50);
        glVertex3f(-50, -1.0f, i); glVertex3f(50, -1.0f, i);
    }
    glEnd();
    glPopMatrix();

    //Gato
    glPushMatrix();
    glTranslatef(gatoX, gatoY, gatoZ);
    glScalef(0.03f, 0.03f, 0.03f);
    obj1.draw();
    glPopMatrix();


    //pepino
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, pepinoZ);
    glScalef(30.0f, 30.0f, 30.0f);
    obj2.draw();
    glPopMatrix();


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

    if (!obj1.load("/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/cat.obj") || !obj2.load("/home/gabriel/CLionProjects/Trabalho-comp-grafica/assets/OBJS/Pickle.obj")) {
        std::cout << "Erro ao carregar Objs\n";
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gato e Pepino");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutSpecialFunc(teclado);

    glutMainLoop();
    return 0;
}
