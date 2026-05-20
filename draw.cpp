#include <windows.h>
#include "glut.h"
#include <math.h>
#include "draw.h"

extern float fanAngle;
extern float doorAngle;
extern bool  doorOpen;

// ─────────────────────────────────────────
//  HELPER
// ─────────────────────────────────────────
static void box(float w, float h, float d) {
    glPushMatrix();
    glScalef(w, h, d);
    glutSolidCube(1.0f);
    glPopMatrix();
}

static void cyl(float r, float h, int sl = 16) {
    GLUquadric* q = gluNewQuadric();
    gluCylinder(q, r, r, h, sl, 4);
    gluDeleteQuadric(q);
}

// ─────────────────────────────────────────
//  PHÒNG  (18 × 8 × 14)
// ─────────────────────────────────────────
static void drawRoom() {
    // sàn gỗ
    glColor3f(0.55f, 0.33f, 0.13f);
    glPushMatrix(); glTranslatef(0, 0, 0);   box(18, 0.1f, 14); glPopMatrix();

    // trần trắng
    glColor3f(0.95f, 0.95f, 0.95f);
    glPushMatrix(); glTranslatef(0, 8, 0);   box(18, 0.1f, 14); glPopMatrix();

    // tường sau
    glColor3f(0.92f, 0.88f, 0.82f);
    glPushMatrix(); glTranslatef(0, 4, -7);  box(18, 8, 0.12f); glPopMatrix();

    // tường trái
    glColor3f(0.88f, 0.84f, 0.78f);
    glPushMatrix(); glTranslatef(-9, 4, 0);  box(0.12f, 8, 14); glPopMatrix();

    // tường phải
    glPushMatrix(); glTranslatef(9, 4, 0);   box(0.12f, 8, 14); glPopMatrix();

    // tường trước trái + phải (chừa cửa giữa)
    glColor3f(0.92f, 0.88f, 0.82f);
    glPushMatrix(); glTranslatef(-5.5f, 4, 7); box(7, 8, 0.12f); glPopMatrix();
    glPushMatrix(); glTranslatef(5.5f, 4, 7); box(7, 8, 0.12f); glPopMatrix();
    // ô trên cửa
    glPushMatrix(); glTranslatef(0, 7.1f, 7);  box(4, 1.8f, 0.12f); glPopMatrix();
}

// ─────────────────────────────────────────
//  CỬA RA VÀO
// ─────────────────────────────────────────
static void drawDoor() {
    // khung cửa
    glColor3f(0.40f, 0.22f, 0.08f);
    glPushMatrix(); glTranslatef(-2.08f, 3.1f, 7);  box(0.16f, 6.2f, 0.18f); glPopMatrix();
    glPushMatrix(); glTranslatef(2.08f, 3.1f, 7);  box(0.16f, 6.2f, 0.18f); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 6.25f, 7);       box(4.3f, 0.16f, 0.18f); glPopMatrix();

    // cánh cửa
    glPushMatrix();
    glTranslatef(-2.0f, 0, 7.0f);
    glRotatef(-doorAngle, 0, 1, 0);
    glTranslatef(2.0f, 3.1f, 0);
    glColor3f(0.62f, 0.42f, 0.18f);
    box(4.0f, 6.0f, 0.10f);
    // tay nắm
    glColor3f(0.80f, 0.65f, 0.10f);
    glPushMatrix(); glTranslatef(1.6f, 0, 0.08f); glutSolidSphere(0.12f, 12, 12); glPopMatrix();
    glPopMatrix();
}

// ─────────────────────────────────────────
//  CỬA SỔ
// ─────────────────────────────────────────
static void drawWindow() {
    // khung gỗ
    glColor3f(0.40f, 0.22f, 0.08f);
    glPushMatrix(); glTranslatef(-6.5f, 4.5f, -6.96f); box(3.2f, 2.5f, 0.14f); glPopMatrix();

    // kính
    glColor3f(0.72f, 0.88f, 0.95f);
    glPushMatrix(); glTranslatef(-6.5f, 4.5f, -6.94f); box(2.85f, 2.1f, 0.05f); glPopMatrix();

    // chia kính ngang
    glColor3f(0.40f, 0.22f, 0.08f);
    glPushMatrix(); glTranslatef(-6.5f, 4.5f, -6.93f); box(2.85f, 0.08f, 0.07f); glPopMatrix();

    // chia kính dọc
    glPushMatrix(); glTranslatef(-6.5f, 4.5f, -6.93f); box(0.08f, 2.1f, 0.07f); glPopMatrix();
}

