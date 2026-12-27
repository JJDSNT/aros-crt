/* Original project material, MIT licence. What the correction of F72 must not break. A program opens stdc.library, does not close it, and ends, but:
 *   keep resident   its code stays (it clears cli_Module, as the display drivers do). keep use: another program calls into it
 *   keep heir       a process that it made, with code of its own, goes on with the base after our end, and closes it. keep result: how that went */
#include "probe.h"
#include <exec/ports.h>
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
struct box { struct MsgPort port; struct Library *std; UBYTE *mem; int (*use)(struct box *); volatile int done, right; struct Task *maker; };
static int use(struct box *b)
{ int i, ok = 1; UBYTE *m; for (i = 0; i < 3000; i++) ok &= b->mem[i] == (UBYTE)(i * 7); m = CALL(b->std, 326, void *(*)(ULONG))(500); if (!m) return 0; for (i = 0; i < 500; i++) m[i] = 1; CALL(b->std, 325, void (*)(void *))(m); return ok; }
static void churn(void) { APTR a[200]; int i, k; for (i = 0; i < 200; i++) if ((a[i] = AllocMem(3000 + i * 16, MEMF_ANY))) for (k = 0; k < 3000; k++) ((UBYTE *)a[i])[k] = 0xEE; for (i = 0; i < 200; i++) if (a[i]) FreeMem(a[i], 3000 + i * 16); }
static struct box *find(void) { struct box *b; Forbid(); b = (struct box *)FindPort("keep.port"); Permit(); return b; }
static LONG run(char *args, ULONG length)
{
    struct box *b; int i;
    if (args[0] == 'r' && args[3] == 'i' || args[0] == 'h') {
        if (!(b = AllocMem(sizeof *b, MEMF_PUBLIC | MEMF_CLEAR)) || !(b->std = OpenLibrary("stdc.library", 0))) return 20; b->port.mp_Node.ln_Name = "keep.port"; b->use = use;
        b->mem = CALL(b->std, 326, void *(*)(ULONG))(3000); for (i = 0; i < 3000; i++) b->mem[i] = i * 7;
        if (args[0] == 'r') { struct CommandLineInterface *cli = Cli(); b->port.mp_Node.ln_Type = NT_MSGPORT; Forbid(); AddTail(&SysBase->PortList, &b->port.mp_Node); Permit(); cli->cli_Module = BNULL; say(S("stays\n")); return 0; }
        { BPTR seg = LoadSeg("C:keep"); STRPTR name = AllocVec(10, MEMF_PUBLIC); CopyMem("keep.port", name, 10); b->port.mp_Node.ln_Name = name; Forbid(); AddTail(&SysBase->PortList, &b->port.mp_Node); Permit();
          b->maker = FindTask(NULL); if (!seg || !CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, TRUE, NP_Name, (IPTR)"keep heir", NP_Arguments, (IPTR)"x\n", NP_Cli, TRUE, TAG_DONE)) return 20; Wait(SIGBREAKF_CTRL_E); say(S("handed over\n")); return 0; } }
    if (args[0] == 'x') { if (!(b = find())) return 20; Signal(b->maker, SIGBREAKF_CTRL_E); Delay(100); churn(); b->right = use(b); CloseLibrary(b->std); b->done = 1; return 0; }
    if (args[0] == 'u') { if (!(b = find())) return 20; churn(); i = b->use(b); say(S("%s the code that stayed goes on with its base and its memory\n"), S(i ? "ok " : "NOT")); Forbid(); REMOVE((struct Node *)b); Permit(); return i ? 0 : 10; }
    if (args[0] == 'r') { if (!(b = find())) return 20; for (i = 0; i < 100 && !b->done; i++) Delay(5); say(S("%s the heir went on with base and memory, and closed it\n"), S(b->done && b->right ? "ok " : "NOT")); Forbid(); REMOVE((struct Node *)b); Permit(); return b->right ? 0 : 10; }
    return 20;
}
