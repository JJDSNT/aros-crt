/* Original project material, MIT licence. Step 4 of part 2: how long does memory live that a library gave, or was given? usage: hand CASE...
 * A and B are processes of their own. After each stage 9 MB (m68k: all that is free) are allocated, filled and freed, so that a block that was freed is seen to be lost.
 *   u  A gets a block, forgets it, ends; the library is unloaded              x  the same, A leaves by Exit()       r  A is removed with RemTask()
 *   h  as u, B opened the library as well and closed it before; B looks       o  the same, B has it open: it stays loaded
 *   c  B never opened the library, which stays loaded                         k  the same, and the library is unloaded (c2)
 *   m  mirror: a block of A's own malloc() that the library keeps (m0)        n  library givetwo holds a block of giveone's; giveone is unloaded, then givetwo
 *   g  A lives on: ten times open, get a block, close, unload                 w  wrong case: the block is freed before B looks, and has to be reported lost
 *   e  as g, but no block is taken: a program that lives on and opens the library again and again
 *   t  as k, but B is a process that A started and that joined A's owner, as a thread does; where there are no owners it is only a process
 *   l  as h, then B frees the block under Forbid(), when the library has gone: the memory comes back at once, while B goes on
 *   p  ten programs, one after another, open the library and end, and it stays loaded: nothing may grow
 *   f  each allocation of the opening fails in turn: a block may stay for good then, but it must not be lost where the opening was refused a record.
 *      The library is loaded by a process that ends, so only A could hold it: with a record the block goes, and that is right
 *   q  as f, but the library has closed its own stdc before A opens it, and hands out a block it had: A lives on while it is unloaded.
 *      Then A holds it, with a record or without
 *   y  as q, then A frees the block with free(), when the library has gone: all memory comes back, also where A could not be noted
 *   z  as q, but the allocations of the LOADING fail in turn, from the moment the module is being set up (before, a file is read), and A's opening has all it needs. A summary, and each block that is lost
 *   j  as z, but A frees the block at the end: whatever failed, nothing may stay. z and j say of each allocation how large it was; lddemon's reserve
 *      for holders it cannot note is the first of the size of a client and two pointers (x86_64: 96)
 *   v  as q, but the library has no block at all: the reserve is taken and has to come back when the library goes
 *   i  the opening of stdc.library itself, by a process: each allocation fails in turn. Runs on an unchanged system too
 *   s  F91, ten times the same: the allocation of the opening with the given number fails, A is given a block, the library is unloaded, A forgets it and ends.
 *      Nothing may stay after A, and nothing may grow (s1: not opened; s3, s4: A has no owner yet; s5, s6: no record)
 *   d  F91: P opens the library without memory for that allocation, keeps a block and lives on. Ten others, with memory, open it, forget a block and end, and each
 *      time it is unloaded. P's block is whole; what the ten forgot may stay as long as P may hold it, and is shown; after P's end nothing
 * A number after z or i: begin with that allocation
 * A capital letter: the library was loaded by somebody else before A opened it. */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#ifndef LEAVE
