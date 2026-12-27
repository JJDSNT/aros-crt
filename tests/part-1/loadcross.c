/* Libraries that need each other, opened by several tasks (docs/lddemon-deadlock.md). Needs no owners.
 * A hang takes the system along, so one case for each guest. MIT licence.   usage: loadcross 1..13 */
#include <aros/libcall.h>
#include <dos/dostags.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "loadshared.h"
static struct load_shared sh; static struct Task *me; static volatile int ended, got, inner_got, inner_null, depth, once, stop, rounds, nulls, gone; static int which;
static const char *lib[] = { "l0.library", "l1.library", "", "l3.library", "l4.library" };
static struct Library *open_it(int k) { return OpenLibrary(lib[k], 0); }
static void inner(int k)
{
    struct Library *l = open_it(k); Forbid(); if (l) inner_got++; else inner_null++; Permit(); if (l) CloseLibrary(l);
}
static APTR old_alloc; static struct Task *poor;
static AROS_LH2(APTR, no_memory, AROS_LHA(IPTR, n, D0), AROS_LHA(ULONG, r, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    if (poor && poor == FindTask(NULL)) { poor = NULL; return NULL; }
    return AROS_CALL2(APTR, old_alloc, AROS_LCA(IPTR, n, D0), AROS_LCA(ULONG, r, D1), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
/* how many daemons there are; with several processors the lists cannot be read like this, and there only the first one exists */
static int most;
static int daemons(void)
{
    int n = 0;
#ifndef __AROSEXEC_SMP__
    struct Task *t; Forbid(); Disable();
    ForeachNode(&SysBase->TaskReady, t) if (t->tc_Node.ln_Name && !strcmp(t->tc_Node.ln_Name, "Lib & Dev Loader Daemon")) n++;
    ForeachNode(&SysBase->TaskWait, t) if (t->tc_Node.ln_Name && !strcmp(t->tc_Node.ln_Name, "Lib & Dev Loader Daemon")) n++;
    t = FindTask(NULL); if (t->tc_Node.ln_Name && !strcmp(t->tc_Node.ln_Name, "Lib & Dev Loader Daemon")) n++;
    if (n > most) most = n; Enable(); Permit();
#endif
    return n;
}
/* each of them: 10 only says who is there */
static void who(const char *when)
{
#ifndef __AROSEXEC_SMP__
    static struct { struct Task *t; ULONG wait; int pri, state; IPTR size; } d[16]; int n = 0, i; struct Task *t; Forbid(); Disable();
    ForeachNode(&SysBase->TaskReady, t) if (n < 16 && t->tc_Node.ln_Name && !strcmp(t->tc_Node.ln_Name, "Lib & Dev Loader Daemon")) { d[n].t = t; d[n].wait = 0; n++; }
    ForeachNode(&SysBase->TaskWait, t) if (n < 16 && t->tc_Node.ln_Name && !strcmp(t->tc_Node.ln_Name, "Lib & Dev Loader Daemon")) { d[n].t = t; d[n].wait = t->tc_SigWait; n++; }
    for (i = 0; i < n; i++) { d[i].pri = d[i].t->tc_Node.ln_Pri; d[i].state = d[i].t->tc_State; d[i].size = (IPTR)d[i].t->tc_SPUpper - (IPTR)d[i].t->tc_SPLower; }
    Enable(); Permit();
    printf("   %s: %d daemons\n", when, n); for (i = 0; i < n; i++) printf("      %p state %d waits for %08x, stack %d\n", d[i].t, d[i].state, (int)d[i].wait, (int)d[i].size);
#endif
}
static void child(void);
/* while a library is set up; l1 opens l0 by itself afterwards */
static void during(int k)
{
    if (which >= 6) daemons();
    if (which == 13 && k == ROM) {          /* sets itself up with the help of a process, which needs a library */
        CreateNewProcTags(NP_Entry, (IPTR)child, NP_Name, (IPTR)"loadcross child", NP_StackSize, 65536, TAG_DONE); for (once = 0; once < 400 && !inner_got; once += 5) Delay(5); }
    switch (which) {
    case 8: case 11: if (k == OUTER) { Signal(me, SIGBREAKF_CTRL_E); Delay(5); } if (k == PLAIN && ++depth < 8) inner(OUTER); break;
    case 9: if (k == OUTER) { Signal(me, SIGBREAKF_CTRL_E); Delay(5); inner(EMPTY); } if (k == PLAIN && ++depth < 8) { Delay(15); inner(EMPTY); inner(OUTER); } break;
    case 2: if (k == OUTER && !once) { once = 1; Signal(me, SIGBREAKF_CTRL_E); Delay(100); }
            if (k == ROM) inner(OUTER); break;
    case 3: if (k == PLAIN) { if (++depth < 8) inner(OUTER); depth--; } break;
    case 4: if (k == OUTER) { Signal(me, SIGBREAKF_CTRL_E); Delay(50); }
            if (k == PLAIN && ++depth < 8) { Delay(50); inner(OUTER); } break;
    case 6: if (k == ROM) inner(OUTER); if (k == EMPTY) inner(PLAIN); break;
    case 7: if (k == OUTER) { Signal(me, SIGBREAKF_CTRL_E); Delay(50); poor = FindTask(NULL); } break;
    }
}
static void opening(int k)              /* in the library's open function */
{
    if (which == 1 && k == PLAIN && !once) { once = 1; Signal(me, SIGBREAKF_CTRL_E); Delay(50); inner(ROM); }
}
static void opens(int k) { struct Library *l = open_it(k); if (l) CloseLibrary(l); Forbid(); got += l != NULL; ended++; }
static void child(void) { inner(EMPTY); }
static void t0(void) { opens(PLAIN); } static void t1(void) { opens(OUTER); } static void t3(void) { opens(EMPTY); } static void t4(void) { opens(ROM); }
static void unload(const char *n) { struct Library *l; Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, n))) RemLibrary(l); Permit(); }
/* RemLibrary() may leave a library where it is: ask again, and count */
static int asked_again;
static void gone_now(const char *n)
{
    struct Library *l; int i; for (i = 0; i < 200; i++) { unload(n); Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); if (!l) return; asked_again++; Delay(1); }
}
static void many(void)
{
    static const int use[] = { OUTER, PLAIN, ROM, EMPTY, PLAIN, OUTER, ROM }; int i, k; ULONG r = (IPTR)FindTask(NULL) >> 4;
    for (i = 0; i < 40 && !stop; i++) {
        struct Library *l; r = r * 1103515245 + 12345; k = use[(r >> 16) % 7]; { int again = 0; while (!(l = open_it(k)) && again++ < 20) { Forbid(); gone++; Permit(); } } Forbid(); rounds++; if (!l) nulls++; Permit();
        if (l) CloseLibrary(l); unload(lib[use[(r >> 20) % 7]]); if (!(i & 3)) Delay(1); }
    Forbid(); ended++;
}
/* every new process opens dos.library before it does anything: keep that one busy */
static volatile int busy_end, busy_n;
static void busy(void) { SetTaskPri(FindTask(NULL), -1); while (!busy_end) { struct Library *l = OpenLibrary("dos.library", 0); if (l) CloseLibrary(l); } Forbid(); busy_n--; }
static void start(void (*f)(void)) { CreateNewProcTags(NP_Entry, (IPTR)f, NP_Name, (IPTR)"loadcross", NP_StackSize, 131072, TAG_DONE); }
static int until(int n, int ticks) { int i; for (i = 0; i < ticks && ended < n; i += 5) Delay(5); return ended >= n; }
/* the signal of a library that is set up; with who is where, if it does not come */
static int comes(int k)
{
    int i; for (i = 0; i < 1000; i += 5) { if (SetSignal(0, SIGBREAKF_CTRL_E) & SIGBREAKF_CTRL_E) return 1; Delay(5); }
    printf("   circle %d: no library is set up after 1000 ticks\n", k);
#ifndef __AROSEXEC_SMP__
    { static struct { char name[28]; int state, pri; ULONG wait; } d[60]; int n = 0; struct Task *t; Forbid(); Disable();
    ForeachNode(&SysBase->TaskReady, t) if (n < 60) { strlcpy(d[n].name, t->tc_Node.ln_Name ? t->tc_Node.ln_Name : "-", 28); d[n].state = 1; d[n].pri = t->tc_Node.ln_Pri; d[n++].wait = 0; }
    ForeachNode(&SysBase->TaskWait, t) if (n < 60) { strlcpy(d[n].name, t->tc_Node.ln_Name ? t->tc_Node.ln_Name : "-", 28); d[n].state = 0; d[n].pri = t->tc_Node.ln_Pri; d[n++].wait = t->tc_SigWait; }
    Enable(); Permit(); for (i = 0; i < n; i++) printf("      %s %s pri %d %08x\n", d[i].state ? "ready" : "waits", d[i].name, d[i].pri, (int)d[i].wait); }
#endif
    fflush(stdout); return 0;
}
static int bad; static void check(const char *t, int ok) { bad += !ok; printf("%s R%d %s\n", ok ? "ok" : "NOT", which, t); fflush(stdout); }
int main(int argc, char **argv)
{
    int i, first; which = argc > 1 ? atoi(argv[1]) : 0; me = FindTask(NULL); sh.sem.ss_Link.ln_Name = SHARED; InitSemaphore(&sh.sem); AddSemaphore(&sh.sem); sh.during = during; sh.opening = opening;
    if (which == 7) old_alloc = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(no_memory, Exec, 33));
    first = daemons(); most = 0; if (which >= 6) who("before");
    switch (which) {
    case 10: i = 1; break;
    case 13: start(t4); i = until(1, 1000); printf("   the process that it waits for had its library after %d ticks%s\n", once, once >= 400 ? ": not while it was waited for" : ""); check("a library waits for a process that opens another one", i && once < 400); break;
    case 1: start(t0); Wait(SIGBREAKF_CTRL_E); start(t1); i = until(2, 750); check("the holder opens another library in the open function", i && got == 2 && inner_got == 1); break;
    case 2: start(t1); Wait(SIGBREAKF_CTRL_E); start(t0); Delay(25); start(t4); i = until(3, 1000); check("a third library needs the one that is waiting", i && got == 3 && !inner_null); break;
    case 3: start(t1); i = until(1, 750); check("a circle, one task: ends", i); check("the opening that closes it is refused, once", inner_null == 1); check("the first one is there", i && got == 1); break;
    case 4: start(t1); Wait(SIGBREAKF_CTRL_E); start(t0); i = until(2, 1000); check("a circle, two tasks: none hangs", i); check("an opening was refused", inner_null + (2 - got) >= 1); break;
    case 6: for (i = 0; i < 6; i++) start(many); i = until(6, 3000); stop = 1; check("six tasks, four libraries: all rounds", i && rounds == 240); printf("   %d rounds, %d refused 20 times, %d refused inside; %d times removed by another round before it was opened\n", rounds, nulls, inner_null, gone); check("none refused", !nulls && !inner_null); printf("   at most %d daemons at a time, for 6 tasks\n", most); check("no more new ones than tasks that wait", most <= first + 6); break;
    case 11: for (i = 0; i < 3; i++) { busy_n++; start(busy); }     /* and then as 8 */
    case 12:                                /* the same without a circle, also for a system without the correction */
    case 8: case 9: { ULONG m = 0; int r, k, w = which;       /* 9: the library that is refused another one fails then */
        for (r = 0, i = 1; r < 4 && i; r++) { if (r) m = AvailMem(MEMF_ANY); { struct DateStamp ds; DateStamp(&ds); printf("   round %d at %d ticks\n", r, (int)(ds.ds_Minute * 3000 + ds.ds_Tick)); fflush(stdout); }
            for (k = 0; k < 25 && i; k++) { ended = depth = 0; sh.refuse = w == 9 ? 1 + PLAIN : 0; if (w == 12) { start(t3); i = until(1, 1000); } else { SetSignal(0, SIGBREAKF_CTRL_E); start(t1); i = comes(r * 25 + k); if (!i) break; start(t0); i = until(2, 1000); } if (!i) break; Delay(2); gone_now(lib[1]); gone_now(lib[0]); gone_now(lib[3]); }
            Delay(10); if (r) { m -= AvailMem(MEMF_ANY); printf("   %d bytes missing after 25 circles\n", (int)m); } }
        printf("   RemLibrary() left a library there %d times\n", asked_again);
        busy_end = 1; while (busy_n) Delay(5); Delay(25);
        check("a circle, 50 times and more: none hangs", i); check("less is missing than the least that one circle can lose, 25 times 8 bytes", (int)m < 200); printf("   %d circles; refused: %d times to l0 when it opens l1, %d times to l1 when it opens l0\n", r * 25, inner_null, sh.denied); if (w != 12) check("something was refused each time", inner_null + sh.denied >= 50);
        sh.refuse = 0; printf("   at most %d daemons, %d now\n", most, daemons());
#ifndef __AROSEXEC_SMP__
        who("after"); check("as many daemons as before", daemons() == first);
#endif
        break; }
    case 7: start(t1); Wait(SIGBREAKF_CTRL_E); start(t0); i = until(2, 750); check("no memory where it is asked for: no hang", i); printf("   %s; %d of 2 opened\n", poor ? "none was asked for" : "refused once", got); poor = NULL; break;
    }
    if (!i) printf("   %d ended, %d opened, inside %d opened, %d refused\n", ended, got, inner_got, inner_null);
    i = ended; which += 10; start(t3); i = until(i + 1, 500); which -= 10; check("R5 another library can be loaded afterwards", i);
    if (old_alloc) SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old_alloc);
    printf("loadcross %d: %s\n", which, bad ? "NOT" : "right"); fflush(stdout); if (bad) Wait(0); Delay(5); RemSemaphore(&sh.sem); return 0;
}
