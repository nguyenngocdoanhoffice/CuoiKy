#include <windows.h>
#include "glut.h"
#include "draw.h"
#include "lighting.h"
#include "input.h"
#include <math.h>

float fanAngle = 0.0f;
float doorAngle = 0.0f;
bool  doorOpen = false;
extern bool fanOn;   // ← thêm ở đầu file

void reshape(int w, int h) {
    if (!h) h = 1;
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(55.0f, (float)w / h, 0.1f, 200.0f);
    glMatrixMode(GL_MODELVIEW);
    glViewport(0, 0, w, h);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float rad = rotY * 3.14159f / 180.0f;
    float radX = rotX * 3.14159f / 180.0f;
    float lx = camX - sinf(rad) * cosf(radX);
    float ly = camY - sinf(radX);
    float lz = camZ - cosf(rad) * cosf(radX);
    gluLookAt(camX, camY, camZ, lx, ly, lz, 0, 1, 0);

    /* animation quạt */
    if (fanOn) {
        fanAngle += 2.5f;
        if (fanAngle > 360) fanAngle -= 360;
    }
    else {
        fanAngle = 0.0f;  // ← reset về vị trí dừng hẳn
    }

    if (doorOpen && doorAngle < 88.0f) doorAngle += 2.0f;
    if (!doorOpen && doorAngle > 0.0f)  doorAngle -= 2.0f;

    updateLights();
    drawScene();
    glutSwapBuffers();
}
void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    setupLighting();
    float ga[] = { 0.30f,0.30f,0.30f,1 };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ga);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    glClearColor(0.08f, 0.08f, 0.10f, 1);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1100, 720);
    glutCreateWindow("PHONG TRO 3D");
    init();
    glutDisplayFunc(display);
    glutIdleFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutMainLoop();
    return 0;
}