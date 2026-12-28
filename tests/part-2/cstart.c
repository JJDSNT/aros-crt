/* Start and end of three kinds of program, by turns in one guest: with stdc alone, with all of the C library, and
 * one that writes a file. MIT licence. Least and middle of nine series, by the clock of dos.library (20 ms).
 *   cstart      measure      cstart both    only cs_all and ccost, five series of 48: many short guests, as guests differ more than series (m68k) */
#ifdef ALONE                        /* linked with -nostdc -lstdc, which has no headers either */
extern int rand(void); int main(void) { return rand() < 0; }     /* an empty main() would open no library at all */
#else
#include <stdio.h>
#include <stdlib.h>
#include <dos/dos.h>
#include <proto/dos.h>
#ifdef FILES
int main(void) { FILE *f = fopen("T:cstart.tmp", "w"); if (!f) return 20; fputs("text\n", f); return fclose(f) ? 20 : 0; }
#elif defined(ALL)
#include <unistd.h>
int main(void) { return close(99) == 0; }
#else
static long ticks(void) { struct DateStamp d; DateStamp(&d); return (d.ds_Days % 1000 * 1440 + d.ds_Minute) * 3000 + d.ds_Tick; }
static int order(const void *a, const void *b) { return *(const long *)a - *(const long *)b; }
int main(int argc, char **argv)
{
    static const char *name[4] = { "C:cs_stdc", "C:cs_all", "C:cs_file", "C:ccost" }; static long t[4][9]; int m = argc > 1 ? 4 : 3;
    BPTR seg[4]; int i, k, j, n = sizeof(APTR) == 4 ? 24 : 4000; int from = 0, times = 9; if (m == 4) { n = 48; from = 1; times = 5; }
    for (k = 0; k < m; k++) { if (!(seg[k] = LoadSeg(name[k]))) return 20; if (RunCommand(seg[k], 65536, (STRPTR)"nil\n", 4)) { printf("%s fails\n", name[k]); return 20; } }
    for (i = 0; i < times; i++) for (k = from; k < m; k++) if (m == 3 || k != 2) { long s = ticks(); for (j = 0; j < (k == 2 ? n / 4 : n); j++) RunCommand(seg[k], 65536, (STRPTR)"nil\n", 4); t[k][i] = ticks() - s; }
    for (k = from; k < m; k++) if (m == 3 || k != 2) { long n0 = n; int n = k == 2 ? n0 / 4 : n0; qsort(t[k], times, sizeof(long), order); printf("%s: least %ld us, middle %ld us (%ld ticks for %d)\n", name[k], t[k][0] * 20000 / n, t[k][times / 2] * 20000 / n, t[k][times / 2], n); UnLoadSeg(seg[k]); }
    return 0;
}
#endif
#endif
