/* Original project material, MIT licence. The heir of lctor.c. lheir x: uses and closes what it was given. lheir result: how that went */
#include "probe.h"
#include <libraries/posixc.h>
#include "lheir.h"
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
static void churn(void) { APTR a[200]; int i, k; for (i = 0; i < 200; i++) if ((a[i] = AllocMem(3000 + i * 16, MEMF_ANY))) for (k = 0; k < 3000; k++) ((UBYTE *)a[i])[k] = 0xEE; for (i = 0; i < 200; i++) if (a[i]) FreeMem(a[i], 3000 + i * 16); }
static int memory(struct Library *std) { int i, ok; UBYTE *m = CALL(std, 326, void *(*)(ULONG))(500); if (!m) return 0; for (i = 0; i < 500; i++) m[i] = i; for (ok = 1, i = 0; i < 500; i++) ok &= m[i] == (UBYTE)i; CALL(std, 325, void (*)(void *))(m); return ok; }
static LONG run(char *args, ULONG length)
{
    struct handed *h; int i; Forbid(); h = (struct handed *)FindPort("lheir.port"); Permit(); if (!h) return 20;
    if (args[0] == 'x') { Signal(h->maker, SIGBREAKF_CTRL_E); Delay(100); churn(); h->right = memory(h->std) && memory((struct Library *)((struct PosixCBase *)h->posix)->StdCBase); CloseLibrary(h->posix); CloseLibrary(h->std); h->done = 1; return 0; }
    for (i = 0; i < 100 && !h->done; i++) Delay(5); say(S("%s bases opened by a constructor, handed on, used and closed by another process\n"), S(h->done && h->right ? "ok " : "NOT")); i = h->right; Forbid(); REMOVE((struct Node *)h); Permit(); FreeMem(h, sizeof *h); return i ? 0 : 10;
}
