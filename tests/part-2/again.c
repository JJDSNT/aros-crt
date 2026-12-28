/* Original project material, MIT licence. A library closes its C library and opens it again, and stays loaded (givethree). usage: again CASE...
 *   k  control: two blocks from one opening. Ten rounds: a program opens the library and ends, the library is unloaded. Missing bytes of each round
 *   s  the same, but the setup closes and opens stdc between the two blocks
 *   f  as s, but A frees the first block                 g  as s, but A frees the second: which of the two memories is it that stays?
 *   h  as s, one round: A opens the library AFTER the first memory was closed and lives on; the library is unloaded; are both blocks whole?
 *   i  another program, with a stdc of its own, loads the library, whose setup closes and opens stdc, and ends. Then A opens it: is the block of the first memory, given to A only now, whole?
 *   l  as i, but that program has no stdc of its own
 *   j  as i, but that other program lives on
 *   c  the library is loaded, B has it open. A calls it, and in that call it closes and opens stdc and takes a block. A ends. Is the block whole for B?
 *   u  as c, then the library is unloaded, while B lives on. Is the block whole? And does all come back after B?
 *   x  as u, but the library names itself when it opens stdc in A's call
 *   v  control for u: as n, then unloaded
 *   m  as c, then B calls the library, which takes another block through what it opened in A's call. May crash
 *   w  control: the block is of A's own malloc(), A closes stdc and ends. It HAS to be reported lost where a run has its own memory, or this program sees nothing
 *   n  control for c and m: A calls it, and it takes a block without closing anything */
