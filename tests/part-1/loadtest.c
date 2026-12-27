/* In whose name a library is loaded, and what is told when it goes (docs/design-part-1.md, step 3).
 * MIT licence.   usage: loadtest;  loadtest o NAME: opens and closes NAME, as a program that then ends */
#include <exec/memory.h>
#include <dos/dostags.h>
#include <dos/bptr.h>
#include <aros/libcall.h>
#include <proto/alib.h>
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <exec/resident.h>
#include <utility/hooks.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <stdio.h>
#include <string.h>
#include "loadshared.h"
APTR TaskResBase; static struct load_shared sh; static int bad, all;
static int check(const char *name, int ok) { all++; bad += !ok; printf("%s %s\n", ok ? "ok" : "NOT", name); fflush(stdout); return ok; }
static void fresh(void) { memset(sh.lib, 0, sizeof(sh.lib)); sh.count = 0; }
static struct Library *there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
static void unload(const char *n) { struct Library *l; Forbid(); if ((l = there(n))) RemLibrary(l); Permit(); }
static ULONG avail(void) { Delay(10); return AvailMem(MEMF_ANY); }
#define L (sh.lib)
/* S4: a client whose code is elsewhere, as that of a C library is, and what a module's end does to it */
#ifndef OCF_MAYWAIT     /* the headers before it */
#define OCF_MAYWAIT 2
#endif
static ULONG users; static struct counted { struct OwnerClient c; int end, gone, waits, opened; } mark;
static void counted_ends(struct OwnerClient *c, ULONG phase, ULONG how)
{
    if (phase == OCP_END) {
        mark.end++;
        /* waits, and needs lddemon and dos: opens a library that is on disk only */
        if (mark.waits) { struct Library *l; Delay(5); if ((l = OpenLibrary("l3.library", 0))) { mark.opened++; CloseLibrary(l); } }
    } else if (phase == OCP_GONE) mark.gone++; }