#define LEAVE() Exit(0)
#endif
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
#define Give(b, n) CALL(b, 5, void *(*)(int))(n)
#define Take(b, p) CALL(b, 6, void (*)(void *))(p)
#define Drop(b, p) CALL(b, 7, void (*)(void *))(p)
#define Stock(b, n) CALL(b, 8, void (*)(int))(n)
#define Stocked(b) CALL(b, 9, void *(*)(void))()
#define Two(b) CALL(b, 5, void *(*)(void))()
#define Malloc(b, n) CALL(b, 326, void *(*)(IPTR))(n)
#define Free(b, p) CALL(b, 325, void (*)(void *))(p)
#define ONE "giveone.library"
#define TWO "givetwo.library"
#define SIZE 20000
#define BLOCKS 300
/* one seglist for all three, so these are shared; they work one after another */
static struct Task *me; static char what; static UBYTE *volatile block; static volatile int go, ready, right, fault; static IPTR each[10];
static void over(LONG rc, IPTR data) { Signal(me, SIGBREAKF_CTRL_F); }
static int whole(UBYTE *m) { int i; if (!m) return 0; for (i = 0; i < SIZE; i++) if (m[i] != (UBYTE)(i * 7)) return 0; return 1; }
static void quiet(void) { IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0; for (i = 0; i < 60 && same < 4; i++) { Delay(2); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; } }
#ifdef __mc68000                   /* little memory: write over all that is free. What a fixed amount leaves out looks whole */
static void churn(void) { struct MinNode *all = NULL, *n; IPTR size, i; Forbid(); while ((size = AvailMem(MEMF_LARGEST) - 64) >= 1024 && size < 0x7fffffff && (n = AllocMem(size, MEMF_ANY))) { for (i = 2; i < size / 4; i += 4) ((ULONG *)n)[i] = 0xEEEEEEEE; n->mln_Succ = all; n->mln_Pred = (APTR)size; all = n; }
  while ((n = all)) { all = n->mln_Succ; FreeMem(n, (IPTR)n->mln_Pred); } Permit(); }
#else
static void churn(void)
{ static APTR a[BLOCKS]; static const int size[3] = { SIZE + 64, 66000, 4200 }; int i, k; for (i = 0; i < BLOCKS; i++) if ((a[i] = AllocMem(size[i % 3], MEMF_ANY))) for (k = 0; k < size[i % 3] / 4; k++) ((ULONG *)a[i])[k] = 0xEEEEEEEE;
  for (i = 0; i < BLOCKS; i++) if (a[i]) FreeMem(a[i], size[i % 3]); }
