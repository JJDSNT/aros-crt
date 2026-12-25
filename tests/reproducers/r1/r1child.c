/* Original project material, MIT licence.
 *
 * An ordinary C program, started by r1driver. At its start it must have the
 * default umask; at every later point its own C library state: reopening
 * posixc.library gives its own base, errno and umask are as it
 * left them. Reports by dos.library only.
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/keyprobe.h>
#include <exec/execbase.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <libraries/posixc.h>

#define S(x) ((CONST_STRPTR)(x))
#define SAY(...) do { Printf(__VA_ARGS__); Flush(Output()); } while (0)
struct Library *KeyProbeBase;
static const char *role, *library;
static struct PosixCBase *mine;
static int *my_errno;
static mode_t mask = 022;
static void * volatile heap;

static void check(const char *when)
{
    struct Library *again = OpenLibrary(S("posixc.library"), 0);
    struct PosixCBase *now = __aros_getbase_PosixCBase();
    mode_t m = umask(0);
    void *p = malloc(64);
    umask(m);
    if (again) CloseLibrary(again);
    SAY("  %s/%s: base %p %s, reopened %p %s, errno %s, umask %s, malloc %s\n", (IPTR)role, (IPTR)when,
        (IPTR)now, (IPTR)(!mine || now == mine ? "ok" : "CHANGED"), (IPTR)again, (IPTR)(again == (struct Library *)now ? "ok" : "ANOTHER"),
        (IPTR)(!my_errno || my_errno == &errno ? "ok" : "MOVED"), (IPTR)(m == mask ? "ok" : "WRONG"),
        (IPTR)(p ? "ok" : "NO MEMORY"));
    free(p);
    mine = now; my_errno = &errno;
}

static void hold(void)
{
    struct Library *l = NULL;
    mask = 077; umask(mask);
    if (strcmp(library, "none") && (l = OpenLibrary(S(library), 0))) CloseLibrary(l);
}

static void expunge(void)
{
    struct Library *l;
    void *block[64];
    int i;
    Forbid();
    if ((l = (struct Library *)FindName(&SysBase->LibList, S(library))) && !l->lib_OpenCnt) RemLibrary(l);
    Permit();
    for (i = 0; i < 64; i++) if ((block[i] = AllocMem(512 + 64 * i, MEMF_ANY))) memset(block[i], 0xff, 512 + 64 * i);
    for (i = 0; i < 64; i++) if (block[i]) FreeMem(block[i], 512 + 64 * i);
}

static void nested(const char *what)
{
    char line[96];
    BPTR code = LoadSeg(S("C:r1child"));
    snprintf(line, sizeof line, "%s %s\n", what, library);
    RunCommand(code, 65536, (STRPTR)line, strlen(line));
    UnLoadSeg(code);
}

static void leak(void) { if ((heap = malloc(1 << 20))) memset((void *)heap, 1, 1 << 20); }

int main(int argc, char **argv)
{
    role = argc > 1 ? argv[1] : "plain"; library = argc > 2 ? argv[2] : "none";
    if (!strncmp(role, "key", 3)) {
        IPTR old;
        if (!(KeyProbeBase = OpenLibrary(S("keyprobe.library"), 0))) return 20;
        old = (IPTR)KeyGet(); KeySet((APTR)0x5555);
        if (role[3] == 0) SAY("  key: this program's first value is %p, after storing 5555: %p\n", (APTR)old, KeyGet());
        CloseLibrary(KeyProbeBase);
        return 0;
    }
    if (strstr(role, "leak")) {
        leak();
        if (!strcmp(role, "holdleak")) hold();
        if (!strcmp(role, "nestleak")) { nested("leak"); leak(); }
        return 0;
    }
    if (!strcmp(role, "exitquiet")) Exit(0);
    if (!strcmp(role, "errno")) { errno = 0x12345678; return 0; }
    check("start");
    if (!strcmp(role, "exitonly")) { mask = 077; umask(mask); SAY("  exitonly: leaves by Exit()\n"); Exit(5); }
    else if (!strcmp(role, "unclosed")) { mask = 077; umask(mask); OpenLibrary(S("posixc.library"), 0); }
    else if (!strcmp(role, "hold")) hold();
    else if (!strcmp(role, "exit")) { hold(); SAY("  exit: leaves by Exit()\n"); Exit(5); }
    else if (!strcmp(role, "flush")) { expunge(); check("after the expunge"); }
    else if (!strcmp(role, "parent")) { mask = 027; umask(mask); nested("plain"); check("after the nested program"); }
    else if (!strcmp(role, "middle")) { mask = 027; umask(mask); nested("hold"); check("after the nested program"); }
    else if (!strcmp(role, "outer")) { mask = 07; umask(mask); nested("middle"); check("after the nested programs"); }
    else if (!strcmp(role, "outerflush")) { mask = 07; umask(mask); nested("flush"); check("after the nested expunge"); nested("plain"); check("after another"); }
    check("end");
    return 0;
}
