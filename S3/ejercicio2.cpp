#include <GL/glut.h>
#include <cmath>

#define PI 3.14159265358979323846

void dibujarCirculo(float x, float y, float radio, float r, float g, float b, float anguloInicio, float anguloFin) {
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    for (float i = anguloInicio; i <= anguloFin; i += 0.01) {
        glVertex2f(x + radio * cos(i), y + radio * sin(i));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Usaremos un radio de 1.0 para que quepa fácilmente
    float R = 1.0f;

    // 1. Mitades grandes
    dibujarCirculo(0, 0, R, 0, 0, 0, -PI/2, PI/2);   // Negro derecha
    dibujarCirculo(0, 0, R, 1, 1, 1, PI/2, 3*PI/2); // Blanco izquierda

    // 2. Círculos medianos para la curva
    dibujarCirculo(0,  R/2, R/2, 0, 0, 0, 0, 2*PI); // Negro arriba
    dibujarCirculo(0, -R/2, R/2, 1, 1, 1, 0, 2*PI); // Blanco abajo

    // 3. Círculos pequeños (puntos)
    dibujarCirculo(0,  R/2, R/6, 1, 1, 1, 0, 2*PI); // Blanco arriba
    dibujarCirculo(0, -R/2, R/6, 0, 0, 0, 0, 2*PI); // Negro abajo

    // Borde negro exterior
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    for (float i = 0; i <= 2*PI; i += 0.01) glVertex2f(R * cos(i), R * sin(i));
    glEnd();

    glFlush();
}

void init() {
    glClearColor(0.5, 0.5, 0.5, 1.0); 
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-2.0, 2.0, -2.0, 2.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Yin Yang");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}