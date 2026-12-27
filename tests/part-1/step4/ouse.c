/* Client of own.library, without a C library. MIT licence.
 *   ouse exit      opens it and leaves by Exit(), without closing
 *   ouse bases     how many bases were made since it was loaded, how many are there
 *   ouse keep      what works today and has to go on working: one run has one base; it comes back after a nested command
 *   ouse thread    in whose name a thread of the library runs
 *   ouse hand      a process made by hand: opens it itself; is given our base and closes it for us
 *   ouse late      does not close it: a client closes it when the run ends. "bases" afterwards must not count it
 *   ouse flush     is it unloaded when nobody has it open */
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
static void helper(void); static void late(struct OwnerClient *, ULONG, ULONG);
static struct ExecBase *Sys; static struct Task *parent; static struct Library *volatile theirs, *given; static struct OwnerClient closer;
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, SysBase, A6))
{
    AROS_USERFUNC_INIT
    struct DosLibrary *DOSBase; char c = args[0]; LONG rc = 0; APTR TaskResBase = OpenResource("task.resource"); struct TaskContext *x;
#define say(...) do { IPTR v[] = { __VA_ARGS__, 0 }; VPrintf((CONST_STRPTR)v[0], (void *)(v + 1)); Flush(Output()); } while (0)
#define check(t, ok) do { int o = (ok); if (!o) rc = 10; say((IPTR)"%s %s\n", (IPTR)(o ? "ok" : "NOT"), (IPTR)t); } while (0)
    if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0))) return 20;
    Sys = SysBase;
    if (c == 'f') {
        struct Node *n; Forbid(); n = FindName(&SysBase->LibList, "own.library"); if (n) RemLibrary((struct Library *)n); n = FindName(&SysBase->LibList, "own.library"); Permit();
        check("F it is unloaded when nobody has it open", !n); return rc; }
    if (!(OwnBase = OpenLibrary("own.library", 0))) { say((IPTR)"no own.library\n"); return 20; }
    if (c == 'e') { say((IPTR)"base %ix, %id made, %id there; run ends at %ix\n", (IPTR)OwnBase, OMade(), OLive(), (IPTR)((struct Process *)FindTask(NULL))->pr_ReturnAddr); Exit(0); }
    if (c == 'c') { CloseLibrary(OwnBase); return 0; }
    if (c == 'b') say((IPTR)"base %ix: %id made, %id there, this one included; run ends at %ix\n", (IPTR)OwnBase, OMade(), OLive(), (IPTR)((struct Process *)FindTask(NULL))->pr_ReturnAddr);
    if (c == 'k') {
        struct Library *first = OwnBase, *l = OpenLibrary("own.library", 0); int m = OMade(), n = OLive(); BPTR s;
        check("K1 opened twice in one run: one base", l == first); if (l) CloseLibrary(l);
        s = LoadSeg("C:ouse"); check("K2 a command inside, that opens and closes it, runs", s && !RunCommand(s, 65536, "close\n", 6)); if (s) UnLoadSeg(s);
        l = OpenLibrary("own.library", 0); check("K2 afterwards the outer one has its base again", l == first && OLive() == n); if (l) CloseLibrary(l);
        say((IPTR)"   first %ix, now %ix, %id there\n", (IPTR)first, (IPTR)l, OLive());
        check("K3 the command had a base of its own", OMade() == m + 1); }
    if (c == 'h') {
        int n = OLive(); struct Library *again; parent = FindTask(NULL); given = OwnBase;
        if (!CreateNewProcTags(NP_Entry, (IPTR)helper, NP_Name, (IPTR)"ouse helper", TAG_DONE)) return 20;
        Wait(SIGBREAKF_CTRL_E);
        check("H1 another process that opens it has a base of its own", theirs && theirs != OwnBase);
        /* ours is gone now: nothing may be called through it */
        OwnBase = again = OpenLibrary("own.library", 0); check("H2 we get a good one again", again && OBase() == again);
        check("H3 it closed its own, and ours for us", again && OLive() == n);
        if (again) CloseLibrary(again); CloseLibrary((struct Library *)DOSBase); return rc; }
    if (c == 'l' && !TASKRES_HASOWNERS(TaskResBase)) { say((IPTR)"no owners here\n"); CloseLibrary(OwnBase); return 5; }
    if (c == 'l') {
        x = CurrentTaskContext(TRUE); closer.oc_Key = &closer; closer.oc_Function = late; closer.oc_Flags = OCF_ENDONLY;
        check("L1 entered", x && AddOwnerClient(x->tcx_Owner, &closer)); given = OwnBase; return rc; }
    if (c == 't') {
        void *seen = NULL; int ran = OThread(&seen); x = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(FALSE) : NULL;
        check("P8 the thread ran", ran); check("P8 the library is an owner, and not this run", OOwner() && x && OOwner() != x->tcx_Owner);
        check("P8 its thread runs in the name of the library", seen && seen == OOwner()); }
    CloseLibrary(OwnBase); CloseLibrary((struct Library *)DOSBase); return rc;
    AROS_USERFUNC_EXIT
}
/* Under Forbid() at the end: our code must not go before this process has */
static void helper(void)
{
    struct ExecBase *SysBase = Sys; struct Library *l = OpenLibrary("own.library", 0);
    theirs = l; if (l) CloseLibrary(l);
    CloseLibrary(given);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static void late(struct OwnerClient *client, ULONG phase, ULONG how) { struct ExecBase *SysBase = Sys; if (phase == OCP_END) CloseLibrary(given); }