// ─────────────────────────────────────────
//  GIƯỜNG + TỦ ĐẦU GIƯỜNG
// ─────────────────────────────────────────
static void drawBed() {
    // 4 chân giường
    glColor3f(0.35f, 0.18f, 0.07f);
    float lx[] = { -7.6f, -7.6f, -4.4f, -4.4f };
    float lz[] = { -5.8f, -1.2f, -5.8f, -1.2f };
    for (int i = 0; i < 4; i++) {
        glPushMatrix(); glTranslatef(lx[i], 0.2f, lz[i]); box(0.2f, 0.4f, 0.2f); glPopMatrix();
    }

    // khung giường
    glColor3f(0.42f, 0.22f, 0.09f);
    glPushMatrix(); glTranslatef(-6.0f, 0.45f, -3.5f); box(3.5f, 0.5f, 5.0f); glPopMatrix();

    // đầu giường
    glPushMatrix(); glTranslatef(-6.0f, 1.4f, -5.9f);  box(3.5f, 1.8f, 0.28f); glPopMatrix();

    // đệm
    glColor3f(0.90f, 0.85f, 0.78f);
    glPushMatrix(); glTranslatef(-6.0f, 0.82f, -3.2f); box(3.2f, 0.35f, 4.5f); glPopMatrix();

    // chăn
    glColor3f(0.28f, 0.48f, 0.75f);
    glPushMatrix(); glTranslatef(-6.0f, 1.06f, -2.5f); box(3.0f, 0.22f, 3.2f); glPopMatrix();

    // gối
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix(); glTranslatef(-6.0f, 1.06f, -5.1f); box(2.8f, 0.25f, 0.9f); glPopMatrix();

    // tủ đầu giường
    glColor3f(0.42f, 0.22f, 0.09f);
    glPushMatrix(); glTranslatef(-8.2f, 0.6f, -4.0f);  box(1.2f, 1.2f, 1.4f); glPopMatrix();

    // ngăn kéo
    glColor3f(0.30f, 0.14f, 0.05f);
    glPushMatrix(); glTranslatef(-8.2f, 0.55f, -3.31f); box(0.9f, 0.35f, 0.05f); glPopMatrix();

    // tay nắm ngăn kéo
    glColor3f(0.75f, 0.60f, 0.10f);
    glPushMatrix(); glTranslatef(-8.2f, 0.55f, -3.28f); glutSolidSphere(0.06f, 8, 8); glPopMatrix();

    // đèn ngủ - cột
    glColor3f(0.15f, 0.15f, 0.15f);
    glPushMatrix();
    glTranslatef(-8.2f, 1.22f, -4.0f);
    glRotatef(-90, 1, 0, 0);
    cyl(0.04f, 0.45f);
    glPopMatrix();

    // đèn ngủ - bóng
    glColor3f(1.0f, 0.92f, 0.50f);
    glPushMatrix(); glTranslatef(-8.2f, 1.82f, -4.0f); glutSolidSphere(0.14f, 12, 12); glPopMatrix();
}

