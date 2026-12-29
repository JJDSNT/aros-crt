/* Original project material, MIT licence. Custody on several CPUs: in each round three programs each get blocks from givethree.library and close it. Then, from one barrier without giving up the CPU, at the same moment:
 *   T  says realloc() for a block that the living K was given (a transfer), looks at it, frees it     E  ends, with his block forgotten     K  looks at his other block and frees it     main  unloads the library
 * No opening runs beside the unloading: that fails in AROS itself (F86). usage: spread crace ROUNDS     negative: control, the programs come and go and do not touch the library */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/kernel.h>
#define Y "givethree.library"
struct post { struct MsgPort port; volatile int ready, go, gone, bad; volatile ULONG cpus; unsigned char *volatile m; volatile ULONG at[4]; };
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, Y); Permit(); return l; }
static int whole(unsigned char *m) { int i, w = 0; for (i = 0; m && i < 5000; i++) w += m[i] == (unsigned char)(i * 7); return w == 5000; }
static ULONG cpu(void) { APTR KernelBase = OpenResource("kernel.resource"); return KernelBase ? 1UL << KrnGetCPUNumber() : 0; }
static int client(char c)
{
    struct post *p = (struct post *)FindPort("crace"); struct Library *y; unsigned char *m, *n = NULL; long i; if (c == 'N') { __sync_fetch_and_add(&p->ready, 1); while (!p->go) Delay(1); __sync_fetch_and_add(&p->gone, 1); return 0; }
    if (!(y = OpenLibrary(Y, 0))) return 20;
    m = ((unsigned char *(*)(int))__AROS_GETVECADDR(y, 7))(5000); if (c == 'K') { n = ((unsigned char *(*)(int))__AROS_GETVECADDR(y, 7))(5000); p->m = n; } CloseLibrary(y);
    __sync_fetch_and_add(&p->ready, 1); for (i = 0; !p->go; i++) if (i > 100000) Delay(0); __sync_fetch_and_or(&p->cpus, cpu());
    if (c == 'E') { __sync_fetch_and_add(&p->gone, 1); return 0; }
    if (c == 'T') { free(m); m = realloc(p->m, 5000); p->m = NULL; }
    if (!whole(m)) __sync_fetch_and_add(&p->bad, 1); free(m); while (c == 'K' && p->m) Delay(1); __sync_fetch_and_add(&p->gone, 1); return 0;
}
int main(int argc, char **argv)
{
    int none = argc > 1 && *argv[1] == '-';
    static struct post p; int r, i, rounds = argc > 1 ? abs(atoi(argv[1])) : 20, bad = 0, still = 0, several = 0, late = 0; IPTR before = 0; ULONG all = 0; char b[60]; struct Library *l;
    if (argc > 2) return client(*argv[2]); p.port.mp_Node.ln_Name = "crace"; AddPort(&p.port);
    for (r = 0; r <= rounds; r++) {
        if (r == 1) before = AvailMem(MEMF_ANY); p.ready = p.go = p.gone = p.bad = p.cpus = 0; p.m = NULL;
        for (i = 0; i < 3; i++) { sprintf(b, "crace 0 %c", none ? 'N' : "KTE"[i]); SystemTags(b, SYS_Asynch, TRUE, SYS_Input, (IPTR)Open("NIL:", MODE_OLDFILE), SYS_Output, (IPTR)Open("NIL:", MODE_NEWFILE), NP_StackSize, 65536, TAG_DONE); }
        for (i = 0; i < 500 && p.ready < 3; i++) Delay(1); if (p.ready < 3) { late++; printf("  round %d: only %d ready\n", r, p.ready); p.go = 1; Delay(50); break; }
        p.go = 1; p.cpus |= cpu(); Forbid(); if ((l = there())) RemLibrary(l); Permit(); for (i = 0; i < 500 && p.gone < 3; i++) Delay(1); Delay(5);
        if (p.gone < 3) { printf("  round %d: only %d came back\n", r, p.gone); late++; break; } bad += p.bad; still += there() != NULL; all |= p.cpus; several += (p.cpus & (p.cpus - 1)) != 0;
    }
    Delay(50); printf("  crace: %d rounds, %d blocks not whole, library still there %d times, rounds that did not end %d; more than one CPU at the barrier in %d rounds, CPUs used %lx; %ld bytes stay\n", r - 1, bad, still, late, several, (long)all, (long)(before - AvailMem(MEMF_ANY)));
    RemPort(&p.port); return 0;
}
