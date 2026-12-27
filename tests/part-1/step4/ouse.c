/* Client of own.library, without a C library. MIT licence.
 *   ouse exit      opens it and leaves by Exit(), without closing
 *   ouse bases     how many bases were made since it was loaded, how many are there
 *   ouse keep      what works today and has to go on working: one run has one base; it comes back after a nested command
 *   ouse thread    in whose name a thread of the library runs */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <dos/dos.h>
#include <dos/dostags.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
struct Library *OwnBase; void *OBase(void); int OMade(void); int OLive(void); void *OOwner(void); int OThread(void **);
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, SysBase, A6))
{
    AROS_USERFUNC_INIT
    struct DosLibrary *DOSBase; char c = args[0]; LONG rc = 0; APTR TaskResBase = OpenResource("task.resource"); struct TaskContext *x;
#define say(...) do { IPTR v[] = { __VA_ARGS__, 0 }; VPrintf((CONST_STRPTR)v[0], (void *)(v + 1)); Flush(Output()); } while (0)
#define check(t, ok) do { int o = (ok); if (!o) rc = 10; say((IPTR)"%s %s\n", (IPTR)(o ? "ok" : "NOT"), (IPTR)t); } while (0)
    if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0))) return 20;
    if (!(OwnBase = OpenLibrary("own.library", 0))) { say((IPTR)"no own.library\n"); return 20; }
    if (c == 'e') { say((IPTR)"base %lx\n", (IPTR)OwnBase); Exit(0); }
    if (c == 'c') { CloseLibrary(OwnBase); return 0; }
    if (c == 'b') say((IPTR)"%ld made, %ld there, this one included\n", OMade(), OLive());
    if (c == 'k') {
        struct Library *first = OwnBase, *l = OpenLibrary("own.library", 0); int m = OMade(); BPTR s;
        check("K1 opened twice in one run: one base", l == first); if (l) CloseLibrary(l);
        s = LoadSeg("C:ouse"); check("K2 a command inside, that opens and closes it, runs", s && !RunCommand(s, 65536, "close\n", 6)); if (s) UnLoadSeg(s);
        l = OpenLibrary("own.library", 0); check("K2 afterwards the outer one has its base again", l == first && OLive() == 1); if (l) CloseLibrary(l);
        check("K3 the command had a base of its own", OMade() == m + 1); }
    if (c == 't') {
        void *seen = NULL; int ran = OThread(&seen); x = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(FALSE) : NULL;
        check("P8 the thread ran", ran); check("P8 the library is an owner, and not this run", OOwner() && x && OOwner() != x->tcx_Owner);
        check("P8 its thread runs in the name of the library", seen && seen == OOwner()); }
    CloseLibrary(OwnBase); CloseLibrary((struct Library *)DOSBase); return rc;
    AROS_USERFUNC_EXIT
}
