/* Original project material, MIT licence. H4 as corrected on 2026-12-28, each part by itself, with givethree.library. A program A lives on through all rounds; then it ends.   growth
 *   o  (a) A opens a loaded library, gets 100 bytes, frees them, closes it         l  (a) the same, but the library is loaded and unloaded each time, and its own two blocks are freed too
 *   b  (b) as l, but A forgets the 100 bytes: they may stay as long as A lives, and at most 5 KB more for each unloaded library (H9)
 *   x  (c,d) another program does what b does and ends, in each round, while A, which never opened the library, lives on: nothing stays
 * Shown: bytes more for each round, between round 5 and round 25 (o: 50 and 1000), and what is missing after A's end (H3) */
#include "probe.h"
#include <dos/dostags.h>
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
#define Back(b, m) CALL(b, 9, void (*)(void *))(m)
#define AgainNamed(b) CALL(b, 8, int (*)(void))()
#define LIB "givethree.library"
static int whole(UBYTE *m, int n) { int i; if (!m) return 0; for (i = 0; i < n; i++) if (m[i] != (UBYTE)(i * 7)) return 0; return 1; }
static LONG quiet(void) { IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0; for (i = 0; i < 60 && same < 4; i++) { Delay(2); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; } return b; }
static void churn(void) { static APTR a[200]; static const int size[3] = { 20064, 66000, 4200 }; int i, k; for (i = 0; i < 200; i++) if ((a[i] = AllocMem(size[i % 3], MEMF_ANY))) for (k = 0; k < size[i % 3] / 4; k++) ((ULONG *)a[i])[k] = 0xDEADBEEF; for (i = 0; i < 200; i++) if (a[i]) FreeMem(a[i], size[i % 3]); }
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, LIB); Permit(); return l; }
static void unload(void) { struct Library *l; int i; for (i = 0; i < 50 && there(); i++) { Forbid(); l = there(); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there()) Delay(1); } if (there()) say(S("STILL LOADED\n")); }
static struct Library *get(void) { struct Library *l = OpenLibrary(LIB, 0); if (!l) say(S("NO LIBRARY\n")); return l; }
static int one(char what)
{
    struct Library *l = get(); UBYTE *m; int ok; if (!l) return 0; m = More(l, 100); ok = whole(m, 100); if (what != 'b' && m) Back(l, m);
    if (what != 'o') { m = Block(l, 0); Back(l, m); m = Block(l, 1); Back(l, m); } CloseLibrary(l); if (what != 'o') unload(); return ok;
}
static void rounds(char what)
{
    struct Library *held = what == 'o' ? get() : NULL; int n1 = what == 'o' ? 50 : 5, n2 = what == 'o' ? 1000 : 25, i, ok = 1; IPTR a = 0, b;
    for (i = 1; i <= n2; i++) { if (what == 'x') SystemTags("growth 1", TAG_DONE); else ok &= one(what); if (i == n1) a = quiet(); }
    b = quiet(); say(S("   %s: %id bytes more in %id rounds, %id a round%s\n"), S(what == 'o' ? "o" : what == 'l' ? "l" : what == 'b' ? "b" : "x"), (LONG)(a - b), n2 - n1, (LONG)(a - b) / (n2 - n1), S(ok ? "" : ", A BLOCK WAS WRONG")); if (held) { CloseLibrary(held); unload(); }
}
static LONG run(char *args, ULONG length)
{
    static char *word[] = { "growth o1", "growth l1", "growth b1", "growth x1" }; IPTR before; int i, k;
    if (args[0] == '1') { one('b'); return 0; }
    if (length > 1 && args[1] == '1') { rounds(args[0]); return 0; }
    for (i = 0; i < 4; i++) for (k = 0; k < 2; k++) { before = quiet(); SystemTags(word[i], TAG_DONE); say(S("%s, after A's end: %id bytes missing%s\n"), S(word[i]), (LONG)(before - quiet()), S(k ? "" : " (first time: with what is taken once)")); }
    return 0;
}
