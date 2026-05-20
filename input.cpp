#include <windows.h>
#include "glut.h"
#include <math.h>
#include "lighting.h"
#include "input.h"

float camX = 0, camY = 4.5f, camZ = 12.0f;
float rotX = 15.0f, rotY = 0.0f;
int   lastX, lastY;
bool  isDrag = false;
bool fanOn = true;   // ← thêm ở đầu file, mặc định bật
extern bool doorOpen;
extern bool wcDoorOpen;

void keyboard(unsigned char key, int x, int y) {
    float sp = 0.45f;
    float rad = rotY * 3.14159f / 180.0f;
    switch (key) {
    case 'w': case 'W': camX -= sinf(rad) * sp; camZ -= cosf(rad) * sp; break;
    case 's': case 'S': camX += sinf(rad) * sp; camZ += cosf(rad) * sp; break;
    case 'a': case 'A': camX -= cosf(rad) * sp; camZ += sinf(rad) * sp; break;
    case 'd': case 'D': camX += cosf(rad) * sp; camZ -= sinf(rad) * sp; break;
    case 'q': case 'Q': camY += sp; break;
    case 'e': case 'E': camY -= sp; break;
    case 'f': case 'F': doorOpen = !doorOpen; break;
    case 'v': case 'V': fanOn = !fanOn; break;   // ← thêm
    case '1': light0 = !light0; break;
    case '2': light1 = !light1; break;
    case '3': light2 = !light2; break;
    case '4': light3 = !light3; break;  // ← thêm

    case 27: exit(0);
    }
    glutPostRedisplay();
}
void mouse(int btn, int st, int x, int y) {
    if (btn == GLUT_LEFT_BUTTON) { isDrag = (st == GLUT_DOWN); lastX = x; lastY = y; }
}
void motion(int x, int y) {
    if (isDrag) {
        rotY += (x - lastX) * 0.4f;
        rotX += (y - lastY) * 0.4f;
        if (rotX > 89)rotX = 89; if (rotX < -89)rotX = -89;
        lastX = x; lastY = y;
    }
}