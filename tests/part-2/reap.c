/* Original project material, MIT licence. Can a program that was removed by RemTask() be given back what its startup code had put on record?
 * usage: reap [-!+]HOW [ROUNDS]     runs C:removed HOW as a process, removes it under Forbid(), and looks at what stays
 *   (none) a process of ours then does what the startup code of the dead one had said (tp_Left).   -HOW: nobody does, as in AROS
 *   !HOW   we unload the code as soon as RemTask() is back, as who loaded it may; what was said is done afterwards.   +HOW: UnLoadSeg() does it first if there is something to do in that code
 * Nothing in AROS is changed for this. The hook TNA_REMOVED only copies what is on record: one CPU, under Forbid(), so the dead one stands still. What is said is done by a new process, once for each program, the innermost first:
 * it stands in for the dead one (its record in dos.library is a new one, tp_HasLeft), and never under Forbid() */
#include "probe.h"
#include <utility/hooks.h>
#include <proto/task.h>
#include <resources/task.h>
#include "reap.h"
APTR TaskResBase; static const char *const lib[3] = { "stdc.library", "stdcio.library", "posixc.library" };
static int open_(const char *n) { struct Library *l; int c; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); c = l ? l->lib_OpenCnt : 0; Permit(); return c; }
static struct Shared shared; static struct TaskProgram *mine; static VOID (*volatile left[8])(struct ExecBase *); static volatile int lefts, next; static int hung, none; static struct Task *volatile watched;
AROS_UFH3S(IPTR, hears, AROS_UFHA(struct Hook *, hook, A0), AROS_UFHA(struct Task *, task, A2), AROS_UFHA(struct TaskNotifyMsg *, msg, A1))
{
    AROS_USERFUNC_INIT
    struct MinNode *n = (struct MinNode *)mine;
    if (msg->tnm_Action == TNA_REMOVED && task == watched) {
        watched = NULL; while (n->mln_Pred->mln_Pred) n = n->mln_Pred;
        for (; n->mln_Succ; n = n->mln_Succ) { struct TaskProgram *p = (struct TaskProgram *)n; if (p->tp_Task == task && p->tp_Left && lefts < 8) left[lefts++] = p->tp_Left; } }
    return 0;
    AROS_USERFUNC_EXIT
}
AROS_UFH3S(LONG, standsin, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, S, A6))
{ AROS_USERFUNC_INIT CurrentTaskProgram()->tp_HasLeft = TRUE; left[next](S); return 0; AROS_USERFUNC_EXIT }
static void over(LONG rc, IPTR data) { Signal(shared.remover, SIGBREAKF_CTRL_F); }
static void recover(void)
{
    int t;
    for (next = 0; next < lefts; next++) {
        SetSignal(0, SIGBREAKF_CTRL_F); if (!CreateNewProcTags(NP_Entry, (IPTR)standsin, NP_Name, (IPTR)"stands in", NP_StackSize, 65536, NP_ExitCode, (IPTR)over, TAG_DONE)) { none++; continue; }
        for (t = 0; t < 150 && !(SetSignal(0, 0) & SIGBREAKF_CTRL_F); t++) Delay(1); if (t == 150) { hung++; break; } }
    lefts = 0;
}
static APTR oldunload;
AROS_LH1(BOOL, unloads, AROS_LHA(BPTR, seg, D1), struct DosLibrary *, DOSBase, 26, Dos)
{
    AROS_LIBFUNC_INIT
    if (lefts && FindTask(NULL) == shared.remover) recover();
    return AROS_CALL1(BOOL, oldunload, AROS_LCA(BPTR, seg, D1), struct DosLibrary *, DOSBase);
    AROS_LIBFUNC_EXIT
}
/* memory that is free is overwritten, large pieces first */
static void churn(void) { static APTR a[400]; static ULONG z[400]; int i, k; for (i = 0; i < 400; i++) { z[i] = i < 60 ? 100000 : i < 200 ? 9000 : 200 + i * 8; if ((a[i] = AllocMem(z[i], MEMF_ANY))) for (k = 0; k < z[i]; k++) ((UBYTE *)a[i])[k] = 0xEE; } for (i = 0; i < 400; i++) if (a[i]) FreeMem(a[i], z[i]); }
static LONG run(char *args, ULONG length)
{
    static struct Hook hook; char kind = 0, how[20], a[60], b[80]; int i, r, rounds = 0, was[3], mark = 0, done = 0, bad = 0; IPTR mem = 0, v[2]; struct Library *keep[3]; BPTR seg = BNULL, f; LONG got;
    if (*args == '-' || *args == '!' || *args == '+') kind = *args++; for (i = 0; args[i] > ' ' && i < 19; i++) how[i] = args[i]; how[i] = 0; args += i; while (*args == ' ') args++; while (*args >= '0' && *args <= '9') rounds = rounds * 10 + *args++ - '0'; if (!rounds) rounds = 1;
    if (!(TaskResBase = OpenResource("task.resource")) || !TASKRES_HASPROGRAMS(TaskResBase)) return 20; mine = CurrentTaskProgram(); shared.remover = FindTask(NULL);
    for (i = 0; i < 3; i++) keep[i] = OpenLibrary(lib[i], 0); DeleteFile("T:thread.txt"); DeleteFile("T:open.tmp");
    hook.h_Entry = (HOOKFUNC)hears; AddTaskNotifyHook(&hook); if (kind == '+') { Forbid(); oldunload = SetFunction((struct Library *)DOSBase, -26 * LIB_VECTSIZE, AROS_SLIB_ENTRY(unloads, Dos, 26)); Permit(); }
    for (r = -1; r < rounds && !hung; r++) {     /* the first one is not counted */
        if (r == 0) { for (i = 0; i < 3; i++) was[i] = open_(lib[i]); mem = AvailMem(MEMF_ANY); }
        if ((kind == '!' || kind == '+' || !seg) && !(seg = LoadSeg("C:removed"))) return 20;
        v[0] = (IPTR)how; v[1] = (IPTR)&shared; { static const char fmt[] = "%s 0x%lx\n"; char *w = a, *h = how; IPTR x = v[1]; int k; while (*h) *w++ = *h++; *w++ = ' '; *w++ = '0'; *w++ = 'x'; for (k = 60; k >= 0; k -= 4) *w++ = "0123456789abcdef"[(x >> k) & 15]; *w++ = '\n'; *w = 0; }
        SetSignal(0, SIGBREAKF_CTRL_E); shared.victim = NULL; shared.given = NULL;
        if (!CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, FALSE, NP_StackSize, 65536, NP_Name, (IPTR)"removed", NP_Arguments, (IPTR)a, NP_Cli, TRUE, TAG_DONE)) { say(S("no process\n")); break; }
        Wait(SIGBREAKF_CTRL_E); watched = shared.victim;
        if (how[0] == 's') Delay(10);
        else { Delay(1 + (r & 3)); { volatile int k; for (k = 0; k < ((r * 7919) & 0xFFFFF); k++); } Forbid(); RemTask((struct Task *)shared.victim); Permit(); }
        done += lefts; if (kind == '-') lefts = 0;
        if (kind == '!' || kind == '+') UnLoadSeg(seg);
        if (kind == '!') churn();
        recover();
        if (shared.given) churn();
        if (shared.given) for (i = 0; i < 100000; i++) if (shared.given[i] != 7) { bad++; break; }
        if (how[0] == 't') Delay(150); if (hung) break; }
    say(S("%s %s: rounds %id, on record %id, no process %id"), S(hung ? "NOT hangs" : "    ended"), S(how), (IPTR)(r < 0 ? 0 : r), (IPTR)done, (IPTR)none);
    if (r >= 0) say(S("; bases stay: stdc %id stdcio %id posixc %id; bytes a round %id"), (IPTR)(open_(lib[0]) - was[0]), (IPTR)(open_(lib[1]) - was[1]), (IPTR)(open_(lib[2]) - was[2]), (IPTR)(mem - AvailMem(MEMF_ANY)) / (r ? r : 1));
    if (how[0] == 'g') say(S("; given memory changed %id"), (IPTR)bad); if (how[0] == 'w' || how[0] == 'd') say(S("; its file %s"), S(DeleteFile("T:open.tmp") ? "is closed" : "is still open"));
    if (how[0] == 't') { got = 0; if ((f = Open("T:thread.txt", MODE_OLDFILE))) { got = Read(f, b, 79); Close(f); } b[got > 0 ? got : 0] = 0; say(S("; %s"), S(got > 0 ? b : "NOT the thread did not come to its end")); }
    say(S("\n")); if (kind == '+') { Forbid(); SetFunction((struct Library *)DOSBase, -26 * LIB_VECTSIZE, oldunload); Permit(); } RemTaskNotifyHook(&hook); return 0;
}
