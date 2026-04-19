#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <stdlib.h>
#include <math.h>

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

    int N = 20;
    float L = 7.0f;
    float paso = L / N;

    glColor3f(1.0f, 0.64f, 0.0f);
    glBegin(GL_LINES);

    for (int i = 0; i <= N; i++) {
        float d1 = i * paso;
        float d2 = L - (i * paso);

        glVertex2f(0, d2);
        glVertex2f(d1, 0);

        glVertex2f(0, d2);
        glVertex2f(-d1, 0);

        glVertex2f(0, -d2);
        glVertex2f(-d1, 0);

        glVertex2f(0, -d2);
        glVertex2f(d1, 0);
    }
    glEnd();
    glutSwapBuffers();
}

static void key(unsigned char key, int x, int y) {
    if (key == 27) exit(0);
}

int main(int argc, char *argv[]) {
    glutInit(&argc, argv);
    glutInitWindowSize(640, 480);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutCreateWindow("EJERCICIO 4");
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glClearColor(1, 1, 1, 1);
    glEnable(GL_DEPTH_TEST);
    glutMainLoop();
    return EXIT_SUCCESS;
}