// ─────────────────────────────────────────
//  BÀN HỌC + GHẾ
// ─────────────────────────────────────────
// ─────────────────────────────────────────
//  BÀN HỌC + GHẾ
// ─────────────────────────────────────────
// ─────────────────────────────────────────
//  BÀN HỌC + GHẾ  (đặt ở vị trí bếp cũ)
// ─────────────────────────────────────────
static void drawDesk() {
    // mặt bàn
    glColor3f(0.52f, 0.32f, 0.12f);
    glPushMatrix(); glTranslatef(-5.5f, 1.55f, 5.0f); box(3.8f, 0.14f, 2.0f); glPopMatrix();

    // 4 chân bàn
    glColor3f(0.38f, 0.20f, 0.07f);
    float bx[] = { -7.3f, -7.3f, -3.7f, -3.7f };
    float bz[] = { 4.1f,  5.9f,  4.1f,  5.9f };
    for (int i = 0; i < 4; i++) {
        glPushMatrix(); glTranslatef(bx[i], 0.78f, bz[i]); box(0.14f, 1.55f, 0.14f); glPopMatrix();
    }

    // laptop - đế (bàn phím)
    glColor3f(0.18f, 0.18f, 0.18f);
    glPushMatrix(); glTranslatef(-5.5f, 1.64f, 5.2f); box(1.3f, 0.05f, 0.85f); glPopMatrix();

    // laptop - màn hình (đổi -90 -> +90, dịch bản lề về cạnh z nhỏ của đế)
    glColor3f(0.18f, 0.18f, 0.18f);
    glPushMatrix();
    glTranslatef(-5.5f, 1.64f, 5.625f);  // cạnh sau của đế
    glRotatef(90, 1, 0, 0);              // đổi thành +90
    glTranslatef(0, 0, -0.40f);          // dựng lên trên
    box(1.3f, 0.04f, 0.80f);
    glPopMatrix();

    // màn hình xanh
    glColor3f(0.08f, 0.50f, 0.98f);
    glPushMatrix();
    glTranslatef(-5.5f, 1.64f, 5.625f);
    glRotatef(90, 1, 0, 0);
    glTranslatef(0, 0, -0.40f);
    box(1.1f, 0.01f, 0.65f);
    glPopMatrix();

    // sách - dựng đứng sát mép trái bàn, trong phạm vi bàn
    float bc[3][3] = { {0.85f,0.15f,0.15f},{0.15f,0.45f,0.85f},{0.15f,0.72f,0.25f} };
    for (int i = 0; i < 3; i++) {
        glColor3f(bc[i][0], bc[i][1], bc[i][2]);
        glPushMatrix();
        glTranslatef(-6.8f + i * 0.22f, 1.90f, 5.2f);
        box(0.18f, 0.50f, 0.9f);
        glPopMatrix();
    }

    // ghế - mặt ngồi (phía trước bàn, z nhỏ hơn = quay vào bàn)
    glColor3f(0.18f, 0.18f, 0.18f);
    glPushMatrix(); glTranslatef(-5.5f, 0.92f, 3.2f); box(1.1f, 0.12f, 1.1f); glPopMatrix();

    // ghế - lưng tựa (phía sau ghế, xa bàn)
    glPushMatrix(); glTranslatef(-5.5f, 1.35f, 2.65f); box(1.1f, 0.85f, 0.10f); glPopMatrix();

    // ghế - cột giữa
    glColor3f(0.12f, 0.12f, 0.12f);
    glPushMatrix();
    glTranslatef(-5.5f, 0.46f, 3.2f);
    glRotatef(-90, 1, 0, 0);
    cyl(0.06f, 0.46f);
    glPopMatrix();

    // ghế - đế
    glPushMatrix(); glTranslatef(-5.5f, 0.10f, 3.2f); box(0.9f, 0.12f, 0.9f); glPopMatrix();

    // ghế - 4 bánh xe
    float cx[] = { -5.95f, -5.95f, -5.05f, -5.05f };
    float cz[] = { 2.75f,  3.65f,  2.75f,  3.65f };
    for (int i = 0; i < 4; i++) {
        glPushMatrix(); glTranslatef(cx[i], 0.08f, cz[i]); glutSolidSphere(0.09f, 8, 8); glPopMatrix();
    }
}

