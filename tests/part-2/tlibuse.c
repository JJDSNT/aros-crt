/* Original project material, MIT licence. Client of tlib.library: the library acts in a thread of its own, then without. usage: tlibuse FORM [D] [H][T]CASES
 * FORM: a usual linking; s relative, one base; o relative, a base for each opener; t relative, a base for each task      D: a first program loads the library and ends, then the cases
 * H: without the hook of posixc     T: the maker says for which base the thread works */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exec/semaphores.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define CALL(n, a, b) AROS_LC2(void *, f, AROS_LCA(int, a, D0), AROS_LCA(int, b, D1), struct Library *, l, n, Tlib)
static int way = 1;
#define Act(o, t) CALL(5, o, (t) ? way : 0)
#define Fd(o, n) CALL(6, o, n)
struct hooks { struct SignalSemaphore sem; struct MinList list; }; static struct MinNode *out;
static void hooks(int off) { struct hooks *h; Forbid(); h = (struct hooks *)FindSemaphore("crt.thread-hooks.v1"); Permit(); if (!h) return; ObtainSemaphore(&h->sem); if (off) out = (struct MinNode *)RemHead((struct List *)&h->list); else if (out) AddTail((struct List *)&h->list, (struct Node *)out); ReleaseSemaphore(&h->sem); }
int main(int argc, char **argv)
{
    char *c = argv[argc - 1], name[20], line[20]; struct Library *l; void *p; int n;
    sprintf(name, "tlib%c.library", *argv[1]); sprintf(line, "tlibuse %c L", *argv[1]);
    if (argc > 3) SystemTagList(line, NULL);
    if (!(l = OpenLibrary(name, 0))) { printf("    no library\n"); return 5; }
    if (*c == 'L') { Act('z', 0); CloseLibrary(l); return 0; }
    if (*c == 'H') { hooks(1); printf("    H: %s\n", out ? "without the hook" : "NO HOOK FOUND"); c++; }
    if (*c == 'T') { way = 2; c++; }
    for (; *c; c++) {
        switch (*c) {
        case 'o': p = Act('o', 1); printf("    o: stdout %s\n", p == Act('o', 0) ? "the same" : "ANOTHER"); break;
        case 'u': Act('U', 0); Act('u', 1); n = (int)(IPTR)Act('U', 0); printf("    u: %03o: %s\n", n, n == 027 ? "shared" : "APART"); break;
        case 'f': n = (int)(IPTR)Act('f', 1); printf("    f: number %d", n); if (n >= 0) { printf(", read by the library %s", Fd('r', n) ? "right" : "WRONG"); printf(", closed %d", (int)(IPTR)Fd('c', n)); } printf("\n"); break;
        case 's': p = Act('s', 1); printf("    s: stream %s", p ? "opened" : "NOT OPENED"); fflush(stdout); printf(", closed by the library %d\n", (int)(IPTR)Act('S', 0)); break;
        case 'p': p = Act('p', 1); printf("    p: thread and call use %s\n", p == Act('p', 0) ? "one posixc base" : "TWO posixc bases"); break;
        case '2': { struct Library *a = l, *b = OpenLibrary(name, 0); int x, y; void *q; Act('U', 0); q = Act('p', 0); l = b; Act('U', 0); p = Act('p', 0); Act('u', 1); y = (int)(IPTR)Act('V', 0); l = a; x = (int)(IPTR)Act('V', 0);
            printf("    2: %s, %s; a thread for the second: umask there %03o, in the first %03o\n", a == b ? "one opening" : "two openings", p == q ? "one posixc base" : "TWO posixc bases", y, x); CloseLibrary(b); break; }
        case 'k': { struct Library *a = l, *b = OpenLibrary(name, 0); int size = b->lib_NegSize + b->lib_PosSize, i, hit = 0; char *low = (char *)b - b->lib_NegSize, *q[200];
            l = b; Act('k', 1); CloseLibrary(b); l = a; for (i = 0; i < 200; i++) if ((q[i] = AllocMem(size, MEMF_ANY))) { memset(q[i], 0xA5, size); if (q[i] < low + size && q[i] + size > low) hit = 1; }
            printf("    k: %s; its memory %s\n", a == b ? "one base" : "two bases", hit ? "used anew" : "not used anew"); fflush(stdout); Act('g', 0); for (i = 0; i < 100 && !Act('K', 0); i++) Delay(2);
            printf("       the thread %s\n", Act('K', 0) ? "went on and ended" : "DID NOT END"); for (i = 0; i < 200; i++) if (q[i]) FreeMem(q[i], size); break; }
        case 'e': Act('z', 0); Act('e', 1); printf("    e: %s\n", (int)(IPTR)Act('E', 0) == 77 ? "SHARED" : "apart"); break;
        case 'h': p = Act('h', 1); for (n = 0; p && n < 5000 && ((char *)p)[n] == 5; n++); printf("    h: %d whole\n", n); fflush(stdout); Act('H', 0); break;
        }
        fflush(stdout);
    }
    if (out) hooks(0); CloseLibrary(l); return 0;
}
