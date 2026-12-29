/* Original project material, MIT licence. Client of the stock Mesa by egl.library, with a driver (softpipe): docs/slice-2.md.
 * usage: gluse NAME: a context without a window: clears a buffer and reads it back */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <EGL/egl.h>
#include <GL/gl.h>
int main(int argc, char **argv)
{
    EGLint a, b, n = 0, want[] = { EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT, EGL_NONE }, two[] = { EGL_NONE }, size[] = { EGL_WIDTH, 16, EGL_HEIGHT, 16, EGL_NONE };
    EGLDisplay d = eglGetDisplay(EGL_DEFAULT_DISPLAY); EGLConfig c; EGLContext x; EGLSurface s; unsigned char p[4] = { 0 };
    dup2(1, 2); setvbuf(stdout, NULL, _IONBF, 0);
    printf("%s: initialized %d\n", argv[1], eglInitialize(d, &a, &b));
    printf("  configurations %d %d, error %x\n", eglChooseConfig(d, want, &c, 1, &n), n, eglGetError()); if (!n) return 10;
    eglBindAPI(EGL_OPENGL_API); x = eglCreateContext(d, c, EGL_NO_CONTEXT, two); printf("  context %d, error %x\n", x != EGL_NO_CONTEXT, eglGetError());
    s = eglCreatePbufferSurface(d, c, size); printf("  surface %d, error %x\n", s != EGL_NO_SURFACE, eglGetError());
    if (!eglMakeCurrent(d, s, s, x)) { printf("  not current, error %x\n", eglGetError()); return 10; }
    printf("  renderer %s\n", glGetString(GL_RENDERER)); fflush(stdout);
    glClearColor(0, 1, 0, 1); glClear(GL_COLOR_BUFFER_BIT); glReadPixels(3, 3, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, p); printf("  pixel %02x%02x%02x%02x, GL error %x\n", p[0], p[1], p[2], p[3], glGetError());
    eglMakeCurrent(d, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); eglDestroyContext(d, x); eglDestroySurface(d, s); return 0;
}