static AROS_UFH2(void, freefunc, AROS_UFHA(APTR, m, A1), AROS_UFHA(ULONG, n, D0)) { AROS_USERFUNC_INIT FreeMem(m, n); AROS_USERFUNC_EXIT }
static struct Task *parent; static struct TaskContext *joined;
static void holds(void) { joined = BeginTaskContext(L[PLAIN].owner, 0); Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F); }
static BOOL overwritten(ULONG *p)       /* are these segments still allocated? */
{
    static APTR b[4000]; int i; BOOL r;
    for (i = 0; i < 4000; i++) if ((b[i] = AllocMem(64, MEMF_ANY))) memset(b[i], 0xcc, 64);
    r = *p != 0x5afe5afe; for (i = 0; i < 4000; i++) if (b[i]) FreeMem(b[i], 64); return r;
}
static struct Library *prepare(int waits)
{
    struct Library *l; fresh(); memset(&mark, 0, sizeof(mark)); users = 0; mark.c.oc_Function = counted_ends; mark.c.oc_Users = &users;
    mark.waits = waits; mark.c.oc_Flags = waits ? OCF_MAYWAIT : 0;
    if ((l = OpenLibrary("l0.library", 0))) { CloseLibrary(l); AddOwnerClient(L[PLAIN].owner, &mark.c); } return l;
}
static BPTR expunge(struct Library *l) { BPTR s; Forbid(); s = AROS_LVO_CALL1(BPTR, AROS_LCA(struct Library *, l, D0), struct Library *, l, 3, ); Permit(); return s; }
static int past(int how)        /* 0: RemLibrary(); 1: past lddemon */
{
    struct Library *l; BPTR s; int ok;
    fresh(); memset(&mark, 0, sizeof(mark)); users = 0; mark.c.oc_Function = counted_ends; mark.c.oc_Users = &users;
    if (!(l = OpenLibrary("l0.library", 0))) return 0;
    CloseLibrary(l); if (!AddOwnerClient(L[PLAIN].owner, &mark.c)) return 0;
    if (how) { s = expunge(l); if (s) UnLoadSeg(s); } else unload("l0.library");
    ok = !there("l0.library") && L[PLAIN].end == 1 && L[PLAIN].end_at == 2 && !L[PLAIN].broken && mark.end == 1 && mark.gone == 1 && !users;
    RemOwnerClient(&mark.c); return ok;
}
static ULONG ticks(void) { struct DateStamp d; DateStamp(&d); return d.ds_Minute * 3000 + d.ds_Tick; }
int main(int argc, char **argv)
{
    struct Library *l; struct TaskContext *mine; APTR me; ULONG m = 0; int i, n;
    if (argc > 2) { l = OpenLibrary(argv[2], 0); if (l) CloseLibrary(l); return l ? 0 : 10; }
    TaskResBase = OpenResource("task.resource"); mine = CurrentTaskContext(FALSE);
    if (!TASKRES_HASOWNERS(TaskResBase) || !mine) { printf("NOT there: owners, or dos\nloadtest: 0 of 1\n"); return 20; }
    me = mine->tcx_Owner; sh.sem.ss_Link.ln_Name = SHARED; InitSemaphore(&sh.sem); AddSemaphore(&sh.sem);
    /* loaded by a program that ends */
    fresh(); i = SystemTags("loadtest o l0.library", TAG_DONE); Delay(10);
    check("P7 the library is there after the program that loaded it", !i && there("l0.library") && L[PLAIN].entered);
    check("P7 the end of that program is not its own", !L[PLAIN].end);
    unload("l0.library");
    check("P7 told once, by its unloading, and its code is still there", !there("l0.library") && L[PLAIN].end == 1 && L[PLAIN].expunged_at == 1 && L[PLAIN].end_at == 2 && !L[PLAIN].broken);
    /* one that loads another, by this program */
    fresh(); l = OpenLibrary("l1.library", 0);
    check("P7 three owners: program, library, library inside it", l && L[OUTER].owner && L[PLAIN].owner && L[OUTER].owner != me && L[PLAIN].owner != me && L[PLAIN].owner != L[OUTER].owner && !L[OUTER].broken);
    check("P7 the program's context is as before", CurrentTaskContext(FALSE) == mine && mine->tcx_Owner == me);
    if (l) CloseLibrary(l); unload("l1.library"); check("P7 the outer one goes, the inner one stays", L[OUTER].end == 1 && !L[PLAIN].end && there("l0.library"));
    unload("l0.library"); check("P7 the inner one goes", L[PLAIN].end == 1);
    /* one that refuses */
    fresh(); l = OpenLibrary("l2.library", 0); check("P7 one that refuses is told, while its code is there", !l && L[FAILS].entered && L[FAILS].end == 1 && !L[FAILS].broken);
    check("P7 and the program's context is as before", CurrentTaskContext(FALSE) == mine && mine->tcx_Owner == me);
    /* nothing left */
    fresh(); for (i = 0; i < 3; i++) { if ((l = OpenLibrary("l3.library", 0))) CloseLibrary(l); unload("l3.library"); if ((l = OpenLibrary("l1.library", 0))) CloseLibrary(l); unload("l1.library"); unload("l0.library"); OpenLibrary("l2.library", 0); }
    for (n = 0; n < 3 && (m = avail(), 1); n++) {
        for (i = 0; i < 50; i++) { if ((l = OpenLibrary("l3.library", 0))) CloseLibrary(l); unload("l3.library"); if ((l = OpenLibrary("l1.library", 0))) CloseLibrary(l); unload("l1.library"); unload("l0.library"); OpenLibrary("l2.library", 0); }
        m -= avail(); printf("   %d bytes missing after 50 rounds\n", (int)m); if (!m) break; }
    check("P7 nothing is left of any of them", !m);
    /* the same segments again: a library that is loaded where another one was */
    { APTR first = NULL; BPTR seg = BNULL; int same = 0, right = 0;
      for (i = 0; i < 40; i++) {
        fresh(); if ((l = OpenLibrary("l0.library", 0))) CloseLibrary(l);
        same += L[PLAIN].seg == seg; seg = L[PLAIN].seg; unload("l0.library"); right += L[PLAIN].entered && L[PLAIN].end == 1 && !L[PLAIN].broken; first = L[PLAIN].owner; }
      printf("   %d of 40 at the place of the one before\n", same); (void)first;
      check("S1 a list of segments used again: each owner told once, by its own unloading", same && right == 40); }
    /* unloaded by somebody else than lddemon */
    check("S4 a unloaded past lddemon: told once, its code still there, the other library's counter at 0", past(1));
    past(1); for (n = 0; n < 3; n++) { m = avail(); for (i = 0; i < 50; i++) past(1); m -= avail(); printf("   %d bytes missing after 50 times\n", (int)m); if (!m) break; }
    check("S4 b nothing is left, 50 times", !m);
    check("S4 c by RemLibrary(): the same, once", past(0));
    /* InternalUnLoadSeg() is public as well */
    { BPTR s; prepare(0); s = expunge(there("l0.library")); InternalUnLoadSeg(s, (VOID_FUNC)freefunc); }
    check("S4 e by InternalUnLoadSeg(): the same", L[PLAIN].end == 1 && !L[PLAIN].broken && mark.gone == 1 && !users); RemOwnerClient(&mark.c);
    /* a thread of the module works on */
    for (n = 0; n < 2; n++) {
        struct Task *t; ULONG *c; prepare(0); parent = FindTask(NULL); c = L[PLAIN].canary;
        t = NewCreateTask(TASKTAG_NAME, (IPTR)"loadtest thread", TASKTAG_PC, (IPTR)holds, TASKTAG_STACKSIZE, 65536, TAG_DONE); Wait(SIGBREAKF_CTRL_E);
        if (n) unload("l0.library"); else UnLoadSeg(expunge(there("l0.library")));
        i = joined && L[PLAIN].end == 1 && mark.end == 1 && !mark.gone && users == 1 && !overwritten(c);
        Signal(t, SIGBREAKF_CTRL_F); Delay(15);
        check(n ? "S4 f by RemLibrary(): a thread that holds the module keeps its segments" : "S4 f past lddemon: a thread that holds the module keeps its segments", i);
        check("S4 f they go when it has left", mark.gone == 1 && !users && overwritten(c)); RemOwnerClient(&mark.c); }
    /* under Forbid() */
    for (n = 0; n < 2; n++) {
        prepare(1); Forbid(); i = SysBase->TDNestCnt; if (n) RemLibrary(there("l0.library")); else UnLoadSeg(expunge(there("l0.library")));
        i = i == SysBase->TDNestCnt && !mark.end && !L[PLAIN].end; Permit(); Delay(30);
        check(n ? "S4 g by RemLibrary() under Forbid(): nothing waits" : "S4 g past lddemon under Forbid(): nothing waits", i);
        check("S4 g ended afterwards, once, code there; the end could load a library", mark.end == 1 && mark.gone == 1 && mark.opened == 1 && L[PLAIN].end == 1 && !L[PLAIN].broken && !users); RemOwnerClient(&mark.c); unload("l3.library"); }
    prepare(0); Forbid(); unload("l0.library"); i = mark.gone == 1 && !users; Permit(); check("S4 g if no end may wait, it is done at once even under Forbid()", i); RemOwnerClient(&mark.c);
    { ULONG t; fresh(); t = ticks(); for (i = 0; i < 1000; i++) UnLoadSeg(LoadSeg("LIBS:l0.library")); t = ticks() - t; printf("   LoadSeg() and UnLoadSeg(): %d us\n", (int)(t * 20)); }
    check("S4 d segments that are no module: nobody is told", !sh.count);
    /* a module in ROM: no segments */
    { BPTR rom = LoadSeg("LIBS:l4.library"); struct Resident *r = NULL; static IPTR table[2]; UBYTE *p = AROS_SEG_DATA(rom); ULONG n = AROS_SEG_DATALEN(rom); APTR old = SysBase->ResModules;
      BPTR s; for (s = rom; s && !r; s = AROS_SEG_NEXT(s)) for (p = AROS_SEG_DATA(s), n = AROS_SEG_DATALEN(s); n > sizeof(*r); n -= 2, p += 2) if (*(UWORD *)p == RTC_MATCHWORD && ((struct Resident *)p)->rt_MatchTag == (struct Resident *)p) { r = (struct Resident *)p; break; }
      Rename("LIBS:l4.library", "LIBS:l4.away"); table[0] = (IPTR)r; table[1] = (IPTR)old | RESLIST_NEXT; SysBase->ResModules = (APTR)table;
      fresh(); l = OpenLibrary("l4.library", 0); if (l) CloseLibrary(l);
      check("S2 a module without segments is an owner too", r && l && L[ROM].entered && L[ROM].owner != me && !L[ROM].seg && !L[ROM].end);
      unload("l4.library"); check("S2 told when it goes, not when it comes again", !there("l4.library") && L[ROM].end == 1);
      fresh(); if ((l = OpenLibrary("l4.library", 0))) CloseLibrary(l); check("S2 set up again: a new owner, not told", L[ROM].entered && !L[ROM].end);
      unload("l4.library"); SysBase->ResModules = old; Rename("LIBS:l4.away", "LIBS:l4.library"); }
    /* taken away by another task while it is being loaded */
    fresh(); sh.parent = FindTask(NULL); SetSignal(0, SIGBREAKF_CTRL_E);
    SystemTags("loadtest o l5.library", SYS_Asynch, TRUE, SYS_Input, Open("NIL:", MODE_OLDFILE), SYS_Output, Open("NIL:", MODE_NEWFILE), TAG_DONE);
    Wait(SIGBREAKF_CTRL_E); unload("l5.library"); i = L[SLOW].asked; Signal(L[SLOW].task, SIGBREAKF_CTRL_F); Delay(25);
    check("S3 a library that another task is still loading is not asked to go", !i && !L[SLOW].loading);
    unload("l5.library"); check("S3 afterwards it is, and is told", !there("l5.library") && L[SLOW].end == 1);
    /* against the contract: segments of a library that is in use. Last, because it may bring the guest down */
    prepare(0); l = OpenLibrary("l0.library", 0); i = UnLoadSeg(L[PLAIN].seg);
    check("S4 h segments of a library that is still there are not freed", !i && !L[PLAIN].end && !mark.end && !overwritten(L[PLAIN].canary));
    if (!i) { CloseLibrary(l); unload("l0.library"); check("S4 h and it goes as usual later", L[PLAIN].end == 1 && mark.gone == 1 && !users); }
    Forbid(); RemSemaphore(&sh.sem); Permit(); printf("loadtest: %d of %d\n", all - bad, all); return bad ? 10 : 0;
}
