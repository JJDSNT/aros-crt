/* Original project material, MIT licence. Why does the pool of a program that leaves by Exit() not show in F72?
 * mshare same: 8 programs with the same stack address; mshare moved: each with another one. Each opens stdc, allocates 5000 bytes, leaves by Exit() */
#include "probe.h"
#include "__stdc_intbase.h"
#ifdef BEFORE_PART_2    /* built with __stdc_intbase.h of part 1 */
#define BASES(c) (c)->refcnt
#else
#define BASES(c) (c)->client.oc_Uses
#endif
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
#if defined(__mc68000) && !defined(RAW_EXIT)
/* F71: Exit() on m68k writes A1 to A2 - 168, whatever A2 is. Here it is given a place for that; -DRAW_EXIT: as an ordinary program */
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#else
#define LEAVE() Exit(0)
#endif
static LONG run(char *args, ULONG length)
{
    if (args[0] == 'n') return 0;
    if (args[0] == 'c') { struct StdCIntBase *b = (struct StdCIntBase *)OpenLibrary("stdc.library", 0); if (!b) return 20;
        CALL(b, 326, void *(*)(IPTR))(5000); say(S("   base %p memory %p pool %p used by %id bases\n"), S(b), S(b->memctx), S(b->memctx->pool), BASES(b->memctx)); LEAVE(); }
    { BPTR seg = LoadSeg("C:mshare"); APTR hold[8]; IPTR m, n = 0; int i, moved = args[0] == 'm'; if (!seg) return 20;
      RunCommand(seg, 65536, "none\n", 0); m = AvailMem(MEMF_ANY);
      for (i = 0; i < 8; i++) { hold[i] = NULL; RunCommand(seg, 65536, "c\n", 2); if (moved) { IPTR a = AvailMem(MEMF_ANY); hold[i] = AllocMem(65536 + 64, MEMF_ANY); n += a - AvailMem(MEMF_ANY); } }
      m -= AvailMem(MEMF_ANY) + n; say(S("%s: 8 programs left %id bytes\n"), S(moved ? "moved" : "same"), m);
      for (i = 0; i < 8; i++) if (hold[i]) FreeMem(hold[i], 65536 + 64); UnLoadSeg(seg); return 0; }
}
