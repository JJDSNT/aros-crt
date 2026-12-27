/* m68k: 6 bytes of the supervisor stack are lost with each task that ends, upstream #2632. MIT licence.
 * usage: sspprobe [PROCESSES [ROUNDS]] */
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#include <exec/execbase.h>
#include <stdio.h>
#include <stdlib.h>
/* reads the supervisor stack pointer; how far it moves while processes end */
extern ULONG readssp(void); asm(".text\n.globl readssp\nreadssp:\n move.l %a5,-(%sp)\n move.l %a6,-(%sp)\n lea 1f,%a5\n move.l 4.w,%a6\n jsr -30(%a6)\n move.l (%sp)+,%a6\n move.l (%sp)+,%a5\n rts\n1: move.l %sp,%d0\n rte\n");
static volatile int n; static void nothing(void) { Forbid(); n++; }
int main(int c, char **v)
{
    ULONG lo = (ULONG)SysBase->SysStkLower, up = (ULONG)SysBase->SysStkUpper, a = readssp(), b; int i, k, step = c > 1 ? atoi(v[1]) : 200, rounds = c > 2 ? atoi(v[2]) : 3;
    printf("cpu flags %x, supervisor stack %08x..%08x, %d bytes; sp %08x, %d below the top\n", (int)SysBase->AttnFlags, (int)lo, (int)up, (int)(up - lo), (int)a, (int)(up - a)); fflush(stdout);
    for (k = 0; k < rounds; k++) { n = 0; for (i = 0; i < step; i++) { CreateNewProcTags(NP_Entry, (IPTR)nothing, NP_Name, (IPTR)"n", NP_StackSize, 8192, TAG_DONE); while (n <= i) Delay(1); }
        b = readssp(); printf("%d ended: moved %d bytes, %d below the top%s\n", step, (int)(a - b), (int)(up - b), b < lo ? ", BELOW ITS AREA" : ""); fflush(stdout); a = b; }
    return 0;
}
