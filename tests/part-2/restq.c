/* Original project material, MIT licence. Rule Q: may stdc.library be unloaded while a loaded library has closed it, but has memory in it?   restq
 * givethree.library closes its C library and leaves it closed; everybody else has closed it too; stdc is asked to go; other memory is written over; the library opens stdc again: is its block whole?
 * Then the library is unloaded, and stdc is asked again: now it has to go. */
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
#define Rest(b, on) CALL(b, 10, int (*)(int))(on)
static struct Library *there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
static void ask(const char *n) { struct Library *l; Forbid(); l = there(n); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); }
static int whole(UBYTE *m) { int i; if (!m) return 0; for (i = 0; i < 20000; i++) if (m[i] != (UBYTE)(i * 7)) return 0; return 1; }
static void churn(void) { static APTR a[300]; static const int size[3] = { 20064, 66000, 4200 }; int i, k; for (i = 0; i < 300; i++) if ((a[i] = AllocMem(size[i % 3], MEMF_ANY))) for (k = 0; k < size[i % 3] / 4; k++) ((ULONG *)a[i])[k] = 0xEEEEEEEE; for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], size[i % 3]); }
static LONG run(char *args, ULONG length)
{
    struct Library *l = OpenLibrary("givethree.library", 0); UBYTE *b; if (!l) { say(S("no library\n")); return 20; } b = Block(l, 0);
    say(S("set up: block %s\n"), S(whole(b) ? "whole" : "LOST")); Rest(l, 1);
    say(S("closed: stdc is opened %id times\n"), (IPTR)(there("stdc.library") ? there("stdc.library")->lib_OpenCnt : -1));
    ask("stdc.library"); churn(); say(S("asked to go: stdc is %s, block %s\n"), S(there("stdc.library") ? "there" : "GONE"), S(whole(b) ? "whole" : "LOST"));
    say(S("opened again: %id, block %s\n"), (IPTR)Rest(l, 0), S(whole(b) ? "whole" : "LOST"));
    CloseLibrary(l); ask("givethree.library"); say(S("the library is %s\n"), S(there("givethree.library") ? "STILL THERE" : "gone"));
    ask("stdc.library"); say(S("asked again: stdc is %s\n"), S(there("stdc.library") ? "there" : "gone")); return 0;
}
