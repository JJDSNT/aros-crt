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
#include "nest.h"
#include <string.h>
#include "loadshared.h"
APTR TaskResBase; static struct load_shared sh; static int bad, all;
static int check(const char *name, int ok) { all++; bad += !ok; printf("%s %s\n", ok ? "ok" : "NOT", name); fflush(stdout); return ok; }
static void fresh(void) { memset(sh.lib, 0, sizeof(sh.lib)); sh.count = 0; }
static struct Library *there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
static void unload(const char *n) { struct Library *l; Forbid(); if ((l = there(n))) RemLibrary(l); Permit(); }
static ULONG avail(void) { Delay(10); return AvailMem(MEMF_ANY); }
#define L (sh.lib)
static int running;
#ifdef __mc68000__      /* l1 opens l0 while it is set up: with two tasks lddemon hangs there, also unchanged (F64, loadrace) */
#define SECOND "l3.library"
#else
#define SECOND "l1.library"
#endif
static void loads(void) { int i; struct Library *l; for (i = 0; i < 150; i++) { if ((l = OpenLibrary(i & 1 ? "l0.library" : SECOND, 0))) CloseLibrary(l); if (i % 7 == 0) Delay(1); unload(i & 2 ? SECOND : "l0.library"); } Forbid(); running--; }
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
        if (mark.waits == 2) { unload("l0.library"); return; }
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
/* S5: InitResident() as BindDrivers and others use it */
static struct Resident *tag_of(BPTR g)
{
    BPTR h; UBYTE *q; ULONG z;
    for (h = g; h; h = AROS_SEG_NEXT(h)) for (q = AROS_SEG_DATA(h), z = AROS_SEG_DATALEN(h); z > sizeof(struct Resident); q += 2, z -= 2)
        if (*(UWORD *)q == RTC_MATCHWORD && ((struct Resident *)q)->rt_MatchTag == (struct Resident *)q) return (struct Resident *)q;
    return NULL;
}
static BPTR set_up(int k, BOOL rom)     /* the segments; rom: InitResident() is not told of them */
{
    char n[24]; BPTR g; struct Resident *r; sprintf(n, "LIBS:l%d.library", k); g = LoadSeg(n);
    if (g && (r = tag_of(g))) InitResident(r, rom ? BNULL : g);
    return g;
}
static void enters_mark(int k) { if (k == FAILS && AddOwnerClient(CurrentTaskContext(FALSE)->tcx_Owner, &mark.c)) sh.inits++; }
static BPTR inner; static int inner_kind;
static void sets_up(int k) { if (k == EMPTY) inner = set_up(inner_kind, FALSE); }
static struct TaskContext *ctx(void) { return CurrentTaskContext(FALSE); }
static APTR old_alloc; static struct Task *poor; static int at;
static AROS_LH2(APTR, no_memory, AROS_LHA(IPTR, n, D0), AROS_LHA(ULONG, r, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    if (poor == FindTask(NULL) && at-- == 0) return NULL;
    return AROS_CALL2(APTR, old_alloc, AROS_LCA(IPTR, n, D0), AROS_LCA(ULONG, r, D1), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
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
        if (!(mark.gone == 1 && !users && overwritten(c))) { printf("   15 ticks later: gone %d, users %d, freed memory in use again %d", (int)mark.gone, (int)users, overwritten(c)); Delay(50); printf("; after 50 more %d %d %d\n", (int)mark.gone, (int)users, overwritten(c)); }
        check("S4 f they go when it has left", mark.gone == 1 && !users && overwritten(c)); RemOwnerClient(&mark.c); }
    /* an end that unloads another module: l1 has closed l0 by then */
    unload("l1.library"); unload("l0.library"); fresh(); memset(&mark, 0, sizeof(mark)); users = 0; mark.c.oc_Function = counted_ends; mark.c.oc_Users = &users; mark.waits = 2;
    if ((l = OpenLibrary("l1.library", 0))) { CloseLibrary(l); AddOwnerClient(L[OUTER].owner, &mark.c); unload("l1.library"); }
    check("S4 i an end unloads another module: both end once", l && !there("l0.library") && !there("l1.library") && L[OUTER].end == 1 && L[PLAIN].end == 1 && mark.end == 1 && mark.gone == 1 && !users && !L[PLAIN].broken && !L[OUTER].broken); RemOwnerClient(&mark.c);
    /* many tasks load and unload the same two at the same time */
    fresh(); sh.inits = sh.ends = 0; running = 4;
    for (n = 0; n < 4; n++) CreateNewProcTags(NP_Entry, (IPTR)loads, NP_Name, (IPTR)"loadtest loads", NP_StackSize, 65536, TAG_DONE);
    for (n = 0; n < 1500 && running; n++) Delay(1);
    unload("l1.library"); unload("l0.library"); Delay(10); printf("   %d set up, %d ended\n", sh.inits, sh.ends);
    check("S4 j four tasks load and unload at the same time: as many ends as starts", !running && sh.inits > 20 && sh.inits == sh.ends && !L[PLAIN].broken && !L[OUTER].broken);
    /* under Forbid() */
    for (n = 0; n < 2; n++) {
        prepare(1); Forbid(); i = NEST(); if (n) RemLibrary(there("l0.library")); else UnLoadSeg(expunge(there("l0.library")));
        i = i == NEST() && !mark.end && !L[PLAIN].end; Permit(); Delay(30);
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
    /* BindDrivers and pam.library do this: InitResident() on segments of their own, not through lddemon */
    { BPTR g; struct Resident *r = NULL; UBYTE *q; ULONG z; struct TaskContext *c = CurrentTaskContext(TRUE); fresh();
      if ((g = LoadSeg("LIBS:l0.library"))) { BPTR h; for (h = g; h && !r; h = AROS_SEG_NEXT(h)) for (q = AROS_SEG_DATA(h), z = AROS_SEG_DATALEN(h); z > sizeof(struct Resident) && !r; q += 2, z -= 2) if (((struct Resident *)q)->rt_MatchWord == RTC_MATCHWORD && ((struct Resident *)q)->rt_MatchTag == (APTR)q) r = (struct Resident *)q;
        check("S4 k found and set up", r && InitResident(r, g) && there("l0.library")); }
      check("S4 k a module set up without lddemon is not in the name of who called", r && there("l0.library") && c && L[PLAIN].owner != c->tcx_Owner);
      if (L[PLAIN].entered && c && L[PLAIN].owner == c->tcx_Owner) printf("   it is the caller's: its end would come with that program, and not with the module\n");
      unload("l0.library"); check("S4 k its end is told when it is unloaded", L[PLAIN].end == 1); }
    /* S5: devices, resources, one inside the other, failures */
    { BPTR g; APTR p; struct TaskContext *c = ctx(); int k; fresh();
      g = set_up(DEV, FALSE); i = L[DEV].entered && L[DEV].owner != me && !L[DEV].end; Forbid(); p = FindName(&SysBase->DeviceList, "l6.library"); if (p) RemDevice(p); Permit();
      check("S5 a a device: an owner of its own, told when it is removed", i && p && L[DEV].end == 1 && !L[DEV].broken && ctx() == c);
      g = set_up(RES, FALSE); p = OpenResource("l7.library"); i = L[RES].entered && L[RES].owner != me && !UnLoadSeg(g) && !L[RES].end; if (p) RemResource(p);
      check("S5 b a resource: refused while it is there; RemResource() alone does not end it", i && p && !L[RES].end);
      i = UnLoadSeg(g); check("S5 b its end is told with its segments", i && L[RES].end == 1 && !L[RES].broken); if (p) FreeMem((UBYTE *)p - ((struct Library *)p)->lib_NegSize, ((struct Library *)p)->lib_NegSize + ((struct Library *)p)->lib_PosSize);
      for (k = 0; k < 3; k++) { static const int in[] = { PLAIN, FAILS, LEAVES }; static const char *t[] = { "S5 c one module sets up another", "S5 c the inner one fails", "S5 c the inner one fails and leaves a context" };
        fresh(); inner_kind = in[k]; sh.during = sets_up; g = set_up(EMPTY, FALSE); sh.during = NULL;
        i = L[in[k]].entered && L[in[k]].owner && L[in[k]].owner != me && L[in[k]].owner != L[EMPTY].owner && L[EMPTY].owner != me && !L[EMPTY].broken && ctx() == c && !L[in[k]].end;
        if (k) UnLoadSeg(inner); else unload("l0.library");
        check(t[k], i && L[in[k]].end == 1 && !L[in[k]].broken); unload("l3.library"); }
      for (n = 0, m = 1; n < 3 && m; n++) { m = avail(); for (i = 0; i < 50; i++) { UnLoadSeg(set_up(FAILS, FALSE)); UnLoadSeg(set_up(LEAVES, FALSE)); } m -= avail(); printf("   %d bytes missing after 100 failures\n", (int)m); }
      check("S5 d nothing is left of modules that failed", !m && ctx() == c);
      fresh(); g = set_up(FAILS, TRUE); check("S5 e a module in ROM fails: told at once, as nobody unloads it", L[FAILS].entered && L[FAILS].end == 1 && !L[FAILS].broken && ctx() == c); UnLoadSeg(g);
      fresh(); memset(&mark, 0, sizeof(mark)); users = 0; mark.waits = 1; mark.c.oc_Flags = OCF_MAYWAIT; mark.c.oc_Function = counted_ends; mark.c.oc_Users = &users; sh.during = enters_mark;
      g = LoadSeg("LIBS:l2.library"); { struct Resident *r = tag_of(g); Forbid(); k = NEST(); InitResident(r, g); UnLoadSeg(g); i = k == NEST() && !mark.end && !L[FAILS].end; Permit(); }
      sh.during = NULL; Delay(30); check("S5 f fails under Forbid() with an end that waits: later, once, code there", i && mark.end == 1 && mark.gone == 1 && mark.opened == 1 && L[FAILS].end == 1 && !L[FAILS].broken && !users); RemOwnerClient(&mark.c); unload("l3.library");
      for (k = 0; k < 8; k++) { struct Resident *r; APTR b; g = LoadSeg("LIBS:l0.library"); r = tag_of(g); fresh(); at = k; old_alloc = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(no_memory, Exec, 33)); poor = FindTask(NULL);
        InitResident(r, g); poor = NULL; SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old_alloc); b = there("l0.library"); i = ctx() == c && L[PLAIN].owner != me;
        if (b) unload("l0.library"); else UnLoadSeg(g); i = i && L[PLAIN].end == L[PLAIN].entered && !L[PLAIN].broken; if (!i || (b && at >= 0)) break; printf("   allocation %d fails: %s\n", k, b ? "there" : "not set up"); }
      check("S5 g each allocation fails once: refused or whole, the caller's context back", i && k > 1 && at >= 0);
      { IPTR *q = SysBase->ResModules; int before = 0, after = 0, own = 0, d = FALSE; struct Resident *r; BYTE pri = 0; if ((r = FindResident("lddemon.resource"))) pri = r->rt_Pri;
        while (*q) { if (*q & RESLIST_NEXT) { q = (IPTR *)(*q & ~RESLIST_NEXT); continue; } r = (struct Resident *)*q++; if (!(r->rt_Flags & (RTF_COLDSTART | RTF_SINGLETASK | RTF_AFTERDOS))) continue;
          if (!strcmp(r->rt_Name, "task.resource")) own = before + after; if (!strcmp(r->rt_Name, "lddemon.resource")) { d = TRUE; continue; } if (d) { after++; printf("   after lddemon: %s %d\n", r->rt_Name, r->rt_Pri); } else before++; }
        printf("   %d modules set up before lddemon (%d), %d of them before task.resource; %d after\n", before, pri, own, after); } }
    /* against the contract: segments of a library that is in use. Last, because it may bring the guest down */
    prepare(0); l = OpenLibrary("l0.library", 0); i = UnLoadSeg(L[PLAIN].seg);
    check("S4 h segments of a library that is still there are not freed", !i && !L[PLAIN].end && !mark.end && !overwritten(L[PLAIN].canary));
    if (!i) { CloseLibrary(l); unload("l0.library"); check("S4 h and it goes as usual later", L[PLAIN].end == 1 && mark.gone == 1 && !users); }
    Forbid(); RemSemaphore(&sh.sem); Permit(); printf("loadtest: %d of %d\n", all - bad, all); return bad ? 10 : 0;
}
