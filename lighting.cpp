#include <windows.h>
#include "glut.h"
#include "lighting.h"

bool light0 = true;   // đèn trần
bool light1 = true;   // đèn bàn học
bool light2 = true;   // đèn WC
bool light3 = true;
void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    float spec[] = { 0.4f,0.4f,0.4f,1 };
    glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
    glMateriali(GL_FRONT, GL_SHININESS, 40);
}

void updateLights() {
    /* ── đèn trần – giảm độ sáng xuống ── */
    float p0[] = { 0, 7.5f, 0, 1 };
    float d0[] = { 0.6f, 0.57f, 0.48f, 1 };  // ← giảm từ 1.0 xuống 0.6
    float a0[] = { 0.15f, 0.14f, 0.12f, 1 }; // ← giảm ambient
    if (light0) {
        glEnable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_POSITION, p0);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, d0);
        glLightfv(GL_LIGHT0, GL_AMBIENT, a0);
    }
    else glDisable(GL_LIGHT0);

    /* ── đèn bàn học – spotlight chiếu từ trên xuống ── */
    float p1[] = { -5.5f, 4.5f, 5.0f, 1 };  // ← treo cao hơn bàn
    float d1[] = { 2.0f, 1.8f, 1.0f, 1 };
    float a1[] = { 0.3f, 0.27f, 0.15f, 1 };
    float s1[] = { 0.0f, -1.0f, 0.0f };      // ← chiếu thẳng xuống
    if (light1) {
        glEnable(GL_LIGHT1);
        glLightfv(GL_LIGHT1, GL_POSITION, p1);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, d1);
        glLightfv(GL_LIGHT1, GL_AMBIENT, a1);
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, s1);
        glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 35.0f);
        glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 4.0f);
    }
    else glDisable(GL_LIGHT1);

    /* ── đèn WC – trắng lạnh ── */
    float p2[] = { 7.5f, 6.5f, 4.5f, 1 };
    float d2[] = { 0.85f, 0.92f, 1.0f, 0.6 };
    if (light2) {
        glEnable(GL_LIGHT2);
        glLightfv(GL_LIGHT2, GL_POSITION, p2);
        glLightfv(GL_LIGHT2, GL_DIFFUSE, d2);
    }
    else glDisable(GL_LIGHT2);

    /* ── đèn đầu giường – vàng ấm ── */
    float p3[] = { -8.2f, 2.2f, -4.0f, 1 }; // ← vị trí đèn ngủ đầu giường
    float d3[] = { 1.2f, 1.0f, 0.5f, 1 };
    float a3[] = { 0.2f, 0.17f, 0.08f, 1 };
    if (light3) {
        glEnable(GL_LIGHT3);
        glLightfv(GL_LIGHT3, GL_POSITION, p3);
        glLightfv(GL_LIGHT3, GL_DIFFUSE, d3);
        glLightfv(GL_LIGHT3, GL_AMBIENT, a3);
        glLightf(GL_LIGHT3, GL_CONSTANT_ATTENUATION, 0.5f);
        glLightf(GL_LIGHT3, GL_LINEAR_ATTENUATION, 0.3f);
    }
    else glDisable(GL_LIGHT3);
}