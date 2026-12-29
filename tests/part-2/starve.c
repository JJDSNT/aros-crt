/* Original project material, MIT licence. Memory fails while a program starts. usage: starve [+N] NAME ARG     +N: begin with N, for there are N at which the guest traps
 *   starve =N NAME ARG: only the N-th fails, and nothing was run or opened in this task before: to be started by Run, for a process that is new
 *   For n = 0, 1, 2, ... the n-th request of the program fails, that one only; then the n-th and all after it, until 2 in a row are not reached. AllocMem(), AllocVec(), CreatePool() and AllocPooled() are counted, of this task only.
 *   For each n: how many bases of iffparse, stdc, stdcio and posixc stay open. The lines of two programs, one that ends and one that leaves, are compared outside */
#include "probe.h"
#include <aros/libcall.h>
static APTR old[4]; static const int lvo[4] = { 33, 114, 116, 118 }; static struct Task *poor; static LONG count, at; static int all, hit, inside;
static int fails(void) { LONG c; if (FindTask(NULL) != poor || inside) return 0; c = count++; if (c == at || all && c > at) { hit = 1; return 1; } return 0; }
#define THROUGH(call) APTR r; if (fails()) return NULL; if (FindTask(NULL) == poor) inside++; r = call; if (FindTask(NULL) == poor) inside--; return r
AROS_LH2(APTR, a_mem, AROS_LHA(IPTR, s, D0), AROS_LHA(ULONG, f, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT THROUGH(AROS_CALL2(APTR, old[0], AROS_LCA(IPTR, s, D0), AROS_LCA(ULONG, f, D1), struct ExecBase *, SysBase)); AROS_LIBFUNC_EXIT }
AROS_LH2(APTR, a_vec, AROS_LHA(IPTR, s, D0), AROS_LHA(ULONG, f, D1), struct ExecBase *, SysBase, 114, Exec)
{ AROS_LIBFUNC_INIT THROUGH(AROS_CALL2(APTR, old[1], AROS_LCA(IPTR, s, D0), AROS_LCA(ULONG, f, D1), struct ExecBase *, SysBase)); AROS_LIBFUNC_EXIT }
AROS_LH3(APTR, a_pool, AROS_LHA(ULONG, f, D0), AROS_LHA(IPTR, p, D1), AROS_LHA(IPTR, t, D2), struct ExecBase *, SysBase, 116, Exec)
{ AROS_LIBFUNC_INIT THROUGH(AROS_CALL3(APTR, old[2], AROS_LCA(ULONG, f, D0), AROS_LCA(IPTR, p, D1), AROS_LCA(IPTR, t, D2), struct ExecBase *, SysBase)); AROS_LIBFUNC_EXIT }
AROS_LH2(APTR, a_pooled, AROS_LHA(APTR, p, A0), AROS_LHA(IPTR, s, D0), struct ExecBase *, SysBase, 118, Exec)
{ AROS_LIBFUNC_INIT THROUGH(AROS_CALL2(APTR, old[3], AROS_LCA(APTR, p, A0), AROS_LCA(IPTR, s, D0), struct ExecBase *, SysBase)); AROS_LIBFUNC_EXIT }
static const char *const lib[4] = { "iffparse.library", "stdc.library", "stdcio.library", "posixc.library" };
static int open_(const char *n) { struct Library *l; int c; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); c = l ? l->lib_OpenCnt : 0; Permit(); return c; }
static LONG run(char *args, ULONG length)
{
    static char name[40] = "C:"; APTR new_[4] = { AROS_SLIB_ENTRY(a_mem, Exec, 33), AROS_SLIB_ENTRY(a_vec, Exec, 114), AROS_SLIB_ENTRY(a_pool, Exec, 116), AROS_SLIB_ENTRY(a_pooled, Exec, 118) };
    BPTR seg; int i, k, n, was[4], missed, first = 0, fresh = 0; struct Library *keep[4]; char *a; LONG rc;
    if (args[0] == '+' || (fresh = args[0] == '=')) { for (args++; *args > ' '; args++) first = first * 10 + *args - '0'; args++; }
    for (i = 0; args[i] > ' '; i++) name[2 + i] = args[i]; while (args[i] == ' ') i++; a = args + i; for (n = 0; a[n]; n++);
    if (!(seg = LoadSeg(name))) return 20; if (!fresh) { for (i = 0; i < 4; i++) keep[i] = OpenLibrary(lib[i], 0); RunCommand(seg, 65536, "end\n", 4); RunCommand(seg, 65536, "end\n", 4); }
    for (all = 0; all < 2 - fresh; all++) for (at = first, missed = 0; missed < 2 && at < 200 && !(fresh && at > first); at++) {
        for (i = 0; i < 4; i++) was[i] = open_(lib[i]); count = 0; hit = 0; inside = 0;
        Forbid(); for (i = 0; i < 4; i++) old[i] = SetFunction((struct Library *)SysBase, -lvo[i] * LIB_VECTSIZE, new_[i]); Permit();
        poor = FindTask(NULL); rc = RunCommand(seg, 65536, a, n); poor = NULL;
        Forbid(); for (i = 0; i < 4; i++) SetFunction((struct Library *)SysBase, -lvo[i] * LIB_VECTSIZE, old[i]); Permit();
        if (!hit) { missed++; continue; }
        say(S("%s %id: stays iffparse %id stdc %id stdcio %id posixc %id\n"), S(all ? "from" : "only"), (IPTR)at, (IPTR)(open_(lib[0]) - was[0]), (IPTR)(open_(lib[1]) - was[1]), (IPTR)(open_(lib[2]) - was[2]), (IPTR)(open_(lib[3]) - was[3])); }
    say(S("done\n")); UnLoadSeg(seg); return 0;
}
