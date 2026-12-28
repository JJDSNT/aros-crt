/* Original project material, MIT licence. The last block freed, the last holders gone and the library unloaded, at the same moment. usage: hrace ROUNDS MODE...
 * Actors, each a process of its own that waits at a barrier without giving up its CPU. Each works in the name of a new owner in each round.
 *   A  opened giveone.library, has its block and has closed it.   At the barrier: looks at the block, frees it, and its owner ends
 *   C  opened and closed it: a holder without a block.            Its owner ends
 *   D  RemLibrary()
 *   E  opens the library, whether it is there or not, gets a block, looks at it, closes, frees it, and its owner ends
 * Modes: a  A, C, D together     e  A, C, D, E together     f  as a, but A does not free: the block has to go with him
 *        n  as e, but the opening of E and the unloading exclude each other: without that AROS itself fails on several CPUs (F86; see r, g)
 *        r  only openings and unloading, no blocks: also where there are no owners. An opening may never be refused, the file is there
 *        g  as r, but E also gets a block from the library, and gives it back to it before he closes it
 *        v  as r, with FindName() and Remove() of exec watched, the same on every system: how long is it from the moment E's OpenLibrary() has found the
 *           library in the list until exec looks for it again to open it (the window), and where in it does the removal by D fall?
 *        q  as v, but A and C work in no new name, so nothing ends beside E and D: is the window longer because of the way, or because others are at work?
 *        h, i  as g, e, but E waits for D, and if the library is not in the list then, though he has opened it, he counts that and does not touch it: are all crashes gone then?
 *        j, k  the control of h, i: E waits and counts in the same way, and uses the library all the same
 *        u  as a, but there is no memory to note A or C when they open the library (both open it at about the same time): A's block has to be whole, and
 *           all memory comes back when he frees it
 * "log" after the modes: AllocMem() and FreeMem() are noted, and what was allocated in a mode and is still there at its end is shown: size, who, for what
 *        d  as a, but each on whatever CPU the system gives it
 *        s  control: one after another; no overlap may be reported      w  wrong case: a block is looked at when its last holder and the library have gone
 * Each starts after a delay of its own that goes through all combinations, so that each comes first, last and in the middle.
 * Reported: rounds in which all acted at the same time by one clock, which of them ended last, blocks lost, bytes that stay. */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
#include <proto/kernel.h>
APTR KernelBase;
#define ONE "giveone.library"
#define SIZE 3000
/* vectors of a library with one base take their arguments as C does */
#define VEC(b, lvo, type) ((type)__AROS_GETVECADDR(b, lvo))
#define A_ 0
#define C_ 1
#define D_ 2
#define E_ 3
APTR TaskResBase; static struct Task *me; static volatile int at_gate, gate, stop, mode, actors, turn, lost, fault, refused, listed, owners, watched, guard, plain, done[4]; static volatile IPTR from[4], to[4]; static volatile int spin[4], cpu[4]; static UBYTE *volatile block; static ULONG bit;
static struct Library *std; static APTR old_find, old_remove; static struct Task *volatile opener, *volatile remover; static volatile IPTR looked[2], found_at, gone_at; static volatile IPTR own_call; static volatile int own_n, starting; static volatile int round_seen; static volatile int looks, opened_gone; static struct SignalSemaphore apart_sem;
/* A process inherits the CPUs of who starts it, unless NP_Affinity says otherwise: a mask that becomes the system's */
static void *on(int n) { void *m = KrnAllocCPUMask(); if (m) KrnGetCPUMask(n, m); return m; }
static inline IPTR now(void)
{
#if defined(__aarch64__)
    IPTR v; __asm volatile("isb\n mrs %0, cntvct_el0" : "=r"(v)); return v;
#elif defined(__x86_64__)
    ULONG a, d; __asm volatile("rdtsc" : "=a"(a), "=d"(d)); return ((IPTR)d << 32) | a;
#else
    return 0;
#endif
}
static AROS_LH2(struct Node *, look, AROS_LHA(struct List *, list, A0), AROS_LHA(CONST_STRPTR, name, A1), struct ExecBase *, SysBase, 46, Exec)
{ AROS_LIBFUNC_INIT struct Node *n; int mine = list == &SysBase->LibList && FindTask(NULL) == opener; if (mine && looks == 1) looked[1] = now(); n = AROS_CALL2(struct Node *, old_find, AROS_LCA(struct List *, list, A0), AROS_LCA(CONST_STRPTR, name, A1), struct ExecBase *, SysBase);
  if (mine) { if (!looks) { found_at = now(); looked[0] = (IPTR)n; } looks++; } return n; AROS_LIBFUNC_EXIT }
