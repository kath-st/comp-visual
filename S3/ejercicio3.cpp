#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <stdlib.h>

// 1. Definir los 3 vértices del triángulo
const double V1x = 0.0,   V1y = 8.0;   // Vértice Superior
const double V2x = -8.0,  V2y = -6.0;  // Vértice Inferior Izquierdo
const double V3x = 8.0,   V3y = -6.0;  // Vértice Inferior Derecho

const int N = 12; // Número de puntos por arista indicados en el gráfico

// Función de Interpolación Lineal (lerp)
// Nos permite encontrar un punto intermedio entre A y B basado en un porcentaje 't' (0 a 1)
double lerp(double a, double b, double t) {
    return a + (b - a) * t;
}

static void resize(int width, int height) {
    const float ar = (float) width / (float) height;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Usamos proyección ortogonal (2D) ajustada al aspecto de la ventana
    glOrtho(-10.0 * ar, 10.0 * ar, -10.0, 10.0, -1.0, 1.0); 
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Dibujar el contorno del triángulo principal (en negro)
    glLineWidth(2.0);
    glColor3d(0.0, 0.0, 0.0);
    glBegin(GL_LINE_LOOP);
        glVertex2d(V1x, V1y);
        glVertex2d(V2x, V2y);
        glVertex2d(V3x, V3y);
    glEnd();

    glLineWidth(1.5);

    // ----------------------------------------------------------------
    // CURVA ROJA (Esquina Inferior Izquierda)
    // Conecta la arista izquierda (V1 -> V2) con la inferior (V2 -> V3)
    // ----------------------------------------------------------------
    glColor3d(1.0, 0.2, 0.2); // Rojo
    glBegin(GL_LINES);
    for (int i = 0; i <= N; i++) {
        double t = (double)i / N; // t va de 0.0 a 1.0
        
        // Punto en la arista izquierda
        double px = lerp(V1x, V2x, t);
        double py = lerp(V1y, V2y, t);
        
        // Punto en la arista inferior
        double qx = lerp(V2x, V3x, t);
        double qy = lerp(V2y, V3y, t);
        
        glVertex2d(px, py);
        glVertex2d(qx, qy);
    }
    glEnd();

    // ----------------------------------------------------------------
    // CURVA AZUL (Esquina Inferior Derecha)
    // Conecta la arista inferior (V2 -> V3) con la derecha (V3 -> V1)
    // ----------------------------------------------------------------
    glColor3d(0.2, 0.6, 1.0); // Azul claro
    glBegin(GL_LINES);
    for (int i = 0; i <= N; i++) {
        double t = (double)i / N;
        
        // Punto en la arista inferior
        double px = lerp(V2x, V3x, t);
        double py = lerp(V2y, V3y, t);
        
        // Punto en la arista derecha
        double qx = lerp(V3x, V1x, t);
        double qy = lerp(V3y, V1y, t);
        
        glVertex2d(px, py);
        glVertex2d(qx, qy);
    }
    glEnd();

    // ----------------------------------------------------------------
    // CURVA VERDE (Esquina Superior)
    // Conecta la arista derecha (V3 -> V1) con la izquierda (V1 -> V2)
    // ----------------------------------------------------------------
    glColor3d(0.2, 0.8, 0.4); // Verde claro
    glBegin(GL_LINES);
    for (int i = 0; i <= N; i++) {
        double t = (double)i / N;
        
        // Punto en la arista derecha
        double px = lerp(V3x, V1x, t);
        double py = lerp(V3y, V1y, t);
        
        // Punto en la arista izquierda
        double qx = lerp(V1x, V2x, t);
        double qy = lerp(V1y, V2y, t);
        
        glVertex2d(px, py);
        glVertex2d(qx, qy);
    }
    glEnd();

    glutSwapBuffers();
}

static void key(unsigned char key, int x, int y) {
    if (key == 27) exit(0); // Tecla ESC
}

int main(int argc, char *argv[]) {
    glutInit(&argc, argv);
    glutInitWindowSize(600, 600); 
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutCreateWindow("Ejercicio 03 - Triangulo Parabolico de Bezier");
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glClearColor(1.0, 1.0, 1.0, 1.0); // Fondo blanco
    glutMainLoop();
    return EXIT_SUCCESS;
}