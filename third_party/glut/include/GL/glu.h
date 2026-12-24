/* Minimal GLU declarations used with the vendored GLUT header. */
#ifndef GL_GLU_H
#define GL_GLU_H

#include <GL/gl.h>

#if defined(_WIN32)
#define GLU_APIENTRY __stdcall
#else
#define GLU_APIENTRY
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern void GLU_APIENTRY gluLookAt(GLdouble eyeX, GLdouble eyeY, GLdouble eyeZ,
                                   GLdouble centerX, GLdouble centerY, GLdouble centerZ,
                                   GLdouble upX, GLdouble upY, GLdouble upZ);
extern GLint GLU_APIENTRY gluBuild2DMipmaps(GLenum target, GLint internalFormat,
                                             GLsizei width, GLsizei height,
                                             GLenum format, GLenum type,
                                             const GLvoid *data);
extern void GLU_APIENTRY gluPerspective(GLdouble fovy, GLdouble aspect,
                                        GLdouble zNear, GLdouble zFar);

#ifdef __cplusplus
}
#endif

#undef GLU_APIENTRY

#endif
