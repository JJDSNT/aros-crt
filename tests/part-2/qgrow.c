/* Original project material, MIT licence. Rule Q: a loaded library closes its C library and opens it again, over and over (givethree).   qgrow ROUNDS
 *   forgets  takes 100 bytes in each round and never frees them         tidy    takes nothing            unload  after it: is everything back?
 * The first block of the set-up is looked at after every round: it is the library's own, and has to be whole as long as it is loaded */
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
#define More(b, n) CALL(b, 7, UBYTE *(*)(int))(n)
#define Again(b) CALL(b, 6, int (*)(void))()
#define AgainNamed(b) CALL(b, 8, int (*)(void))()
#define LIB "givethree.library"
static int whole(UBYTE *m, int n) { int i; if (!m) return 0; for (i = 0; i < n; i++) if (m[i] != (UBYTE)(i * 7)) return 0; return 1; }
static LONG quiet(void) { IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0; for (i = 0; i < 60 && same < 4; i++) { Delay(2); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; } return b; }
static void churn(void) { static APTR a[200]; static const int size[3] = { 20064, 66000, 4200 }; int i, k; for (i = 0; i < 200; i++) if ((a[i] = AllocMem(size[i % 3], MEMF_ANY))) for (k = 0; k < size[i % 3] / 4; k++) ((ULONG *)a[i])[k] = 0xDEADBEEF; for (i = 0; i < 200; i++) if (a[i]) FreeMem(a[i], size[i % 3]); }
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, LIB); Permit(); return l; }
static LONG round(int mode, int n)
{
    struct Library *l; IPTR m0 = quiet(), m1, m2; int i, k = 0, first = 1, last = 1; static UBYTE *b[1000];
    if (!(l = OpenLibrary(LIB, 0))) { say(S("no library\n")); return 20; } m1 = quiet();
    for (i = 0; i < n && i < 1000; i++) { if (mode != 't') b[k++] = More(l, 100); if (!(mode == 'c' ? Again(l) : AgainNamed(l))) { say(S("no stdc\n")); return 20; } }
    m2 = quiet(); churn(); first = whole(Block(l, 0), 20000); for (i = 0; i < k; i++) last &= whole(b[i], 100);
    CloseLibrary(l); for (i = 0; i < 20 && there(); i++) { Forbid(); l = there(); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); Delay(2); }
    say(S("%s, %id rounds: %id bytes more; the set-up's block %s, the others %s; after unloading %id bytes missing%s\n"), S(mode == 't' ? "tidy" : mode == 'c' ? "forgets, in its opener's name" : "forgets"), n, m1 - m2, S(first ? "whole" : "LOST"), S(last ? "whole" : "LOST"), m0 - quiet(), S(there() ? ", STILL THERE" : "")); return 0;
}
static LONG run(char *args, ULONG length) { round('t', 20); round('t', 20); round('t', 200); round('f', 10); round('f', 100); round('f', 1000); return round('c', 100); }
