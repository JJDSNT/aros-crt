/* Original project material, MIT licence. Client of the stock egl.library: docs/real-libraries-2.md.
 *   euse NAME WORD...   get       ask for the display, compare it with the one of the client before
 *                       init      initialize it and make a context, tidy nothing
 *                       debug     give the library a function of this program for its messages
 *                       error     make an error
 *                       lose, fill, unload LIB   as zuse */
#define LOG "SYS:out/euse.log"
#include "../qualification/cases/note.h"
#include "unload.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <proto/egl.h>
struct Library *EGLBase;
static void message(EGLenum e, const char *c, EGLint t, EGLLabelKHR a, EGLLabelKHR b, const char *m) { note(F("  message %p to the function of this program\n"), e); }
int main(int argc, char **argv)
{
    int i; EGLDisplay d = NULL; note(F("client %s\n"), F(argv[1]));
    for (i = 2; i < argc; i++) {
        char *w = argv[i];
        if (!strcmp(w, "unload")) { unload_library(argv[++i]); continue; }
        if (!strcmp(w, "fill")) { fill_memory(); continue; }
        if (!strcmp(w, "lose")) { char *p = malloc(200000); if (p) memset(p, 1, 200000); continue; }
        if (!EGLBase && !(EGLBase = OpenLibrary(S("egl.library"), 0))) { note(F("no library\n"), 0); return 20; }
        if (!strcmp(w, "get")) {
            char t[32] = ""; BPTR f = Open(S("SYS:out/display"), MODE_OLDFILE); void *o; IPTR *p;
            if (f) { Read(f, t, 31); Close(f); } o = (void *)strtoul(t, NULL, 16); d = eglGetDisplay(EGL_DEFAULT_DISPLAY); p = (IPTR *)d;
            note(F("display %p, the same as before %p, error %p, first words %p %p\n"), d, o == d, eglGetError(), p ? p[0] : 0, p ? p[1] : 0);
            snprintf(t, sizeof t, "%p\n", d); if ((f = Open(S("SYS:out/display"), MODE_NEWFILE))) { Write(f, t, strlen(t)); Close(f); }
        } else if (!strcmp(w, "init")) {
            EGLint a = 0, b = 0, n = 0, r; EGLConfig c = NULL; EGLContext x = NULL; EGLint want[] = { EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT, EGL_NONE };
            if (!d) d = eglGetDisplay(EGL_DEFAULT_DISPLAY); 
            r = eglInitialize(d, &a, &b); note(F("initialized %p, version %p.%p, error %p\n"), r, a, b, eglGetError());
            if (r) { eglBindAPI(EGL_OPENGL_API); eglChooseConfig(d, want, &c, 1, &n); if (n) x = eglCreateContext(d, c, EGL_NO_CONTEXT, NULL); note(F("configurations %p, context %p, error %p\n"), n, x != NULL, eglGetError()); }
        } else if (!strcmp(w, "debug")) {
            EGLint (*set)(EGLDEBUGPROCKHR, const EGLAttrib *) = (void *)eglGetProcAddress("eglDebugMessageControlKHR"); note(F("debug function %p\n"), set != NULL); if (set) note(F("set, answer %p\n"), set(message, NULL));
        } else if (!strcmp(w, "error")) { EGLint r = eglTerminate((EGLDisplay)(IPTR)0x1234); note(F("error made, answer %p error %p\n"), r, eglGetError()); }
        else note(F("unknown word %s\n"), F(w));
    }
    if (EGLBase) CloseLibrary(EGLBase);
    note(F("client ends\n"), 0); return 0;
}
