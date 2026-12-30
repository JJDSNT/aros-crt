/* Original project material, MIT licence. What does a block of a library take, and when is it refused? For H5: an allocation that grows can be refused where the smaller one was not.
 *   room each     bytes that one block takes, for some sizes: givethree.library's malloc() and this program's
 *   room largest  with little memory left: the largest AllocMem() that succeeds, and the largest malloc() of the library and of this program in the same place
 *   room many     with little memory left: how many blocks of 16, 100 and 1000 bytes the library gets
 *   room speed    a million malloc() and free() in the library and in this program, five times
 * Measuring is done under Forbid(), so nobody else takes or gives */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <proto/exec.h>
#define CALL(n, type) ((type)__AROS_GETVECADDR(l, n))
#define TAKE(n) CALL(7, void *(*)(int))(n)
#define BACK(p) CALL(9, void (*)(void *))(p)
static struct Library *l; static void *b[200000]; static int libs;
static void *get(int n) { return libs ? TAKE(n) : malloc(n); }
static void put(void *p) { if (libs) BACK(p); else free(p); }
static double now(void) { struct timeval t; gettimeofday(&t, NULL); return t.tv_sec + t.tv_usec / 1e6; }
/* leaves about keep bytes, in one piece */
static struct piece { struct piece *next; IPTR size; } *eaten;
static void eat(IPTR keep)
{
    IPTR n; struct piece *p; for (;;) { n = AvailMem(MEMF_LARGEST); if (n < 2 * keep) break; n = (n - keep) & ~(IPTR)4095; if (!(p = AllocMem(n, MEMF_ANY))) { for (n /= 2; n > 4096 && !(p = AllocMem(n, MEMF_ANY)); n /= 2); if (!p) break; } p->size = n; p->next = eaten; eaten = p; }
}
static void spit(void) { struct piece *p; while ((p = eaten)) { eaten = p->next; FreeMem(p, p->size); } }
static IPTR most(void *(*f)(IPTR), void (*g)(void *, IPTR)) { IPTR lo = 0, hi = 1 << 22; while (hi - lo > 1) { IPTR m = (lo + hi) / 2; void *p = f(m); if (p) { g(p, m); lo = m; } else hi = m; } return lo; }
static void *fa(IPTR n) { return AllocMem(n, MEMF_ANY); } static void ga(void *p, IPTR n) { FreeMem(p, n); }
static void *fb(IPTR n) { return get(n); } static void gb(void *p, IPTR n) { put(p); }
int main(int c, char **v)
{
    static const int size[] = { 1, 16, 24, 32, 100, 1000, 5000 }; int i, k, n; IPTR a, d, e, f[3]; const char *w = v[1];
    if (!(l = OpenLibrary("givethree.library", 0))) return 10; put(get(10)); libs = 1; put(get(10));
    if (!strcmp(w, "each")) for (libs = 1; libs >= 0; libs--) { printf("  %s", libs ? "library " : "program "); for (i = 0; i < 7; i++) { n = size[i] > 1000 ? 1000 : 4000; Forbid(); a = AvailMem(MEMF_ANY); for (k = 0; k < n; k++) b[k] = get(size[i]); d = AvailMem(MEMF_ANY); for (k = 0; k < n; k++) put(b[k]); Permit(); printf(" %d: %.1f ", size[i], (double)(a - d) / n); } printf("\n"); }
    if (!strcmp(w, "largest")) for (i = 0; i < 3; i++) { Forbid(); eat(200000 + 5008 * i); f[0] = most(fa, ga); libs = 1; f[1] = most(fb, gb); libs = 0; f[2] = most(fb, gb); spit(); Permit(); printf("  largest AllocMem() %ld; malloc() of the library %ld less, of the program %ld less\n", (long)f[0], (long)(f[0] - f[1]), (long)(f[0] - f[2])); }
    if (!strcmp(w, "many")) for (libs = 1, i = 0; i < 3; i++) { static const int s2[] = { 16, 100, 1000 }; Forbid(); eat(3000000); a = AvailMem(MEMF_ANY); for (k = 0; k < 200000 && (b[k] = get(s2[i])); k++); n = k; while (k--) put(b[k]); spit(); Permit(); printf("  %4d bytes: %d blocks out of %ld bytes, %.1f for each\n", s2[i], n, (long)a, (double)a / n); }
    if (!strcmp(w, "speed")) for (libs = 1; libs >= 0; libs--) { double r[5], t; for (i = 0; i < 5; i++) { t = now(); for (k = 0; k < 1000000; k++) put(get(40)); r[i] = now() - t; } printf("  %s ns for malloc() and free():", libs ? "library" : "program"); for (i = 0; i < 5; i++) printf(" %.0f", r[i] * 1000); printf("\n"); }
    fflush(stdout); CloseLibrary(l); return 0;
}
