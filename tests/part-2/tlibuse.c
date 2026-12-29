/* Original project material, MIT licence. Client of tlib.library: the library acts in a thread of its own, then without. usage: tlibuse L | [H]CASES     L: only load it, and wait for Break after "ready"
 * run: tlibuse D CASES: a first program loads the library and ends, then the cases */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exec/semaphores.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define CALL(n, type) ((type)__AROS_GETVECADDR(l, n))
#define Act(o, t) CALL(5, void *(*)(int, int))(o, t)
#define Fd(o, n) CALL(6, void *(*)(int, int))(o, n)
struct hooks { struct SignalSemaphore sem; struct MinList list; }; static struct MinNode *out;
static void hooks(int off) { struct hooks *h; Forbid(); h = (struct hooks *)FindSemaphore("crt.thread-hooks.v1"); Permit(); if (!h) return; ObtainSemaphore(&h->sem); if (off) out = (struct MinNode *)RemHead((struct List *)&h->list); else if (out) AddTail((struct List *)&h->list, (struct Node *)out); ReleaseSemaphore(&h->sem); }
int main(int argc, char **argv)
{
    char *c = argv[argc - 1]; struct Library *l; void *p; int n;
    if (argc > 2) SystemTagList("tlibuse L", NULL);
    if (!(l = OpenLibrary("tlib.library", 0))) { printf("    no library\n"); return 5; }
    if (*c == 'L') { Act('z', 0); CloseLibrary(l); return 0; }
    if (*c == 'H') { hooks(1); printf("    H: %s\n", out ? "without the hook" : "NO HOOK FOUND"); c++; }
    for (; *c; c++) {
        switch (*c) {
        case 'o': p = Act('o', 1); printf("    o: stdout %s\n", p == Act('o', 0) ? "the same" : "ANOTHER"); break;
        case 'u': Act('U', 0); Act('u', 1); n = (int)(IPTR)Act('U', 0); printf("    u: %03o: %s\n", n, n == 027 ? "shared" : "APART"); break;
        case 'f': n = (int)(IPTR)Act('f', 1); printf("    f: number %d", n); if (n >= 0) { printf(", read by the library %s", Fd('r', n) ? "right" : "WRONG"); printf(", closed %d", (int)(IPTR)Fd('c', n)); } printf("\n"); break;
        case 's': p = Act('s', 1); printf("    s: stream %s", p ? "opened" : "NOT OPENED"); fflush(stdout); printf(", closed by the library %d\n", (int)(IPTR)Act('S', 0)); break;
        case 'e': Act('z', 0); Act('e', 1); printf("    e: %s\n", (int)(IPTR)Act('E', 0) == 77 ? "SHARED" : "apart"); break;
        case 'h': p = Act('h', 1); for (n = 0; p && n < 5000 && ((char *)p)[n] == 5; n++); printf("    h: %d whole\n", n); fflush(stdout); Act('H', 0); break;
        }
        fflush(stdout);
    }
    if (out) hooks(0); CloseLibrary(l); return 0;
}
