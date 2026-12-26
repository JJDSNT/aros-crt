/* Original project material, MIT licence. What the prototype costs. Times in
 * nanoseconds for one operation, the least of five series; the clock of dos.library
 * has 20 ms, so a series has to last much longer than that.
 *   mcost       measure      mcost nil    a program that only starts and ends */
#define LOG "SYS:out/cost.log"
#include "../qualification/cases/note.h"
#include <dos/dostags.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/mown.h>
struct Library *MOwnBase;
static BPTR seg;
static long ticks(void) { struct DateStamp d; DateStamp(&d); return (d.ds_Days % 1000 * 1440 + d.ds_Minute) * 3000 + d.ds_Tick; }
static void f_errno(int n) { volatile int s = 0; while (n--) s += errno; }
static void f_malloc(int n) { while (n--) { void *volatile m = malloc(100); free(m); } }
static void f_library(int n) { while (n--) { void *volatile m = MGive(100); free(m); } }
static void f_start(int n) { while (n--) RunCommand(seg, 65536, (STRPTR)"nil\n", 4); }
static void measure(const char *name, void (*f)(int), int n)
{
    long best = 0, t; int i;
    for (i = 0; i < 5; i++) { t = ticks(); f(n); t = ticks() - t; if (!i || t < best) best = t; }
    printf("%s: %ld ns (%ld ticks for %d)\n", name, (long)(best * 20000000LL / n), best, n);
    fflush(stdout);
}
int main(int argc, char **argv)
{
    if (argc > 1) return 0;
    if (!(MOwnBase = OpenLibrary(S("mown.library"), 0)) || !(seg = LoadSeg(S("C:mcost")))) return 20;
    measure("errno", f_errno, 50000000);
    measure("malloc and free", f_malloc, 8000000);
    measure("malloc in a library, free in the program", f_library, 8000000);
    measure("start and end of a program", f_start, 10000);
    UnLoadSeg(seg); CloseLibrary(MOwnBase);
    return 0;
}
