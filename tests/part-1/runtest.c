/* Start and end of programs and processes as dos.library tells them (docs/design-part-1.md, step 2).
 * MIT licence.   usage: runtest      every line "ok NAME" or "NOT NAME"; the last one counts */
#include <aros/libcall.h>
#include <dos/dostags.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#include <utility/hooks.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <stdio.h>
#include <string.h>
#include "runshared.h"

/* Loops of the timing: an emulated 68030 is slower */
#if defined(__mc68000__) || defined(__aarch64__)     /* both only emulated here */
#define SLOWER 50
#else
#define SLOWER 1
#endif
APTR TaskResBase; static struct shared sh; static int bad, all, count, exitcode_at, end_at; static struct Task *me; static APTR mine;
static BOOL still_open; static char args[64];
static int check(const char *name, int ok) { all++; bad += !ok; printf("%s %s\n", ok ? "ok" : "NOT", name); fflush(stdout); return ok; }
static void hear(struct OwnerClient *c, ULONG phase, ULONG how)
{
    struct seen *s = (struct seen *)c; BPTR l;
    if (phase != OCP_END) { s->gone += phase == OCP_GONE; return; }
    s->end++; s->how = how; s->by = FindTask(NULL); end_at = ++count;
    l = Lock("RAM:runtest.out", EXCLUSIVE_LOCK); still_open = !l; if (l) UnLock(l);      /* sets IoErr() as well */
}
static void fresh(void) { memset(&sh.one, 0, sizeof(sh.one)); memset(&sh.two, 0, sizeof(sh.two)); sh.hear = hear; count = end_at = exitcode_at = 0; }
static void forget(void) { if (sh.one.entered) RemOwnerClient(&sh.one.c); if (sh.two.entered) RemOwnerClient(&sh.two.c); }
static LONG run(BPTR seg, char how) { fresh(); sprintf(args, "%c %lx\n", how, (unsigned long)(IPTR)&sh); return RunCommand(seg, 65536, args, strlen(args)); }
static int told(struct seen *s, struct Task *t, ULONG how) { return s->entered && s->end == 1 && s->gone == 1 && s->how == how && s->by == t; }
static void p_returns(void) { enter(&sh.one, &sh, TaskResBase); Write(Output(), "x", 1); }
static void p_removes(void) { enter(&sh.one, &sh, TaskResBase); RemTask(NULL); }
static void p_waits(void) { enter(&sh.one, &sh, TaskResBase); Signal(me, SIGBREAKF_CTRL_E); Wait(0); }
static void at_exit(LONG rc, IPTR data) { exitcode_at = ++count; }
static struct Task *process(void (*f)(void), BPTR out)
{
    struct TagItem t[] = { { NP_Entry, (IPTR)f }, { NP_Name, (IPTR)"runtest child" }, { NP_StackSize, 65536 }, { NP_ExitCode, (IPTR)at_exit }, { out ? NP_Output : TAG_IGNORE, (IPTR)out }, { TAG_DONE, 0 } };
    fresh(); return (struct Task *)CreateNewProc(t);
}
static ULONG ticks(void) { struct DateStamp d; DateStamp(&d); return d.ds_Minute * 3000 + d.ds_Tick; }
static ULONG avail(void) { Delay(10); return AvailMem(MEMF_ANY); }
static APTR old_alloc; static struct Task *poor; static int at;
static IPTR refused; static BOOL stack; static APTR from, from2;
AROS_LH2(APTR, no_memory, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    if (FindTask(NULL) == poor && at-- == 0) { refused = size; from = __builtin_return_address(0);
#ifdef __aarch64__
        { APTR *f = __builtin_frame_address(0); f = f[0]; from2 = f[1]; }      /* AllocMem() is often called by AllocVec() */
#endif
        return NULL; }
    return AROS_CALL2(APTR, old_alloc, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
int main(void)
{
    BPTR raw = LoadSeg("C:runraw"), c = LoadSeg("C:runchild"), out; struct Task *p; LONG rc, e; ULONG m, t; int i, ok;
    TaskResBase = OpenResource("task.resource"); me = FindTask(NULL); sh.inner = raw;
    if (raw && !TASKRES_HASOWNERS(TaskResBase))      /* the control of the cost */
    { t = ticks(); for (i = 0; i < 100000 / SLOWER; i++) RunCommand(raw, 65536, "\n", 1); t = ticks() - t; printf("   a program without a C library: %d ns\n", (int)(t * 200 * SLOWER)); }
    if (!TASKRES_HASOWNERS(TaskResBase) || !raw || !c) { printf("NOT there: owners, or a program\nruntest: 0 of 1\n"); return 20; }
    check("P1 a program finds a context, without asking for one", (mine = CurrentTaskContext(FALSE)) != NULL);
#define RUN(name, seg, how, want) rc = run(seg, how); e = IoErr(); \
    check(name, rc == want && told(&sh.one, me, OCH_OWN) && sh.one.owner != (mine ? ((struct TaskContext *)mine)->tcx_Owner : NULL) && CurrentTaskContext(FALSE) == mine); forget()
    RUN("P2 end by return, no C library", raw, 'r', 5); check("P11 IoErr() of the program is kept", e == 205);
    RUN("P2 end by Exit()", raw, 'E', 7); check("P11 and after Exit()", e == 205);
    RUN("P2 end by return, C program", c, 'r', 5);
    RUN("P2 end by exit()", c, 'e', 5);
    rc = run(c, 'n'); check("P1 a program inside a program: three owners, each told at its own end", rc == 5 && sh.inner_rc == 5 && told(&sh.one, me, OCH_OWN) && told(&sh.two, me, OCH_OWN) && sh.one.owner != sh.two.owner); forget();
    fresh(); sprintf(args, "runraw r %lx", (unsigned long)(IPTR)&sh); rc = SystemTags(args, TAG_DONE);
    check("P2 a command of another Shell", rc == 5 && sh.one.end == 1 && sh.one.gone == 1 && sh.one.by != me); forget();
    /* processes */
    out = Open("RAM:runtest.out", MODE_NEWFILE); p = process(p_returns, out); Delay(25);
    ok = told(&sh.one, p, OCH_OWN); check("P2 a process returns", ok);
    check("P2 told after pr_ExitCode, and before its files are closed", ok && exitcode_at == 1 && end_at == 2 && still_open); forget();
    p = process(p_removes, BNULL); Delay(25); check("P2 a process calls RemTask(NULL)", told(&sh.one, p, OCH_OWN)); forget();
    p = process(p_waits, BNULL); Wait(SIGBREAKF_CTRL_E); Delay(5); RemTask(p); check("P2 a process is removed by another", told(&sh.one, me, OCH_FOREIGN)); forget();
    /* no memory */
    run(raw, 'r'); forget(); m = avail();
    for (i = 0; i < 8; i++)
    {
        fresh(); SetIoErr(0); at = i;
        old_alloc = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(no_memory, Exec, 33)); poor = me;
        rc = RunCommand(raw, 65536, "\n", 1); e = IoErr(); poor = NULL;
        SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old_alloc);
        if (at >= 0) break;                             /* all of its allocations have failed once */
        printf("   allocation %d fails, %d bytes, for %p, %p: %d, IoErr() %d\n", i, (int)refused, from, from2, (int)rc, (int)e);
        /* behind the stack only the buffer for the arguments is asked for, by dos itself; it starts the program without it */
        if (CurrentTaskContext(FALSE) != mine || !(rc == -1 && e == ERROR_NO_FREE_STORE) && !(stack && !rc)) break;
        stack |= refused >= 65536;
    }
    check("P3 each allocation of a start fails: -1, ERROR_NO_FREE_STORE, caller unchanged", i && at >= 0 && rc == 0 && stack);
    for (e = 0, t = 1; e < 3 && t; e++) {
        m = avail(); for (i = 0; i < 1000 / (SLOWER > 1 ? 5 : 1); i++) RunCommand(raw, 65536, "\n", 1);
        t = m - avail(); printf("   %d bytes missing\n", (int)t); }
    check("P3 nothing lost, nor by 1000 programs", !t);
    t = ticks(); for (i = 0; i < 100000 / SLOWER; i++) RunCommand(raw, 65536, "\n", 1); t = ticks() - t; printf("   a program without a C library: %d ns\n", (int)(t * 200 * SLOWER));
    UnLoadSeg(raw); UnLoadSeg(c); printf("runtest: %d of %d\n", all - bad, all); return bad ? 10 : 0;
}