#endif
static int there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l != NULL; }
static void unload(const char *n) { struct Library *l; int i; for (i = 0; i < 20 && there(n); i++) { Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); Delay(2); } if (there(n)) { fault = __LINE__; say(S("   %s was not unloaded\n"), S(n)); } }
static struct Process *begin(BPTR seg, const char *role) { SetSignal(0, SIGBREAKF_CTRL_F); return CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, FALSE, NP_StackSize, 65536, NP_Name, (IPTR)"hand", NP_ExitCode, (IPTR)over, NP_Arguments, (IPTR)role, NP_Cli, TRUE, TAG_DONE); }
static void until(volatile int *v, int n) { int i; for (i = 0; i < 500 && *v < n; i++) Delay(1); if (*v < n) fault = __LINE__; }
APTR TaskResBase; static void *volatile whose; static APTR old; static struct Task *volatile victim, *volatile loader; static volatile int loaded; static volatile int left, hit, opened;
static volatile int module; static volatile IPTR where; static int start_at; static int is_module(void) { struct TaskContext *c = TaskResBase ? CurrentTaskContext(FALSE) : NULL; return c && c->tcx_Kind == TOK_MODULE; }
static AROS_LH2(APTR, poor, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT if (victim && (FindTask(NULL) == victim || FindTask(NULL) == loader) && ((what != 'z' && what != 'j') || (module |= is_module())) && left > 0 && !--left) { hit = 1; where = size; return NULL; } return AROS_CALL2(APTR, old, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
static BPTR code;
static LONG first(void)                              /* A */
{
    struct Library *l, *std = NULL; UBYTE *m = NULL; int i, k; if (what == 'f' || what == 'q' || what == 'y' || what == 'v' || what == 's') victim = FindTask(NULL);
    l = OpenLibrary(ONE, 0); victim = NULL; opened = l != NULL; if (what == 'f' && !l) return 5;
    if (what == 'q' || what == 'y' || what == 'z' || what == 'j' || what == 'v' || what == 's') { if (l) { block = Stocked(l); CloseLibrary(l); } ready = 1; until(&go, 1); if ((what == 'y' || what == 'j') && block) { if ((std = OpenLibrary("stdc.library", 0))) { Free(std, block); CloseLibrary(std); } else fault = __LINE__; } return 0; }
    if (!l) { fault = 10000 + IoErr(); return 20; }
    if (what == 'g' || what == 'e') { for (k = 0; k < 10; k++) { IPTR a; quiet(); a = AvailMem(MEMF_ANY); if (!l && !(l = OpenLibrary(ONE, 0))) { fault = __LINE__; return 20; } if (what == 'g' && !Give(l, SIZE)) fault = __LINE__; CloseLibrary(l); l = NULL; unload(ONE); quiet(); each[k] = a - AvailMem(MEMF_ANY); } return 0; }
    if (what == 'm') { if ((std = OpenLibrary("stdc.library", 0)) && (m = Malloc(std, SIZE))) Take(l, m); } else m = Give(l, SIZE);
    if (!m) { fault = __LINE__; return 20; }
    for (i = 0; i < SIZE; i++) m[i] = i * 7;
    block = m; if (what == 'w') { Drop(l, m); if ((m = Give(l, SIZE))) for (i = 0; i < SIZE; i++) m[i] = 0xEE; }   /* somebody else gets it */
    if (what == 't') { struct TaskContext *c = TaskResBase ? CurrentTaskContext(TRUE) : NULL; whose = c ? c->tcx_Owner : NULL; if (!begin(code, "2\n")) fault = __LINE__; until(&ready, 1); }
    CloseLibrary(l); if (std) CloseLibrary(std);
    if (what == 'x') LEAVE(); if (what == 'r') RemTask(NULL);
    return 0;
}
static volatile int pready, pgo, popened; static UBYTE *volatile pblock;
static LONG patient(void)                            /* P */
{
    struct Library *l; victim = FindTask(NULL); l = OpenLibrary(ONE, 0); victim = NULL; popened = l != NULL; pblock = NULL; if (l) { pblock = Stocked(l); CloseLibrary(l); } pready = 1; until(&pgo, 1); return 0;
}
static LONG second(void)                             /* B */
{
    struct TaskContext *c = NULL; struct Library *l = NULL; if (what == 't' && whose && !(c = BeginTaskContext(whose, 0))) fault = __LINE__; if (what == 'h' || what == 'o' || what == 'l') { if (!(l = OpenLibrary(ONE, 0))) fault = __LINE__; if (what != 'o' && l) { CloseLibrary(l); l = NULL; } }
    ready = 1; until(&go, 1); right = whole(block); ready = 2; until(&go, 2); right |= whole(block) << 1;
    if (what == 'l') { struct Library *std = OpenLibrary("stdc.library", 0); BYTE n; if (std) { Forbid(); n = FORBIDS(); Free(std, block); if (n != FORBIDS()) fault = __LINE__; Permit(); CloseLibrary(std); } else fault = __LINE__; }
    ready = 3; if (what == 'l') until(&go, 3); if (l) CloseLibrary(l); if (c) EndTaskContext(c, FALSE); return 0;
}
static void one(BPTR seg, int loud)
{
    IPTR a, before; int b = what == 'h' || what == 'o' || what == 'c' || what == 'k' || what == 'w' || what == 't' || what == 'l', stays = what == 'o' || what == 'c' || what == 'm', wb = 0; struct Library *l; quiet(); before = AvailMem(MEMF_ANY); block = NULL; go = ready = right = 0;
    if (what == 'n') {
        if (!(l = OpenLibrary(TWO, 0))) { fault = __LINE__; return; } block = Two(l); right = whole(block); unload(ONE); churn(); right = right && whole(block); CloseLibrary(l); if (loud) say(S("   giveone unloaded, givetwo there: block %s\n"), S(right ? "whole" : "LOST")); unload(TWO); quiet(); if (loud) say(S("   givetwo unloaded: %id bytes missing\n"), before - AvailMem(MEMF_ANY)); return; }
    if (what == 'p') { int k; for (k = 0; k < 10; k++) { a = AvailMem(MEMF_ANY); if (!begin(seg, "3\n")) { fault = __LINE__; return; } Wait(SIGBREAKF_CTRL_F); quiet(); each[k] = a - AvailMem(MEMF_ANY); }
        if (loud) { say(S("   the library stays, each program:")); for (k = 0; k < 10; k++) say(S(" %id"), each[k]); say(S("\n")); } unload(ONE); quiet(); if (loud) say(S("   unloaded: %id bytes missing\n"), before - AvailMem(MEMF_ANY)); return; }
    if (what == 'q' || what == 'y' || what == 'v') {
        int n, w1, w2, h; if (!loud) return; old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
        for (n = 1; n < 60 && !fault; n++) {
            quiet(); before = AvailMem(MEMF_ANY); if (!begin(seg, what == 'v' ? "3\n" : "4\n")) { fault = __LINE__; break; } Wait(SIGBREAKF_CTRL_F); quiet(); hit = 0; block = NULL; ready = go = 0; left = n; if (!begin(seg, "1\n")) { fault = __LINE__; break; }
            until(&ready, 1); left = 0; h = hit; churn(); w1 = whole(block); unload(ONE); churn(); w2 = whole(block); go = 1; Wait(SIGBREAKF_CTRL_F); quiet();
            if (!opened) say(S("   allocation %id fails: not opened, %id bytes missing\n"), (IPTR)n, before - AvailMem(MEMF_ANY));
            else if (what == 'v') say(S(h ? "   allocation %id fails: opened; no block; A ended, unloaded: %id bytes missing\n" : "   %id: none fails: opened; no block; A ended, unloaded: %id bytes missing\n"), (IPTR)n, before - AvailMem(MEMF_ANY));
            else say(S(h ? "   allocation %id fails: opened; A lives; library loaded: block %s, unloaded: %s; A ended: %id bytes missing\n" : "   %id: none fails: opened; A lives; library loaded: block %s, unloaded: %s; A ended: %id bytes missing\n"), (IPTR)n, S(w1 ? "whole" : "LOST"), S(w2 ? "whole" : "LOST"), before - AvailMem(MEMF_ANY));
            if (!h) break; }
        SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); return; }
    if (what == 's' || what == 'd') {
        int k, w = 1, n = 0; if (!loud) return; old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
        if (what == 'd') { quiet(); before = AvailMem(MEMF_ANY); if (!begin(seg, "4\n")) fault = __LINE__; Wait(SIGBREAKF_CTRL_F); quiet(); hit = pready = pgo = 0; left = start_at; if (!begin(seg, "7\n")) { fault = __LINE__; return; } until(&pready, 1); left = 0; n = hit; churn(); unload(ONE); quiet(); say(S("   P lives, allocation %id %s: %s; "), (IPTR)start_at, S(n ? "failed" : "did not come"), S(popened ? "opened" : "not opened")); say(S("block %s, library unloaded: %id bytes missing\n"), S(!popened ? "none" : whole(pblock) ? "whole" : "LOST"), before - AvailMem(MEMF_ANY)); }
        for (k = 0, n = 0; k < 10 && !fault; k++) { a = AvailMem(MEMF_ANY); block = NULL; ready = go = 0; if (!begin(seg, "4\n")) { fault = __LINE__; break; } Wait(SIGBREAKF_CTRL_F); quiet(); hit = 0; left = what == 's' ? start_at : 0; opened = 0; if (!begin(seg, what == 's' ? "1\n" : "8\n")) { fault = __LINE__; break; }
            if (what == 's') until(&ready, 1); else Wait(SIGBREAKF_CTRL_F); left = 0; n += hit; unload(ONE); churn(); if (what == 's') { if (opened) w &= whole(block); go = 1; Wait(SIGBREAKF_CTRL_F); } quiet(); each[k] = a - AvailMem(MEMF_ANY); }
        say(S("   each round:")); for (k = 0; k < 10; k++) say(S(" %id"), each[k]);
        if (what == 's') { say(S("\n   the allocation failed %id times, last time %s, "), (IPTR)n, S(opened ? "opened" : "not opened")); say(S("blocks %s while A lived\n"), S(w ? "whole" : "LOST"), 0); }
        else { w = whole(pblock); a = before - AvailMem(MEMF_ANY); pgo = 1; Wait(SIGBREAKF_CTRL_F); quiet(); say(S("\n   P's block %s; bytes missing with P there %id, "), S(popened ? w ? "whole" : "LOST" : "none"), a); say(S("after P's end %id\n"), before - AvailMem(MEMF_ANY), 0); }
        SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); return; }
    if (what == 'i') {
        int n; if (!loud) return; old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
        for (n = start_at; n < 60 && !fault; n++) { quiet(); before = AvailMem(MEMF_ANY); hit = loaded = 0; where = 0; left = n; if (!begin(seg, "6\n")) { fault = __LINE__; break; } Wait(SIGBREAKF_CTRL_F); left = 0; quiet(); say(S("   %id: %id bytes fail: %s, %id bytes missing\n"), (IPTR)n, where, S(loaded ? "opened" : "not opened"), before - AvailMem(MEMF_ANY)); if (!hit) break; }
        SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); return; }
    if (what == 'z' || what == 'j') {
        int n, w, none = 0, good = 0, bad = 0; IPTR most = 0; if (!loud) return; old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
        for (n = start_at; n < 400 && !fault; n++) {
            quiet(); before = AvailMem(MEMF_ANY); hit = loaded = module = 0; left = n; if (!begin(seg, "5\n")) { fault = __LINE__; break; } Wait(SIGBREAKF_CTRL_F); left = 0; loader = victim = NULL; quiet(); if (!hit) break; if (!loaded) { none++; unload(ONE); continue; }
            block = NULL; ready = go = 0; if (!begin(seg, "1\n")) { fault = __LINE__; break; } until(&ready, 1); if (!block) { none++; go = 1; Wait(SIGBREAKF_CTRL_F); unload(ONE); continue; }
            unload(ONE); churn(); w = whole(block); go = 1; Wait(SIGBREAKF_CTRL_F); quiet(); a = before - AvailMem(MEMF_ANY); if ((LONG)a > (LONG)most) most = a; say(S("   %id: %id bytes fail: block %s, A ended: %id bytes missing\n"), (IPTR)n, where, S(w ? "whole" : "LOST"), a); if (w) good++; else { bad++; say(S("   allocation %id of the loading fails: loaded; A lives, unloaded: block LOST\n"), (IPTR)n); } }
        say(S("   %id allocations of the loading: no library or no block %id, block whole while A lives %id, LOST %id; most that stayed after A's end %id\n"), (IPTR)(n - 1), (IPTR)none, (IPTR)good, (IPTR)bad, most);
        SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); return; }
    if (what == 'f') {
        int n, w1, w2, h; if (!loud) return; old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
        for (n = 1; n < 60; n++) {
            if (!begin(seg, "3\n")) { fault = __LINE__; break; } Wait(SIGBREAKF_CTRL_F); quiet(); before = AvailMem(MEMF_ANY); hit = 0; block = NULL; left = n; if (!begin(seg, "1\n")) { fault = __LINE__; break; } Wait(SIGBREAKF_CTRL_F); left = 0; h = hit; quiet(); churn(); w1 = whole(block);
            unload(ONE); churn(); w2 = whole(block); quiet(); if (loud) { if (!opened) say(S("   allocation %id fails: not opened, %id bytes missing\n"), (IPTR)n, before - AvailMem(MEMF_ANY)); else say(S(h ? "   allocation %id fails: opened; library loaded: block %s, unloaded: %s, %id bytes missing\n" : "   %id: none fails: opened; library loaded: block %s, unloaded: %s, %id bytes missing\n"), (IPTR)n, S(w1 ? "whole" : "LOST"), S(w2 ? "whole" : "LOST"), before - AvailMem(MEMF_ANY)); }
            if (!h) break; }
        SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); return; }
    if (b && what != 't') { if (!begin(seg, "2\n")) { fault = __LINE__; return; } until(&ready, 1); wb = 1; SetSignal(0, SIGBREAKF_CTRL_F); }
    if (!begin(seg, "1\n")) { fault = __LINE__; return; } if (what == 'r') Delay(25); else Wait(SIGBREAKF_CTRL_F); quiet(); churn();
    if (what == 'g' || what == 'e') { if (loud) { int k; say(S("   A alive, each round:")); for (k = 0; k < 10; k++) say(S(" %id"), each[k]); quiet(); say(S("\n   after A's end: %id bytes missing\n"), before - AvailMem(MEMF_ANY)); } return; }
    if (b) { go = 1; until(&ready, 2); if (loud) say(S("   A ended, library loaded: block %s\n"), S(right & 1 ? "whole" : "LOST")); }
    if (what == 'm') { right = whole(block); if (loud) say(S("   A ended, library loaded and keeps it: block %s\n"), S(right ? "whole" : "LOST")); }
    if (!stays || what == 'm') unload(ONE); quiet(); if (b) churn();
    if (b) { a = before - AvailMem(MEMF_ANY); go = 2; until(&ready, 3); if (what == 'l') { quiet(); if (loud) say(S("   freed by B, who goes on: %id bytes missing\n"), before - AvailMem(MEMF_ANY)); go = 3; } Wait(SIGBREAKF_CTRL_F); quiet(); if (loud) say(S("   %s, B there: block %s\n"), S(stays ? "library loaded" : "library unloaded"), S(right & 2 ? "whole" : "LOST")); if (stays) unload(ONE); quiet(); }
    if (loud) say(S("   all ended and unloaded: %id bytes missing\n"), before - AvailMem(MEMF_ANY));
}
static LONG run(char *args, ULONG length)
{
    static const char *const lib[3] = { "stdc.library", "stdcio.library", "posixc.library" }; struct Library *keep[3], *l; BPTR seg; int i, big;
    if (args[0] == '3') { if ((l = OpenLibrary(ONE, 0))) CloseLibrary(l); return 0; }      /* loads it and ends: holds nothing */
    if (args[0] == '4') { if ((l = OpenLibrary(ONE, 0))) { Stock(l, SIZE); CloseLibrary(l); } return 0; }   /* the same, and has the library take a block and close its stdc */
    if (args[0] == '5') { loader = FindTask("Lib & Dev Loader Daemon"); victim = FindTask(NULL); l = OpenLibrary(ONE, 0); victim = loader = NULL; if (l) { Stock(l, SIZE); loaded = 1; CloseLibrary(l); } return 0; }
    if (args[0] == '6') { victim = FindTask(NULL); l = OpenLibrary("stdc.library", 0); victim = NULL; loaded = l != NULL; if (l) CloseLibrary(l); return 0; }
    if (args[0] == '7') return patient(); if (args[0] == '8') { if ((l = OpenLibrary(ONE, 0))) { Stocked(l); CloseLibrary(l); } return 0; }
    if (args[0] == '1') return first(); if (args[0] == '2') return second();
    me = FindTask(NULL); if (!(seg = Cli()->cli_Module)) return 20; code = seg;                 /* our own code: A, B and we share it */
    TaskResBase = OpenResource("task.resource"); if (!TASKRES_HASOWNERS(TaskResBase)) TaskResBase = NULL;
    for (i = 0; i < 3; i++) keep[i] = OpenLibrary(lib[i], 0);
    for (i = 0; args[i] > ' '; i++) {
        if (args[i] >= '0' && args[i] <= '9') continue; for (start_at = 0, big = i + 1; args[big] >= '0' && args[big] <= '9'; big++) start_at = start_at * 10 + args[big] - '0'; if (!start_at) start_at = 1;
        big = args[i] < 'a'; what = big ? args[i] + 32 : args[i]; fault = 0;
        if (big && (l = OpenLibrary(ONE, 0))) CloseLibrary(l); one(seg, 0);      /* once before, so that what stays for good is there */
        if (fault) say(S("   fault in the round before, line %id\n"), (IPTR)fault); fault = 0;
        if (big && (l = OpenLibrary(ONE, 0))) CloseLibrary(l); { char n[2] = { args[i], 0 }; say(S("%s:\n"), S(n)); } one(seg, 1); if (fault) say(S("   FAULT in line %id: no result\n"), (IPTR)fault);
    }
    for (i = 0; i < 3; i++) if (keep[i]) CloseLibrary(keep[i]); return 0;
}