#include "probe.h"
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
#define Block(b, w) CALL(b, 5, UBYTE *(*)(int))(w)
#define Again(b) CALL(b, 6, int (*)(void))()
#define More(b, n) CALL(b, 7, UBYTE *(*)(int))(n)
#define AgainNamed(b) CALL(b, 8, int (*)(void))()
#define LIB "givethree.library"
#define SIZE 20000
static struct Task *me; static volatile char what; static UBYTE *volatile block[2]; static APTR volatile where; static volatile int go, ready, fault, right;
static void over(LONG rc, IPTR data) { Signal(me, SIGBREAKF_CTRL_F); }
static int whole(UBYTE *m) { int i; if (!m) return 0; for (i = 0; i < SIZE; i++) if (m[i] != (UBYTE)(i * 7)) return 0; return 1; }
static void quiet(void) { IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0; for (i = 0; i < 60 && same < 4; i++) { Delay(2); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; } }
static void churn(void) { static APTR a[300]; static const int size[3] = { SIZE + 64, 66000, 4200 }; int i, k; for (i = 0; i < 300; i++) if ((a[i] = AllocMem(size[i % 3], MEMF_ANY))) for (k = 0; k < size[i % 3] / 4; k++) ((ULONG *)a[i])[k] = 0xEEEEEEEE; for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], size[i % 3]); }
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, LIB); Permit(); return l; }
static void unload(void) { struct Library *l; int i; for (i = 0; i < 20 && there(); i++) { Forbid(); l = there(); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); Delay(2); } if (there()) fault = __LINE__; }
static BOOL begin(BPTR seg, const char *role) { SetSignal(0, SIGBREAKF_CTRL_F); if (CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, FALSE, NP_StackSize, 65536, NP_Name, (IPTR)"again", NP_ExitCode, (IPTR)over, NP_Arguments, (IPTR)role, NP_Cli, TRUE, TAG_DONE)) return TRUE; fault = __LINE__; return FALSE; }
static void until(volatile int *v, int n) { int i; for (i = 0; i < 300 && *v < n; i++) Delay(1); if (*v < n) fault = __LINE__; }
static LONG first(void)                 /* A */
{
    struct Library *l = OpenLibrary(LIB, 0); if (!l) { fault = __LINE__; return 20; }
    if (what == 'c' || what == 'm' || what == 'u' || what == 'x') { if (!(what == 'x' ? AgainNamed(l) : Again(l))) fault = __LINE__; block[0] = More(l, SIZE); } else if (what == 'w') { struct Library *std = OpenLibrary("stdc.library", 0); int i; if (std) { block[0] = CALL(std, 326, UBYTE *(*)(IPTR))(SIZE); for (i = 0; i < SIZE; i++) block[0][i] = i * 7; CloseLibrary(std); } } else if (what == 'n' || what == 'v') block[0] = More(l, SIZE); else { block[0] = Block(l, 0); block[1] = Block(l, 1); if (what == 'f' || what == 'g') { struct Library *std = OpenLibrary("stdc.library", 0); if (std) { CALL(std, 325, void (*)(void *))(block[what == 'g']); CloseLibrary(std); } } }
    where = FindTask(NULL); CloseLibrary(l); if (what == 'h' || what == 'i' || what == 'j' || what == 'l') { ready = 1; until(&go, 1); } return 0;
}
static LONG second(void)                /* B */
{
    struct Library *l = OpenLibrary(LIB, 0); UBYTE *m; if (!l) { fault = __LINE__; return 20; } ready = 1; until(&go, 1); right = whole(block[0]);
    if (what == 'u' || what == 'x' || what == 'v') { CloseLibrary(l); ready = 2; until(&go, 2); right |= whole(block[0]) << 1; return 0; }
    if (what == 'm' || what == 'n') { m = More(l, SIZE); churn(); right |= whole(m) << 1; } CloseLibrary(l); return 0;
}
static volatile int loaded, leave;
static LONG third(void)                 /* loads the library, as a C program would */
{
    struct Library *std = what == 'l' ? NULL : OpenLibrary("stdc.library", 0), *l = OpenLibrary(LIB, 0); if (!l || (!std && what != 'l')) fault = __LINE__; if (l) CloseLibrary(l); loaded = 1; if (what == 'j') until(&leave, 1); if (std) CloseLibrary(std); return 0;
}
static LONG run(char *args, ULONG length)
{
    static const char *const lib[3] = { "stdc.library", "stdcio.library", "posixc.library" }; struct Library *keep[3]; struct MsgPort *port = NULL; BPTR seg; IPTR a, before, all; int i, k, w;
    if (args[0] == '1') return first(); if (args[0] == '2') return second(); if (args[0] == '3') return third();
    me = FindTask(NULL); if (!(seg = Cli()->cli_Module)) return 20; for (i = 0; i < 3; i++) keep[i] = OpenLibrary(lib[i], 0);
    for (i = 0; args[i] > ' '; i++) {
        what = args[i]; fault = go = ready = right = 0; if (what == 's' || what == 'h' || what == 'i' || what == 'j' || what == 'l' || what == 'f' || what == 'g') { if ((port = CreateMsgPort())) { port->mp_Node.ln_Name = "again3"; AddPort(port); } }
        say(S("again %lc\n"), (IPTR)what);
        if (what == 'k' || what == 's' || what == 'f' || what == 'g') { if (begin(seg, "1\n")) Wait(SIGBREAKF_CTRL_F); unload(); say(S("   each round:")); for (k = 0; k < 10; k++) { quiet(); a = AvailMem(MEMF_ANY); if (begin(seg, "1\n")) Wait(SIGBREAKF_CTRL_F); unload(); quiet(); say(S(" %id"), a - AvailMem(MEMF_ANY)); } say(S("\n")); }
        else if (what == 'i' || what == 'j' || what == 'l') {
            loaded = leave = 0; for (k = 0; k < 3; k++) if (keep[k]) CloseLibrary(keep[k]); if (begin(seg, "3\n")) { until(&loaded, 1); if (what != 'j') { Wait(SIGBREAKF_CTRL_F); quiet(); }
                if (begin(seg, "1\n")) { until(&ready, 1); churn(); w = whole(block[0]) | whole(block[1]) << 1; go = leave = 1; Delay(25); say(S("   library loaded, A lives: first block %s, second %s\n"), S(w & 1 ? "whole" : "LOST"), S(w & 2 ? "whole" : "LOST")); if (block[0] == block[1]) say(S("   but both are at the same address: the first is GONE and the second lies there\n")); } }
            Delay(25); unload(); for (k = 0; k < 3; k++) keep[k] = OpenLibrary(lib[k], 0);
        }
        else if (what == 'h') { struct Library *l = OpenLibrary(LIB, 0); if (l) CloseLibrary(l); if (begin(seg, "1\n")) { until(&ready, 1); unload(); churn(); w = whole(block[0]) | whole(block[1]) << 1; go = 1; Wait(SIGBREAKF_CTRL_F); if (block[0] == block[1]) say(S("   both at the same address: the first is GONE\n")); say(S("   unloaded, A lives: first block %s, second %s\n"), S(w & 1 ? "whole" : "LOST"), S(w & 2 ? "whole" : "LOST")); } }
        else { quiet(); all = AvailMem(MEMF_ANY); if (begin(seg, "2\n")) { until(&ready, 1); quiet(); before = AvailMem(MEMF_ANY); if (begin(seg, "1\n")) { Wait(SIGBREAKF_CTRL_F); quiet(); a = AvailMem(MEMF_ANY); churn(); go = 1; if (what == 'u' || what == 'x' || what == 'v') { until(&ready, 2); unload(); churn(); go = 2; } Wait(SIGBREAKF_CTRL_F); say(S("   A ended, %id bytes less; library loaded, B there: block %s"), before - a, S(right & 1 ? "whole" : "LOST")); say(S(what == 'c' || what == 'w' ? "\n" : "; unloaded, or a further one: %s\n"), S(right & 2 ? "whole" : "LOST")); } } unload(); if (what == 'u' || what == 'x' || what == 'v') { quiet(); say(S("   all ended and unloaded: %id bytes missing\n"), all - AvailMem(MEMF_ANY)); } }
        if (fault) say(S("   FAULT at line %id\n"), (IPTR)fault); if (port) { RemPort(port); DeleteMsgPort(port); port = NULL; }
    }
    say(S("again done\n")); for (i = 0; i < 3; i++) if (keep[i]) CloseLibrary(keep[i]); return 0;
}
