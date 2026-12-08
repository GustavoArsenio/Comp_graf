/* Stub de glu.h para Windows - usado em ambiente Linux */
#ifndef GL_GLU_H
#define GL_GLU_H

#include <stdio.h>

/* Funções reais do GLUT (implementadas na biblioteca) */
extern void gluLookAt(GLdouble, GLdouble, GLdouble, 
                       GLdouble, GLdouble, GLdouble,
                       GLdouble, GLdouble);
extern void gluBuild2DMipmaps(GLenum, GLsizei, GLsizei, 
                               GLenum, GLenum, const GLvoid*);
extern void gluPerspective(GLdouble, GLdouble, 
                           GLdouble, GLdouble);

#endif
