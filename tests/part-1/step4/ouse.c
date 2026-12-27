/* Client of own.library, without a C library. MIT licence.
 *   ouse exit      opens it and leaves by Exit(), without closing
 *   ouse bases     how many bases were made since it was loaded, how many are there
 *   ouse keep      what works today and has to go on working: one run has one base; it comes back after a nested command
 *   ouse thread    in whose name a thread of the library runs
 *   ouse hand      a process made by hand: opens it itself; is given our base and closes it for us
 *   ouse late      does not close it: a client closes it when the run ends. "bases" afterwards must not count it
 *   ouse open      S2: own.library opens z1.library now, in our call, and keeps it. We end
 *   ouse use       another run calls own.library, which uses it: memory (1) and a file (2)
 *   ouse memory    own.library is there; each allocation while we open it fails once
 *   ouse work      a thread of the library works for us, then for itself again. The first such run makes it, and ends
 *   ouse again     the same thread works for a second run; then for the first one, which has ended
 *   ouse grow [z|p] what programs leave behind that end by Exit() with own.library [z1, posixc] open: bases and bytes for each. With a control that closes
 *   ouse flush     is it unloaded when nobody has it open */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <dos/dos.h>
#include <dos/dostags.h>
#ifdef __mc68000         /* there nobody promises it in A6 */
#define ENTRY_SYSBASE(a6) (*(struct ExecBase *volatile *)4)
#else
#define ENTRY_SYSBASE(a6) (a6)
#endif
#if defined(__mc68000) && !defined(RAW_EXIT)
/* F71: Exit() on m68k writes A1 to A2 - 168, whatever A2 is. Here it is given a place for that; -DRAW_EXIT: as an ordinary program */
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#else
#define LEAVE() Exit(0)
#endif
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
struct Library *OwnBase; void *OBase(void); int OMade(void); int OLive(void); int OOrphans(void); void *OOwner(void); int OThread(void **); int OLazy(void); int OUse(void); int OWork(int, void **); void OStop(void);
static volatile int race_go, race_bad, race_left;
static void racer(void);
static void helper(void); static void holder(void); static struct Task *volatile helper_task; static void late(struct OwnerClient *, ULONG, ULONG);
static struct ExecBase *Sys; static APTR old_alloc; static struct Task *poor; static int at;
/* only declared here: the first function of this file is the entry */
static AROS_LD2(APTR, no_memory, AROS_LDA(IPTR, n, D0), AROS_LDA(ULONG, r, D1), struct ExecBase *, SysBase, 33, Exec);
 static struct Task *parent; static struct Library *volatile theirs, *given; static struct OwnerClient closer;
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, entry_a6, A6))
{
    AROS_USERFUNC_INIT
    struct ExecBase *SysBase = ENTRY_SYSBASE(entry_a6);
    struct DosLibrary *DOSBase; char c = args[0]; LONG rc = 0; APTR TaskResBase = OpenResource("task.resource"); struct TaskContext *x;
#define say(...) do { IPTR v[] = { __VA_ARGS__, 0 }; VPrintf((CONST_STRPTR)v[0], (void *)(v + 1)); Flush(Output()); } while (0)
#define check(t, ok) do { int o = (ok); if (!o) rc = 10; say((IPTR)"%s %s\n", (IPTR)(o ? "ok" : "NOT"), (IPTR)(t)); } while (0)
    if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0))) return 20;
    Sys = SysBase;
    if (c == 'f') {
        struct Node *n; Forbid(); n = FindName(&SysBase->LibList, "own.library"); if (n) RemLibrary((struct Library *)n); n = FindName(&SysBase->LibList, "own.library"); Permit();
        check("F it is unloaded when nobody has it open", !n); return rc; }
    if (c == 'm') {
        int k, refused = 0, wrong = 0, live = 0, before, lost;
        /* somebody else has it open, so that it is there, and can be asked how many bases there are */
        parent = FindTask(NULL); if (!CreateNewProcTags(NP_Entry, (IPTR)holder, NP_Name, (IPTR)"ouse holder", TAG_DONE)) return 20;
        Wait(SIGBREAKF_CTRL_E); OwnBase = theirs; if (!OwnBase) return 20;
        before = OLive(); lost = OOrphans();
        say((IPTR)"   before: %id bases, %id of them left by runs that have ended\n", before, lost);
        check("M0 no run that has ended left a base behind (F72: due in part 2)", lost == 0);  /* judged by itself. M1 and M2 are about this open only */
        check("M0 the others are ours: the holder's", before - lost == 1);
        for (k = 0; k < 200; k++) {
            struct Library *l; at = k; old_alloc = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(no_memory, Exec, 33)); poor = FindTask(NULL);
            l = OpenLibrary("own.library", 0); poor = NULL; SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old_alloc);
            if (!l) refused++; else { wrong += l == theirs; CloseLibrary(l); }
            live |= OLive() != before || OOrphans() != lost; if (at >= 0) break; }
        say((IPTR)"   %id allocations, %id times refused\n", k, refused);
        check("M1 refused, or a base of our own; none is left over", k > 0 && k < 200 && refused && !wrong && !live);
        OwnBase = OpenLibrary("own.library", 0); check("M2 with memory it opens", OwnBase && OBase() == OwnBase && OLive() == before + 1 && OOrphans() == lost); if (OwnBase) CloseLibrary(OwnBase);
        Signal(helper_task, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E); return rc; }
    if (c == 'r') {         /* race: processes open and close at once, while the one that made them does so too, so that a parent comes and goes */
        int k, n, made; ULONG rounds = 0; made = 0; race_go = race_bad = 0; race_left = 6;
        for (n = 0; n < 6; n++) if (CreateNewProcTags(NP_Entry, (IPTR)racer, NP_Name, (IPTR)"ouse racer", TAG_DONE)) made++; else { Forbid(); race_left--; Permit(); }
        race_go = 1;
        for (k = 0; k < 3000 && race_left; k++) { struct Library *l = OpenLibrary("own.library", 0); if (!l) race_bad++; else CloseLibrary(l); rounds++; }
        while (race_left) Delay(5);
        OwnBase = OpenLibrary("own.library", 0);
        say((IPTR)"   %id processes, 1500 rounds each, %id rounds here, %id wrong\n", made, rounds, race_bad);
        check("T1 each had a good base each time", made == 6 && !race_bad); check("T2 nothing is left open, no orphan", OwnBase && OLive() == 1 && OOrphans() == 0);
        if (OwnBase) CloseLibrary(OwnBase); return rc; }
    if (c == 'g') {
        int p = length > 5 && args[5] == 'p', z = p || (length > 5 && args[5] == 'z'), k, i, n0 = 0, n1 = 0; ULONG m; struct Library *root = NULL, *l; BPTR seg = LoadSeg(z ? "C:zuse" : "C:ouse"), out = Output(), nil = Open("NIL:", MODE_NEWFILE); CONST_STRPTR name = p ? "posixc.library" : z ? "z1.library" : "own.library";
        if (!seg || !nil || !(l = OpenLibrary(name, 0))) return 20;
        Forbid(); root = (struct Library *)FindName(&SysBase->LibList, name); Permit();
        for (k = 0; k < 2; k++) {
            CONST_STRPTR a = p ? (k ? "pexit\n" : "pbases\n") : k ? "exit\n" : z ? "bases\n" : "close\n"; LONG al = 0; while (a[al++] != '\n') ; SelectOutput(nil);
            for (i = 0; i < 21; i++) { if (i == 5) { Delay(10); m = AvailMem(MEMF_ANY); n0 = root->lib_OpenCnt; } RunCommand(seg, 65536, a, al); }
            Delay(10); m -= AvailMem(MEMF_ANY); n1 = root->lib_OpenCnt; SelectOutput(out);
            say((IPTR)"   %s, 16 runs: %id bases and %id bytes more, %id bytes for each\n", (IPTR)(k ? "leaves by Exit()" : "closes"), n1 - n0, (IPTR)(LONG)m, (IPTR)((LONG)m >> 4));
            check(k ? "G2 nothing stays behind of runs that leave by Exit() (F72: due in part 2)" : "G1 nothing stays behind of runs that close", n1 == n0 && !(LONG)m); }
        Close(nil); UnLoadSeg(seg); CloseLibrary(l); return rc; }
    if (!(OwnBase = OpenLibrary("own.library", 0))) { say((IPTR)"no own.library\n"); return 20; }
    if (c == 'e') { say((IPTR)"base %ix, %id made, %id there; run ends at %ix\n", (IPTR)OwnBase, OMade(), OLive(), (IPTR)((struct Process *)FindTask(NULL))->pr_ReturnAddr); LEAVE(); }
    if (c == 'c') { CloseLibrary(OwnBase); return 0; }
    if (c == 'b') say((IPTR)"base %ix: %id made, %id there, this one included; run ends at %ix\n", (IPTR)OwnBase, OMade(), OLive(), (IPTR)((struct Process *)FindTask(NULL))->pr_ReturnAddr);
    if (c == 'k') {
        struct Library *first = OwnBase, *l = OpenLibrary("own.library", 0); int m = OMade(), n = OLive(); BPTR s;
        check("K1 opened twice in one run: one base", l == first); if (l) CloseLibrary(l);
        s = LoadSeg("C:ouse"); check("K2 a command inside, that opens and closes it, runs", s && !RunCommand(s, 65536, "close\n", 6)); if (s) UnLoadSeg(s);
        l = OpenLibrary("own.library", 0); check("K2 afterwards the outer one has its base again", l == first && OLive() == n); if (l) CloseLibrary(l);
        say((IPTR)"   first %ix, now %ix, %id there\n", (IPTR)first, (IPTR)l, OLive());
        check("K3 the command had a base of its own", OMade() == m + 1); }
    if (c == 'w' || c == 'a') {
        void *s[8], *own = OOwner(), *run; int n = OLive(); x = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(TRUE) : NULL; run = x ? x->tcx_Owner : NULL;
        OWork(0, s);
        check("R1 responsible: the library, before the job and after it", own && s[0] == own && s[5] == own);
        check("R2 beneficiary: the run that asks, during the job", run && run != own && s[2] == run);
        check("R3 what it opens during the job is another base than its own", s[3] && s[3] != s[1] && s[3] != OwnBase);
        check("R4 afterwards it finds its own base again", s[1] && s[6] == s[1]);
        check("R5 a thread made during the job belongs to the library, not to the client", own && s[4] == own);
        check("R6 nothing is left open", OLive() == n);
        if (c == 'a') { OWork(1, s); check("R7 the creator has ended: no more work in its name, and the thread lives", own && !s[2] && !s[3] && s[0] == own && s[5] == own && s[6] == s[1]); OStop(); check("R8 nothing is left open", OLive() == n); } }
    if (c == 'o') check("S2 the library opened another one in our call", OLazy());
    if (c == 'u') { int u = OUse(); say((IPTR)"   use %id\n", u); check("S2 what it opened in the call of a run that has ended works", u == 3); }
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
static void holder(void)
{
    struct ExecBase *SysBase = Sys; struct Library *l = OpenLibrary("own.library", 0);
    helper_task = FindTask(NULL); theirs = l; Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F); if (l) CloseLibrary(l);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static AROS_LH2(APTR, no_memory, AROS_LHA(IPTR, n, D0), AROS_LHA(ULONG, r, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    if (poor && FindTask(NULL) == poor && at-- == 0) return NULL;
    return AROS_CALL2(APTR, old_alloc, AROS_LCA(IPTR, n, D0), AROS_LCA(ULONG, r, D1), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
static void racer(void)
{
    struct ExecBase *SysBase = Sys; struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0); int k; while (!race_go) Delay(1); for (k = 0; k < 1500; k++) {
        struct Library *a = OpenLibrary("own.library", 0), *b = OpenLibrary("own.library", 0);      /* twice in one run: one base */
        if (!a || a != b) { Forbid(); race_bad++; Permit(); } if (b) CloseLibrary(b); if (a) CloseLibrary(a); }
    Forbid(); race_left--;
}