// ─────────────────────────────────────────
//  TỦ QUẦN ÁO
// ─────────────────────────────────────────
static void drawWardrobe() {
    // thân tủ
    glColor3f(0.45f, 0.24f, 0.10f);
    glPushMatrix(); glTranslatef(7.0f, 2.8f, -5.5f); box(3.5f, 5.6f, 1.8f); glPopMatrix();

   

    // tay nắm trái
    glColor3f(0.80f, 0.65f, 0.10f);
    glPushMatrix(); glTranslatef(5.85f, 2.8f, -4.57f); glutSolidSphere(0.09f, 10, 10); glPopMatrix();

    // tay nắm phải
    glPushMatrix(); glTranslatef(8.15f, 2.8f, -4.57f); glutSolidSphere(0.09f, 10, 10); glPopMatrix();

    // ngăn kéo 1
    glColor3f(0.35f, 0.16f, 0.06f);
    glPushMatrix(); glTranslatef(7.0f, 0.32f, -4.61f); box(3.1f, 0.40f, 0.07f); glPopMatrix();
    glColor3f(0.80f, 0.65f, 0.10f);
    glPushMatrix(); glTranslatef(7.0f, 0.32f, -4.57f); glutSolidSphere(0.07f, 8, 8); glPopMatrix();

    // ngăn kéo 2
    glColor3f(0.35f, 0.16f, 0.06f);
    glPushMatrix(); glTranslatef(7.0f, 0.87f, -4.61f); box(3.1f, 0.40f, 0.07f); glPopMatrix();
    glColor3f(0.80f, 0.65f, 0.10f);
    glPushMatrix(); glTranslatef(7.0f, 0.87f, -4.57f); glutSolidSphere(0.07f, 8, 8); glPopMatrix();
}

// ─────────────────────────────────────────
//  TV + KỆ TV
// ─────────────────────────────────────────
static void drawTV() {
    // kệ TV - dịch vào trong (z: -6.7 -> -6.0)
    glColor3f(0.35f, 0.18f, 0.07f);
    glPushMatrix(); glTranslatef(0.0f, 0.55f, -6.0f); box(5.5f, 1.1f, 1.2f); glPopMatrix();

    // 2 chân kệ
    glColor3f(0.28f, 0.13f, 0.05f);
    float kx[] = { -2.4f, 2.4f };
    for (int i = 0; i < 2; i++) {
        glPushMatrix(); glTranslatef(kx[i], 0.22f, -6.0f); box(0.18f, 0.44f, 1.0f); glPopMatrix();
    }

    // ô kệ giữa
    glColor3f(0.30f, 0.15f, 0.06f);
    glPushMatrix(); glTranslatef(0.0f, 0.55f, -5.42f); box(5.3f, 0.9f, 0.06f); glPopMatrix();

    // đầu DVD
    glColor3f(0.10f, 0.10f, 0.10f);
    glPushMatrix(); glTranslatef(-1.0f, 1.18f, -5.88f); box(1.8f, 0.22f, 0.9f); glPopMatrix();

    // khung TV đen - sát tường sau
    glColor3f(0.08f, 0.08f, 0.08f);
    glPushMatrix(); glTranslatef(0.0f, 3.2f, -6.88f); box(4.8f, 2.9f, 0.14f); glPopMatrix();

    // màn hình TV
    glColor3f(0.04f, 0.18f, 0.35f);
    glPushMatrix(); glTranslatef(0.0f, 3.2f, -6.85f); box(4.4f, 2.5f, 0.05f); glPopMatrix();

    // chân TV (nối kệ với TV)
    glColor3f(0.12f, 0.12f, 0.12f);
    glPushMatrix(); glTranslatef(0.0f, 1.88f, -6.82f); box(1.2f, 0.18f, 0.18f); glPopMatrix();
}


// ─────────────────────────────────────────
//  NHÀ VỆ SINH
// ─────────────────────────────────────────
static void drawBathroom() {
    // vách ngăn
    glColor3f(0.82f, 0.82f, 0.82f);
    glPushMatrix(); glTranslatef(4.94f, 3.5f, 4.0f); box(0.12f, 7.0f, 6.0f); glPopMatrix();

    // gạch men sàn
    glColor3f(0.88f, 0.88f, 0.90f);
    glPushMatrix(); glTranslatef(7.0f, 0.06f, 4.5f); box(3.9f, 0.05f, 5.0f); glPopMatrix();

    // bồn cầu đế
    glColor3f(0.96f, 0.96f, 0.96f);
    glPushMatrix(); glTranslatef(7.5f, 0.38f, 6.2f); box(0.8f, 0.5f, 1.2f); glPopMatrix();

    // bồn cầu thân
    glPushMatrix(); glTranslatef(7.5f, 0.72f, 5.9f); glutSolidSphere(0.38f, 16, 16); glPopMatrix();

    // két nước
    glColor3f(0.93f, 0.93f, 0.93f);
    glPushMatrix(); glTranslatef(7.5f, 1.1f, 6.7f); box(0.72f, 0.65f, 0.38f); glPopMatrix();
    // gương
    glColor3f(0.40f, 0.22f, 0.08f);
    glPushMatrix(); glTranslatef(8.90f, 3.2f, 3.5f); box(0.06f, 1.55f, 1.25f); glPopMatrix();
    glColor3f(0.68f, 0.88f, 0.94f);
    glPushMatrix(); glTranslatef(8.88f, 3.2f, 3.5f); box(0.05f, 1.4f, 1.1f);  glPopMatrix();
}

