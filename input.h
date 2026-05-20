#pragma once
extern float camX, camY, camZ;
extern float rotX, rotY;
extern bool  fanOn; 
void keyboard(unsigned char key, int x, int y);
void mouse(int button, int state, int x, int y);
void motion(int x, int y);
