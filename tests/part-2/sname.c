/* Original project material, MIT licence. Several processes that work in ONE name open the same library, and through it posixc, at the same time. usage: sname ROUNDS
 * tlibo.library (tlib.sh) opens a posixc of its own for each opener. Nobody else has posixc open in this name, so the first opening begins what the name has and the last
 * closing ends it. A threaded program can not be used for that: libpthread keeps posixc open itself.
 *   o  all open at once. One sets umask(), the others have to read it: all work in one name
 *   c  one closes while the others open, each time at another distance. Then one of these sets umask(), and they read it
 *   control: the same with a name for each process (the reading has to be wrong always)
 * Reported: the CPUs used, rounds in which all calls overlapped (by one order of events), wrong answers, memory. Needs names: a system without them says so */
#include "probe.h"
#include <proto/kernel.h>
#include <proto/task.h>
#include <resources/task.h>
#define W 3
#define CALL(l, a) ((int)(IPTR)AROS_LC2(void *, f, AROS_LCA(int, a, D0), AROS_LCA(int, 0, D1), struct Library *, l, 5, Tlib))
APTR KernelBase, TaskResBase; static struct Task *boss; static ULONG sig; static IPTR name; static int rounds, apart, smp;
static volatile ULONG cpus, turn[W]; static volatile int next, left, none, wrong[2][W], together[2]; static volatile unsigned order, from[W], to[W];
#ifdef __mc68000__
static unsigned now(void) { unsigned n; Forbid(); n = ++order; Permit(); return n; }
#else
static unsigned now(void) { return __atomic_add_fetch(&order, 1, __ATOMIC_SEQ_CST); }
#endif
static void meet(int me) { int i; ULONG t = ++turn[me], n = 0; for (i = 0; i < W; i++) while ((LONG)(turn[i] - t) < 0) { if (!smp) SetTaskPri(FindTask(NULL), 0); /* lets the others run */ else if (++n > 200000) { Delay(1); n = 0; } } }
static struct Library *enter(int me) { struct Library *l; from[me] = now(); l = OpenLibrary("tlibo.library", 0); to[me] = now(); if (!l) none = 1; return l; }
static void leave(int me, struct Library *l) { from[me] = now(); CloseLibrary(l); to[me] = now(); }
static void seen(int me, int which) { int i, all = 1; if (me) return; for (i = 1; i < W; i++) if ((int)(from[i] - to[0]) > 0 || (int)(from[0] - to[i]) > 0) all = 0; together[which] += all; }
static void actor(void)
{
    int me, r; struct Library *l; volatile int d; IPTR former;
    Forbid(); me = next++; Permit(); former = BeginTaskRun(apart ? 0 : name);
    for (r = 0; r < rounds && !none; r++) {
        ULONG c = 1UL << KrnGetCPUNumber(); Forbid(); cpus |= c; Permit();
        meet(me); l = enter(me); meet(me); seen(me, 0); if (none) break;
        CALL(l, 'U'); meet(me); if (me == 0) CALL(l, 'u'); meet(me); for (d = 1; d < W; d++) { if (me == d && CALL(l, 'V') != 027) wrong[0][me]++; meet(me); }    /* one by one: to read umask() is to write it */
        if (me) CloseLibrary(l); meet(me);                      /* now only 0 has it */
        for (d = 0; d < ((r * 37 + me * 11) % 60) * 8; d++);
        if (me) l = enter(me); else leave(me, l); meet(me); seen(me, 1); if (none) break;
        if (me) CALL(l, 'U'); meet(me); if (me == 1) CALL(l, 'u'); meet(me); if (me > 1 && CALL(l, 'V') != 027) wrong[1][me]++; meet(me);
        if (me) CloseLibrary(l); meet(me);
    }
    BeginTaskRun(former); Forbid(); if (++left == W) Signal(boss, sig);
}
static LONG run(char *args, ULONG length)
{
    LONG n = 0; int i; ULONG a; struct Library *l; BYTE b = AllocSignal(-1);
    TaskResBase = OpenResource("task.resource"); KernelBase = OpenResource("kernel.resource"); boss = FindTask(NULL); sig = 1UL << b;
    if (!TASKRES_HASRUNS(TaskResBase)) { say(S("    no names on this system\n")); return 0; }
    StrToLong(args, &n); rounds = n ? n : 200; if (!(l = OpenLibrary("tlibo.library", 0))) { say(S("    no library\n")); return 5; } CloseLibrary(l);
    smp = KrnGetCPUCount() > 1;
#ifdef __AROSPLATFORM_SMP__
    SetTaskAffinity(NULL, (APTR)TASKAFFINITY_ANY);
#endif
    for (apart = 0; apart < 2; apart++) {
        if (apart) rounds = 20; name = BeginTaskRun(0); { IPTR mine = BeginTaskRun(name); name = mine; }
        cpus = next = left = none = order = 0; for (i = 0; i < W; i++) turn[i] = wrong[0][i] = wrong[1][i] = 0; together[0] = together[1] = 0; a = AvailMem(MEMF_ANY);
        for (i = 0; i < W; i++) CreateNewProcTags(NP_Entry, (IPTR)actor, NP_Name, (IPTR)"sname", NP_StackSize, 65536, TAG_DONE);
        Wait(sig); Delay(10);
        say(S("    %s: %id rounds, CPUs %ix; o: all at once %id, wrong %id of %id; "), S(apart ? "control, a name each" : "one name"), (IPTR)rounds, (IPTR)cpus, (IPTR)together[0], (IPTR)(wrong[0][1] + wrong[0][2]), (IPTR)(rounds * 2));
        say(S("c: all at once %id, wrong %id of %id; %id KB less%s\n"), (IPTR)together[1], (IPTR)wrong[1][2], (IPTR)rounds, (IPTR)((LONG)(a - AvailMem(MEMF_ANY)) / 1024), S(none ? "; NOT OPENED" : ""));
    }
    return 0;
}
