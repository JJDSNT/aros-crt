/* Original project material, MIT licence. Client of mlib.library. With -DDOSONLY it has no C library of its own (no startup code that opens it). docs/slice-2.md
 * usage: muse NAME STEPS   steps: s p i o l u t as in mlib.c; f opens T:NAME and lets the library write to it, then reads it back; D asks for the library's number with dup2();
 *   n the library's number; O its output changed by SelectOutput() in between (dos only) */
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/kernel.h>
#ifndef DOSONLY
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#endif
struct Library *MlibBase; int Do(int what, int n, const char *t);
#ifndef DOSONLY
#include <pthread.h>
static int tfd, tr; static void *call(void *t) { tr = Do('w', tfd, t); return NULL; }
#endif
#define OUT(...) do { Printf((STRPTR)__VA_ARGS__); Flush(Output()); } while (0)
static char line[80]; static char *text(const char *name, const char *what) { char *p = line; while (*name) *p++ = *name++; *p++ = ':'; *p++ = ' '; while (*what) *p++ = *what++; *p++ = '\n'; *p = 0; return line; }
#ifdef DOSONLY
struct DosLibrary *DOSBase; struct ExecBase *SysBase;
int run(int argc, char **argv)
#else
int main(int argc, char **argv)
#endif
{
    char *n = argv[1], *s; IPTR r; BPTR ces;
    if (!(MlibBase = OpenLibrary("mlib.library", 0))) { OUT("NO LIBRARY\n"); return 20; }
#ifdef DOSONLY
    { struct Process *me = (struct Process *)FindTask(NULL); ces = me->pr_CES; me->pr_CES = Output(); }     /* the Shell gives the console: to see it in the file */
#else
    dup2(1, 2);
#endif
    for (s = argv[2]; *s; s++) switch (*s) {
        case 's': r = Do('s', 0, text(n, "library's stderr")); OUT("  s %ld\n", r); break;
        case 'p': r = Do('p', 0, text(n, "library's stdout")); OUT("  p %ld\n", r); break;
        case 't': r = Do('t', 0, text(n, "library's thread, stderr")); OUT("  t %ld (nothing before this line)\n", r); break;
        case 'i': r = Do('i', 0, 0); OUT("  i %ld\n", r); break;
        case 'o': r = Do('o', 0, "T:mlib.log"); OUT("  o number %ld\n", r); break;
        case 'x': r = Do('x', 0, "Echo from system() in the library"); OUT("  x %ld\n", r); break;
        case 'a': r = Do('a', 0, 0); OUT("  a abort() CAME BACK, %ld\n", r); break;
        case 'l': r = Do('l', 0, text(n, "log")); OUT("  l %ld\n", r); break;
        case 'u': r = Do('u', 0, 0); OUT("  u library hex %lx\n", r); break;
#ifdef DOSONLY
        case 'O': { BPTR f = Open("T:muse.sel", MODE_NEWFILE), o = SelectOutput(f); r = Do('p', 0, text(n, "into the selected output")); SelectOutput(o); Close(f); OUT("  O %ld\n", r); r = Do('p', 0, text(n, "again to the first output")); break; }
#else
        case 'U': umask(077); r = Do('u', 0, 0); OUT("  U client octal 77, library hex %lx\n", r); break;
        case 'f': { char b[80]; int fd, k; strcpy(b, "T:"); strcat(b, n); fd = open(b, O_CREAT | O_RDWR | O_TRUNC, 0666); r = Do('w', fd, text(n, "client's file")); lseek(fd, 0, SEEK_SET); k = read(fd, b, 79); b[k > 0 ? k - 1 : 0] = 0; OUT("  f number %ld wrote %ld, read back '%s'\n", (IPTR)fd, r, (IPTR)b); if (Do('c', fd, 0) || write(fd, "x", 1) != -1) OUT("  f NOT CLOSED\n"); break; }
        case 'g': { unsigned char b[80]; int fd = open("T:muse.gz", O_CREAT | O_RDWR | O_TRUNC, 0666), k; r = Do('g', fd, text(n, "packed")); lseek(fd, 0, SEEK_SET); k = read(fd, b, 80); OUT("  g z1 took %ld, the client's file has %ld bytes, %lx %lx\n", r, (IPTR)k, (IPTR)b[0], (IPTR)b[1]); close(fd); break; }
        case 'T': { char b[80]; pthread_t t; int k; tfd = open("T:muse.t", O_CREAT | O_RDWR | O_TRUNC, 0666); pthread_create(&t, NULL, call, text(n, "from a thread")); pthread_join(t, NULL); lseek(tfd, 0, SEEK_SET); k = read(tfd, b, 79); b[k > 0 ? k - 1 : 0] = 0; OUT("  T a thread of the client let it write %ld, read back '%s'\n", (IPTR)tr, (IPTR)b); close(tfd); break; }
        case 'D': { int fd = open("T:muse.d", O_CREAT | O_RDWR | O_TRUNC, 0666); r = Do('n', 0, 0); errno = 0; { int g = dup2(fd, r); OUT("  D library has %ld, dup2() on it gives %ld, errno %ld\n", r, (IPTR)g, (IPTR)errno); } close(fd); break; }
#endif
        case 'k': r = Do('k', 1, ""); OUT("  k the library keeps a copy of my output, number %ld\n", r); break;
        case 'R': { long h; ULONG cpus = 0; int k, bad = 0, both = 0, first = Do('h', 1, (char *)&h); APTR KernelBase = OpenResource("kernel.resource"); for (k = 0; k < 20000; k++) { both = Do('h', 1, (char *)&h); if (h != (long)Output()) bad++; cpus |= 1UL << KrnGetCPUNumber(); if (k % 2000 == 1999) Delay(1); } OUT("  R 20000 calls: %ld times not my output; two in the library at once %ld times meanwhile; CPUs %lx\n", (IPTR)bad, (IPTR)(both - first), (IPTR)cpus); break; }
        case 'L': { BPTR f = Open("T:mlib.log", MODE_OLDFILE); char b[60]; OUT("  L log:\n"); if (!f) OUT("    NOT OPENED\n"); while (f && FGets(f, b, 60)) OUT("    %s", (IPTR)b); if (f) Close(f); break; }
    }
#ifdef DOSONLY
    ((struct Process *)FindTask(NULL))->pr_CES = ces;
#endif
    CloseLibrary(MlibBase); return 0;
}
#ifdef DOSONLY
/* a start of its own: no C library */
__startup AROS_PROCH(start, argstr, argsize, sysbase)
{
    AROS_PROCFUNC_INIT
    static char a[100]; char *v[3]; int i = 0, k = 1; SysBase = sysbase; DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0);
    while (argstr[i] && argstr[i] != '\n' && i < 99) { a[i] = argstr[i]; i++; } a[i] = 0; v[1] = a; for (i = 0; a[i]; i++) if (a[i] == ' ') { a[i] = 0; if (k == 1 && a[i + 1]) { v[2] = a + i + 1; k = 2; } }
    i = k == 2 ? run(3, v) : 20; CloseLibrary((struct Library *)DOSBase); return i;
    AROS_PROCFUNC_EXIT
}
#endif
