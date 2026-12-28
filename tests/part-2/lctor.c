/* Original project material, MIT licence. Step 3 of part 2: explicit openings made before main(), which must be told from those of the startup code.
 * A constructor opens stdc and posixc, and hands both to a process with code of its own (lheir), that goes on after this program has left by Exit(), uses them and closes them */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#include "lheir.h"
#ifdef __mc68000
extern struct DosLibrary *DOSBase;
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#else
#define LEAVE() Exit(0)
#endif
static struct Library *a, *b;
static void __attribute__((constructor)) early(void) { a = OpenLibrary("stdc.library", 0); b = OpenLibrary("posixc.library", 0); }
int main(int argc, char **argv)
{
    struct handed *h; BPTR seg; void *volatile m = malloc(100); if (!a || !b) return 20; free(m);
    if (argc > 1 && argv[1][0] == 'e') { CloseLibrary(b); CloseLibrary(a); return 0; }
    h = AllocMem(sizeof *h, MEMF_PUBLIC | MEMF_CLEAR); strcpy(h->name, "lheir.port"); h->port.mp_Node.ln_Name = h->name; h->port.mp_Node.ln_Type = NT_MSGPORT; h->std = a; h->posix = b; h->maker = FindTask(NULL);
    Forbid(); AddTail(&SysBase->PortList, &h->port.mp_Node); Permit(); SetSignal(0, SIGBREAKF_CTRL_E);
    if (!(seg = LoadSeg("C:lheir")) || !CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, TRUE, NP_Name, (IPTR)"lheir", NP_Arguments, (IPTR)"x\n", NP_Cli, TRUE, TAG_DONE)) return 20;
    Wait(SIGBREAKF_CTRL_E); printf("handed over\n"); fflush(stdout); LEAVE(); return 0;
}
