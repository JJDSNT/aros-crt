/* What part 1 costs a C program; from tests/prototype-m/mcost.c, without its library. MIT licence. Alone on the machine, systems by turns.
 * Nanoseconds for one operation, the least of five series; the clock of dos.library has 20 ms, so a series lasts much longer.
 *   ccost       measure      ccost nil    a program that only starts and ends */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <proto/exec.h>
#include <proto/dos.h>
static BPTR seg;
static long ticks(void) { struct DateStamp d; DateStamp(&d); return (d.ds_Days % 1000 * 1440 + d.ds_Minute) * 3000 + d.ds_Tick; }
static void f_errno(int n) { volatile int s = 0; while (n--) s += errno; }
static void f_malloc(int n) { while (n--) { void *volatile m = malloc(100); free(m); } }
static void f_start(int n) { while (n--) RunCommand(seg, 65536, (STRPTR)"nil\n", 4); }
static void measure(const char *name, void (*f)(int), int n)
{
    long best = 0, t; int i;
    if (sizeof(APTR) == 4) n = n > 10000000 ? n / 1000 : n > 10000 ? n / 2000 : n / 50;        /* an emulated 68030 */
    for (i = 0; i < 5; i++) { t = ticks(); f(n); t = ticks() - t; if (!i || t < best) best = t; }
    printf("%s: %ld ns (%ld ticks for %d)\n", name, (long)(best * 20000000LL / n), best, n);
    fflush(stdout);
}
int main(int argc, char **argv)
{
    if (argc > 1) return 0;
    if (!(seg = LoadSeg("C:ccost"))) return 20;
    measure("errno", f_errno, 20000000);
    measure("malloc and free", f_malloc, 3000000);
    measure("start and end of a program", f_start, 5000);
    UnLoadSeg(seg);
    return 0;
}
