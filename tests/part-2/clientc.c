/* Original project material, MIT licence. A client for clients.c. usage: clientc LIBRARY|none     It opens the library, uses it if it is one of our test libraries, and waits */
#include <proto/exec.h>
#include <proto/dos.h>
#include "clients.h"
#define S(x) ((CONST_STRPTR)(x))
#ifdef BARE
#include <aros/asmcall.h>
#define USE(l, name) 0
#define DONE(l)
#else
#include <proto/qone.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
struct Library *QLibBase;
static void *block, *mine; static int fd;
/* a line to the client's own file, and a block from the library that he gives back at the end */
static int USE(struct Library *l, const char *name)
{
    if (!(mine = malloc(100)) || (fd = open("NIL:", O_WRONLY)) < 0) return 1;
    if (!l || name[0] != 'q') return 0;
    QLibBase = l; return QFdWrite(fd, "x") != 2 || !(block = QAlloc(100));
}
static void DONE(struct Library *l) { if (block) free(block); free(mine); close(fd); }
#endif
static int work(struct ExecBase *SysBase, struct DosLibrary *DOSBase, const char *name)
{
    struct meet *m; struct Library *l = NULL; int none = name[0] == 'n' && name[1] == 'o', bad;
    Forbid(); m = (struct meet *)FindSemaphore((STRPTR)MEET); Permit(); if (!m) return 20;
    bad = !none && !(l = OpenLibrary(S(name), 0)); bad |= USE(l, name);
    Forbid(); m->failed += bad; m->here++; Permit();
    while (!m->go) Delay(3);
    DONE(l); if (l) CloseLibrary(l);
    Forbid(); m->gone++; Permit(); return 0;
}
#ifdef BARE
__startup AROS_PROCH(Start, argstr, argsize, SysBase)
{
    AROS_PROCFUNC_INIT
    struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary(S("dos.library"), 0); char name[64]; int i, r;
    for (i = 0; i < 63 && i < argsize && argstr[i] && argstr[i] != '\n' && argstr[i] != ' '; i++) name[i] = argstr[i];
    name[i] = 0; r = work(SysBase, DOSBase, name); CloseLibrary((struct Library *)DOSBase); return r;
    AROS_PROCFUNC_EXIT
}
#else
int main(int argc, char **argv) { return argc > 1 ? work(SysBase, DOSBase, argv[1]) : 20; }
#endif