// ─────────────────────────────────────────
//  QUẠT TRẦN
// ─────────────────────────────────────────
static void drawFan() {
    // ty quạt
    glColor3f(0.55f, 0.55f, 0.55f);
    glPushMatrix();
    glTranslatef(0, 7.98f, 0);
    glRotatef(90, 1, 0, 0);
    cyl(0.06f, 0.75f, 12);
    glPopMatrix();

    // motor
    glColor3f(0.75f, 0.75f, 0.75f);
    glPushMatrix(); glTranslatef(0, 7.22f, 0); glutSolidSphere(0.22f, 16, 16); glPopMatrix();

    // 4 cánh quạt (quay)
    glPushMatrix();
    glTranslatef(0, 7.16f, 0);
    glRotatef(fanAngle, 0, 1, 0);
    glColor3f(0.85f, 0.72f, 0.52f);
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glRotatef(i * 90.0f, 0, 1, 0);
        glTranslatef(0.75f, 0, 0);
        box(1.2f, 0.05f, 0.38f);
        glPopMatrix();
    }
    glPopMatrix();
}

// ─────────────────────────────────────────
//  ĐÈN TRẦN
// ─────────────────────────────────────────
static void drawCeilingLight() {
    glColor3f(0.92f, 0.92f, 0.92f);
    glPushMatrix(); glTranslatef(0, 7.94f, 0); box(1.8f, 0.12f, 1.8f); glPopMatrix();
    glColor3f(1.0f, 0.98f, 0.85f);
    glPushMatrix(); glTranslatef(0, 7.88f, 0); box(1.5f, 0.08f, 1.5f); glPopMatrix();
}

// ─────────────────────────────────────────
//  TRANH TƯỜNG
// ─────────────────────────────────────────
static void drawWallArt() {
    // khung
    glColor3f(0.32f, 0.16f, 0.06f);
    glPushMatrix(); glTranslatef(2.0f, 4.8f, -6.93f); box(3.8f, 2.5f, 0.12f); glPopMatrix();

    // nền tranh
    glColor3f(0.25f, 0.45f, 0.70f);
    glPushMatrix(); glTranslatef(2.0f, 4.8f, -6.90f); box(3.4f, 2.1f, 0.05f); glPopMatrix();

    // dải màu trang trí
    glColor3f(0.90f, 0.75f, 0.20f);
    glPushMatrix(); glTranslatef(0.8f, 4.8f, -6.88f); box(0.8f, 1.8f, 0.03f); glPopMatrix();
    glColor3f(0.85f, 0.35f, 0.20f);
    glPushMatrix(); glTranslatef(2.0f, 4.8f, -6.88f); box(0.8f, 1.8f, 0.03f); glPopMatrix();
    glColor3f(0.25f, 0.68f, 0.38f);
    glPushMatrix(); glTranslatef(3.2f, 4.8f, -6.88f); box(0.8f, 1.8f, 0.03f); glPopMatrix();
}

// ─────────────────────────────────────────
//  DRAW SCENE TỔNG
// ─────────────────────────────────────────
void drawScene() {
    drawRoom();
    drawDoor();
    drawWindow();
    drawBed();
    drawDesk();
    drawWardrobe();
    drawTV();
    
    drawBathroom();
    drawFan();
    drawCeilingLight();
    drawWallArt();
}