static AROS_LH1(void, leave, AROS_LHA(struct Node *, node, A1), struct ExecBase *, SysBase, 42, Exec)
{ AROS_LIBFUNC_INIT if (FindTask(NULL) == remover && node->ln_Type == NT_LIBRARY) gone_at = now(); AROS_CALL1NR(void, old_remove, AROS_LCA(struct Node *, node, A1), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
#define NOTES 4096
static struct note { volatile APTR at; int seen; IPTR size; APTR place, above; int round; char who[16]; } *notes; static APTR old_alloc, old_free; static volatile int logging, full;
static AROS_LH2(APTR, takes, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT APTR m = AROS_CALL2(APTR, old_alloc, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase);
  if (logging && m) { int i; for (i = 0; i < NOTES; i++) if (!notes[i].at && __sync_bool_compare_and_swap(&notes[i].at, NULL, m)) { const char *n = FindTask(NULL)->tc_Node.ln_Name; int k; notes[i].size = size; notes[i].place = __builtin_return_address(0); notes[i].round = round_seen; for (k = 0; k < 15 && n && n[k]; k++) notes[i].who[k] = n[k]; notes[i].who[k] = 0; break; } if (i == NOTES) full = 1; }
  return m; AROS_LIBFUNC_EXIT }
static AROS_LH2(void, gives, AROS_LHA(APTR, m, A1), AROS_LHA(IPTR, size, D0), struct ExecBase *, SysBase, 35, Exec)
{ AROS_LIBFUNC_INIT if (logging) { int i; for (i = 0; i < NOTES; i++) if (notes[i].at == m) { notes[i].at = NULL; break; } } AROS_CALL2NR(void, old_free, AROS_LCA(APTR, m, A1), AROS_LCA(IPTR, size, D0), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
/* the size of lddemon's struct LDHolderNote: a client and two pointers. (Its struct LDHolder has the size of a context, which A and C need.) */
static APTR rich; static volatile int denied;
static AROS_LH2(APTR, poor, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT if (size == sizeof(struct OwnerClient) + 2 * sizeof(APTR)) { const char *n = FindTask(NULL)->tc_Node.ln_Name; if (n && n[0] == 'h' && n[1] == 'r' && n[5] == ' ' && (n[6] == 'A' || n[6] == 'C')) { __sync_fetch_and_add(&denied, 1); return NULL; } }
  return AROS_CALL2(APTR, rich, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
static int whole(UBYTE *m) { int i; if (!m) return 0; for (i = 0; i < SIZE; i++) if (m[i] != (UBYTE)(i * 7)) return 0; return 1; }
static void fill(UBYTE *m) { int i; if (m) for (i = 0; i < SIZE; i++) m[i] = i * 7; }
static int there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, ONE); Permit(); return l != NULL; }
static void unload(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, ONE); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); }
static void *give(struct Library *l) { return VEC(l, 5, void *(*)(int))(SIZE); }
static void release(void *m) { extern void crtfree(void *, void *, void *); crtfree(m, std, __AROS_GETVECADDR(std, 325)); }
#if defined(__x86_64__)
asm(".text\ncrtfree:\n movq %rsi,%r11\n jmp *%rdx\n");
#elif defined(__aarch64__)
asm(".text\n.align 2\ncrtfree:\n mov x16,x1\n br x2\n");
#endif
static void pass(int who, int round)                 /* the barrier */
{
    int i; __sync_fetch_and_add(&at_gate, 1); while (gate != round) if (stop) return;
    if (mode == 's') while (turn != who) ; else for (i = spin[who]; i > 0; i--) __asm volatile("nop");
    cpu[who] = KrnGetCPUNumber(); from[who] = now();
}
static void passed(int who) { to[who] = now(); if (mode == 's') turn = who + 1; done[who] = 1; Signal(me, bit); }
static volatile int round_now;
static void actor(void)
{
    int who = FindTask(NULL)->tc_Node.ln_Name[6] - 'A', round; if (who > 0) who--;           /* hrace A, C, D, E */
    for (round = 1; ; round++) {
        struct TaskContext *c = NULL; struct Library *l; UBYTE *m = NULL;
        while (round_now != round) { if (stop) goto out; Wait(SIGBREAKF_CTRL_E); }
        if (owners && who != D_ && !(mode == 'q' && who != E_) && !(c = BeginTaskContext(NULL, TOK_RUN))) fault = __LINE__;
        if ((who == A_ && !plain) || who == C_) { if (!(l = OpenLibrary(ONE, 0))) fault = __LINE__; else { if (who == A_) { fill(m = give(l)); block = m; if (!m) fault = __LINE__; } CloseLibrary(l); } }
        pass(who, round); if (stop) { if (c) EndTaskContext(c, FALSE); goto out; }
        if (who == D_) { if (watched) remover = FindTask(NULL); if (mode == 'n') ObtainSemaphore(&apart_sem); unload(); if (mode == 'n') ReleaseSemaphore(&apart_sem); remover = NULL; }
        if (who == A_ && !plain) { if (!whole(m)) lost++; if (m && mode != 'f' && mode != 'w') release(m); }
        if (who == E_) { int gone0 = opened_gone; if (mode == 'n') ObtainSemaphore(&apart_sem); if (watched && owners) { IPTR q = now(); struct TaskContext *x = CurrentTaskContext(FALSE); IPTR z = now(); own_call += z - q; own_n++; starting = x ? x->tcx_Program : -1; } if (watched) opener = FindTask(NULL); l = OpenLibrary(ONE, 0); opener = NULL; if (mode == 'n') ReleaseSemaphore(&apart_sem); if (!l) { refused++; if (there()) listed++; } else { if (guard) while (!done[D_] && !stop) __asm volatile("nop"); if (guard && !there()) opened_gone++; } if (!l || (opened_gone != gone0 && (mode == 'h' || mode == 'i'))) ; else if (plain) { if (mode == 'g' || mode == 'h' || mode == 'j') { fill(m = give(l)); if (!whole(m)) lost++; if (m) VEC(l, 7, void (*)(void *))(m); } CloseLibrary(l); } else { fill(m = give(l)); CloseLibrary(l); if (!whole(m)) lost++; if (m) release(m); } }
        if (c) EndTaskContext(c, FALSE);
        passed(who);
    }
out: Forbid(); done[who] = 2; Signal(me, bit);
}
static void churn(void) { APTR a[40]; int i, k; for (i = 0; i < 40; i++) if ((a[i] = AllocMem(i & 1 ? 66000 : SIZE + 64, MEMF_ANY))) for (k = 0; k < (i & 1 ? 66000 : SIZE + 64) / 4; k++) ((ULONG *)a[i])[k] = 0xEEEEEEEE; for (i = 0; i < 40; i++) if (a[i]) FreeMem(a[i], i & 1 ? 66000 : SIZE + 64); }
static IPTR quiet(void) { IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0; for (i = 0; i < 60 && same < 5; i++) { Delay(1); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; } return b; }
static int all(int v) { int i; for (i = 0; i < actors; i++) if (done[i] < v) return 0; return 1; }
static LONG run(char *args, ULONG length)
{
    static const char *const names[4] = { "hrace A", "hrace C", "hrace D", "hrace E" }; static const int step[5] = { 0, 300, 1200, 5000, 20000 };
    int rounds = 0, i, r, over, last[4], used[4], cpus, n, apart, pair[3], wn, win, rel_n, before_n; IPTR took[4], wsum, rel; IPTR before, after, start, longest; struct Task *t[4]; BYTE sig;
    while (*args >= '0' && *args <= '9') rounds = rounds * 10 + *args++ - '0'; while (*args == ' ') args++;
    InitSemaphore(&apart_sem); me = FindTask(NULL); TaskResBase = OpenResource("task.resource"); KernelBase = OpenResource("kernel.resource"); owners = TASKRES_HASOWNERS(TaskResBase) != 0;
    cpus = KrnGetCPUCount(); say(S("%id CPUs, this process on %id\n"), (IPTR)cpus, (IPTR)KrnGetCPUNumber());
    if (!(std = OpenLibrary("stdc.library", 0)) || (sig = AllocSignal(-1)) < 0) return 20; bit = 1UL << sig;
    { const char *q = args; while (*q > ' ') q++; if (q[0] == ' ' && q[1] == 'l') { if (!(notes = AllocMem(NOTES * sizeof(*notes), MEMF_ANY | MEMF_CLEAR))) return 20; old_alloc = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(takes, Exec, 33)); old_free = SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, AROS_SLIB_ENTRY(gives, Exec, 35)); } }
    for (; *args > ' '; args++) {
        char m[2] = { *args, 0 };
        mode = *args; watched = mode == 'v' || mode == 'q'; guard = mode >= 'h' && mode <= 'k'; plain = mode == 'r' || mode == 'g' || watched || mode == 'h' || mode == 'j'; actors = mode == 'e' || mode == 'i' || mode == 'k' || mode == 'n' || plain ? 4 : 3; if (!owners && !plain) { say(S("no owners here: only r and g\n")); return 5; } stop = gate = round_now = lost = refused = listed = fault = over = n = 0; longest = 0; for (i = 0; i < 4; i++) last[i] = done[i] = 0;
        for (i = 0; i < 4; i++) used[i] = 0;
        for (i = 0; i < actors; i++) if (!(t[i] = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)actor, NP_Name, (IPTR)names[i], NP_StackSize, 65536, mode == 'd' || cpus < 4 ? TAG_IGNORE : NP_Affinity, mode == 'd' || cpus < 4 ? 0 : (IPTR)on((i + 1) % 4), TAG_DONE))) { say(S("no process\n")); return 20; }
        before = 0; opened_gone = wn = win = rel_n = before_n = 0; rel = wsum = 0;
        if (watched) { old_find = SetFunction((struct Library *)SysBase, -46 * LIB_VECTSIZE, AROS_SLIB_ENTRY(look, Exec, 46)); old_remove = SetFunction((struct Library *)SysBase, -42 * LIB_VECTSIZE, AROS_SLIB_ENTRY(leave, Exec, 42)); }
        denied = 0; if (mode == 'u') rich = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
        for (r = 1; r <= rounds + 20 && !fault; r++) {
            IPTR a = 0, b = ~(IPTR)0; int w, x;
            if (r == 21) { unload(); before = quiet(); if (notes) { for (i = 0; i < NOTES; i++) notes[i].at = NULL, notes[i].seen = 0; logging = 1; } opened_gone = wn = win = rel_n = before_n = 0; rel = wsum = 0; lost = refused = listed = over = n = apart = pair[0] = pair[1] = pair[2] = 0; for (i = 0; i < 4; i++) last[i] = took[i] = 0; }     /* 20 rounds first, so that what stays for good is there */
            round_seen = r; looks = 0; gone_at = found_at = 0; at_gate = turn = 0; for (i = 0, x = r; i < 4; i++, x /= 5) { spin[i] = step[x % 5]; done[i] = 0; }
            if (mode == 'u') { struct Library *l = OpenLibrary(ONE, 0); if (l) CloseLibrary(l); else fault = __LINE__; }
            round_now = r; __sync_synchronize(); for (i = 0; i < actors; i++) Signal(t[i], SIGBREAKF_CTRL_E);
            for (i = 0; i < 1000 && at_gate < actors; i++) Delay(1); if (at_gate < actors) { fault = 9000 + at_gate; break; }
            gate = r; for (i = 0; !all(1) && i < 1000; i++) Delay(1); if (!all(1)) { fault = 9100; break; }
            for (i = w = 0; i < actors; i++) { if (from[i] > a) a = from[i]; if (to[i] < b) b = to[i]; if (to[i] > to[w]) w = i; }
            #define MEET(x, y) (from[x] < to[y] && from[y] < to[x])
            pair[0] += MEET(A_, C_); pair[1] += MEET(A_, D_); pair[2] += MEET(C_, D_); if (cpu[0] != cpu[1] && cpu[0] != cpu[2] && cpu[1] != cpu[2]) apart++; for (i = 0; i < actors; i++) took[i] += to[i] - from[i], used[i] |= 1 << cpu[i];
            if (watched && looks > 1 && looked[0]) { wn++; wsum += looked[1] - found_at; if (gone_at) { if (gone_at > found_at) { rel_n++; rel += gone_at - found_at; if (gone_at < looked[1]) win++; } else before_n++; } }
            if (a < b) { over++; if (b - a > longest) longest = b - a; } last[w]++; n++;
            if (mode == 'w') { unload(); churn(); if (!whole(block)) lost++; }
        }
        if (mode == 'u') SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, rich);
        unload(); after = quiet(); if (notes) { for (i = 0; i < NOTES; i++) notes[i].seen = notes[i].at != NULL; }                              /* the actors are still there, as at the beginning */
        stop = 1; for (i = 0; i < actors; i++) Signal(t[i], SIGBREAKF_CTRL_E); for (i = 0; !all(2) && i < 300; i++) Delay(1);
        quiet(); logging = 0;
        say(S("%s: %id rounds, all at the same time in %id; last was A %id, C %id, D %id, E %id\n"), S(m), (IPTR)n, (IPTR)over, (IPTR)last[0], (IPTR)last[1], (IPTR)last[2], (IPTR)last[3]);
        say(S("   CPUs used (bits) A %id, C %id, D %id, E %id\n"), (IPTR)used[0], (IPTR)used[1], (IPTR)used[2], (IPTR)used[3]);
        say(S("   A, C, D on three CPUs %id; A meets C %id, A meets D %id, C meets D %id; mean time of A %id, C %id, D %id, E %id\n"), (IPTR)apart, (IPTR)pair[0], (IPTR)pair[1], (IPTR)pair[2], took[0] / n, took[1] / n, took[2] / n, took[3] / n);
        if (watched) { SetFunction((struct Library *)SysBase, -46 * LIB_VECTSIZE, old_find); SetFunction((struct Library *)SysBase, -42 * LIB_VECTSIZE, old_remove);
            say(S("   E found it at once in %id rounds; from there until exec looks again: mean %id. D removed it later than E found it %id times, mean %id after; inside the window %id. CurrentTaskContext() itself: mean %id; the task is a program that starts: %id\n"), (IPTR)wn, wn ? wsum / wn : 0, (IPTR)rel_n, rel_n ? rel / rel_n : 0, (IPTR)win, own_n ? own_call / own_n : 0, (IPTR)starting); }
        if (mode == 'u') say(S("   A and C could not be noted %id times, in %id rounds and the 20 before\n"), (IPTR)denied, (IPTR)n);
        if (guard) say(S("   opened, but not in the list any more: %id\n"), (IPTR)opened_gone);
        say(S("   blocks lost %id, openings refused %id (the library still in the list then: %id), bytes that stay %id, library there %id"), (IPTR)lost, (IPTR)refused, (IPTR)listed, before - after, (IPTR)there()); if (fault) say(S(", FAULT %id: no result"), (IPTR)fault); say(S("\n"));
        if (notes) { IPTR sum = 0; int shown = 0; for (i = 0; i < NOTES; i++) if (notes[i].seen) { sum += notes[i].size; if (shown++ < 12) say(S("   still there: %id bytes, round %id, by %s, called from %id; after the actors have ended: %s\n"), notes[i].size, (IPTR)notes[i].round, S(notes[i].who), (IPTR)notes[i].place, S(notes[i].at ? "STILL THERE" : "freed")); } say(S("   SetTaskStorageSlot() begins at %id\n"), (IPTR)__AROS_GETVECADDR(TaskResBase, 16)); say(S("   log: %id allocations, %id bytes still there%s\n"), (IPTR)shown, sum, S(full ? "; THE LOG WAS FULL" : "")); }
        if (fault) return 20;
    }
    if (notes) { SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old_alloc); SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, old_free); FreeMem(notes, NOTES * sizeof(*notes)); }
    FreeSignal(sig); CloseLibrary(std); return 0;
}
