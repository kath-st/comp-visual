#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Prototipos de funciones
void caracol();
void rosal();
void cardioide();
void espiralFermat(double a, double f);
void circunferencia(double radio);
void linea(double anguloGrados, double largo);

// Variable para controlar qué figura se muestra en pantalla
int figuraActual = 1; 

static void resize(int width, int height) {
    const float ar = (float) width / (float) height;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-ar, ar, -1.0, 1.0, 2.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslated(0.0, 0.0, -18.0);

    // 1. Dibujar la cuadrícula polar (Fondo)
    // Círculos concéntricos
    for (double i = 1; i <= 8; i++) {
        circunferencia(i);
    }
    // Líneas radiales cada 15 grados
    for (double i = 0; i < 360.0; i += 15.0) {
        linea(i, 8.0);
    }

    // 2. Dibujar la curva seleccionada según la variable figuraActual
    switch (figuraActual) {
        case 1:
            caracol();
            break;
        case 2:
            rosal();
            break;
        case 3:
            cardioide();
            break;
        case 4:
            espiralFermat(0.6, 4.0);
            break;
    }

    glutSwapBuffers();
}

void caracol() {
    glLineWidth(2.0);
    glColor3d(0.0, 0.0, 1.0);
    glBegin(GL_LINE_STRIP);
    for (double i = 0; i <= 2 * M_PI; i += 0.01) {
        double r = 2.0 + 4.0 * sin(i);  // FUNCION CARACOL
        double x = r * cos(i);
        double y = r * sin(i);
        glVertex2d(x, y);
    }
    glEnd();
}

void rosal() {
    glLineWidth(2.0);
    glColor3d(0.0, 0.0, 1.0); 
    glBegin(GL_LINE_STRIP);
    for (double i = 0; i <= 2 * M_PI; i += 0.01) {
        double r = 3.0 * cos(2*i);  // FUNCION ROSAL
        double x = r * cos(i);
        double y = r * sin(i);
        glVertex2d(x, y);
    }
    glEnd();
}

void cardioide() {
    glLineWidth(2.0);
    glColor3d(0.0, 0.0, 1.0); // Azul
    glBegin(GL_LINE_STRIP);
    for (double i = 0; i <= 2 * M_PI; i += 0.01) {
        double r = 3.0 - 3.0 * sin(i);  // FUNCION CARDIOIDE
        double x = r * cos(i);
        double y = r * sin(i);
        glVertex2d(x, y);
    }
    glEnd();
}

void espiralFermat(double a, double f) {
    // Ajuste visual para que se parezca a la referencia.
    // f controla el alcance angular total en multiplos de PI.
    double thetaMax = f * M_PI;
    glLineWidth(2.0);
    glColor3d(0.0, 0.0, 1.0); // Azul
    glBegin(GL_LINE_STRIP);

    for (double theta = 0; theta <= thetaMax; theta += 0.05) {
        double r = a * theta;
        double x = r * cos(theta);
        double y = r * sin(theta);
        glVertex2d(x, y);
    }
    glEnd();
}

void linea(double anguloGrados, double largo) {
    double anguloRadianes = anguloGrados * (M_PI / 180.0);
    double xFinal = largo * cos(anguloRadianes);
    double yFinal = largo * sin(anguloRadianes);
    glLineWidth(1.0);
    glColor3d(0.5, 0.5, 0.5); // Gris para que contraste con la curva azul
    glBegin(GL_LINES);
        glVertex2d(0.0, 0.0);
        glVertex2d(xFinal, yFinal);
    glEnd();
}

void circunferencia(double radio) {
    glLineWidth(1.0);
    glColor3d(0.5, 0.5, 0.5); // Gris

    glBegin(GL_LINE_LOOP);
    for (double i = 0; i <= 2 * M_PI; i += 0.05) { // Un paso ligeramente mayor mejora el rendimiento
        double x = radio * cos(i);
        double y = radio * sin(i);
        glVertex2d(x, y);
    }
    glEnd();
}

static void key(unsigned char key, int x, int y) {
    if (key == 27) exit(0); // Tecla ESC para salir
    
    // Cambiar la figura actual dependiendo del número presionado
    if (key == '1') figuraActual = 1;
    if (key == '2') figuraActual = 2;
    if (key == '3') figuraActual = 3;
    if (key == '4') figuraActual = 4;
    
    // Forzar a OpenGL a redibujar la pantalla con la nueva figura
    glutPostRedisplay(); 
}

int main(int argc, char *argv[]) {
    glutInit(&argc, argv);
    glutInitWindowSize(600, 600); // Se recomienda ventana cuadrada para curvas polares
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutCreateWindow("Curvas Polares - 1, 2, 3, 4");
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key); // Vinculamos la función del teclado
    glClearColor(1.0, 1.0, 1.0, 1.0); // Fondo blanco
    glEnable(GL_DEPTH_TEST);
    glutMainLoop();
    return EXIT_SUCCESS;
}