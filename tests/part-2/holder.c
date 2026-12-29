/* Original project material, MIT licence. Slice 3: says who holds what a maker (a loaded library, a child of vfork()) has left behind. For the test build of branch slice-3 only.
 * usage: holder VALUE   sum of 1 who had it made, 2 in whose name it was asked for, 4 who opened it, 8 the child works in the memory of its program, 16 not for a child of vfork(). 0 nobody. Once in a session, before the libraries to be tested are loaded; stays */
#include <stdio.h>
#include <stdlib.h>
#include <proto/exec.h>
int main(int argc, char **argv)
{
    static const char name[] = "crt.slice.holder"; struct { struct SignalSemaphore s; char n[20]; } *p; int there;
    Forbid(); there = FindSemaphore((STRPTR)name) != NULL; Permit();
    if (argc < 2 || there || !(p = AllocMem(sizeof(*p), MEMF_PUBLIC | MEMF_CLEAR))) { printf("holder: NOT set\n"); return 20; }
    CopyMem(name, p->n, sizeof(name)); p->s.ss_Link.ln_Name = p->n; p->s.ss_Link.ln_Pri = atoi(argv[1]); AddSemaphore(&p->s); printf("holder: %d\n", p->s.ss_Link.ln_Pri); return 0;
}
