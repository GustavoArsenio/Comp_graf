


/*
 * GLUT Shapes Demo
 *
 * Written by Nigel Stewart November 2003
 *
 * This program is test harness for the sphere, cone
 * and torus shapes in GLUT.
 *
 * Spinning wireframe and smooth shaded shapes are
 * displayed until the ESC or q key is pressed.  The
 * number of geometry stacks and slices can be adjusted
 * using the + and - keys.
 */
#include "/tmp/gl-expl/windows.h"
#include <math.h>
#include <time.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>

static int slices = 16;
static int stacks = 16;
GLuint idTextura;

// Mouse Configs

float deltaAngle = 0.0f;
float deltaAngle2 = 0.0f;
float deltaMove = 0;
int xOrigin = -1;
int yOrigin = -1;
float angle2 = 0.0f;
float y_global= 5.00f;
float x_global= 422.65f;
float z = 188.35f;
float switch_maps=1;

//minimap Configs

 int subWindow2;
 int mainWindow;
 int subWindow3;
 int subWindow1;
 int border = 6;
 int xMiniMap;
 int yMiniMap;
 int zMiniMap;

  // width and height of the window

 int h,w;


//---------------- Estruturas para colisão ----------------//
struct LISTA{
	struct LISTA *anterior;
	float x,y,z;
	struct LISTA *proximo;
};
