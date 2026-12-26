/* Original project material, MIT licence.
 *
 * T27, QA-101: a callback uses another library. docs/complementary-test-set.md
 *   t27 x|q real|pass|wrong LIB
 *     x   exit() runs two functions; the first uses L, the second looks at the status
 *     q   the comparison function of qsort() uses L
 *     pass    L is not used;  wrong  WRONG CASE: other status / reversed order
 */
#define LOG "SYS:out/t27.log"
#include "note.h"
#include <proto/qone.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int on_exit(void (*func)(int, void *), void *arg);
struct Library *QLibBase;
static int used, wrong, calls;
static void lib(void) { if (used) { calls++; QFail(); } }
static void first(void) { lib(); note(F("first ran, calls %p\n"), calls); }
static void second(int status, void *arg) { note(F("status %p argument %p\n"), status, F(arg)); }
static int compare(const void *a, const void *b) { int d = *(const int *)a - *(const int *)b; lib(); if (wrong) umask(0); return wrong ? -d : d; }
int main(int argc, char **argv)
{
    int a[60], i, ok = 1;
    FILE *f;
    if (argc < 4) return 20;
    used = argv[2][0] == 'r'; wrong = argv[2][0] == 'w';
    if (!(QLibBase = OpenLibrary(S(argv[3]), 0))) return 20;
    if (argv[1][0] == 'x') { on_exit(second, (void *)0x55); atexit(first); exit(wrong ? 9 : 5); }
    for (i = 0; i < 60; i++) a[i] = i * 37 % 61;
    umask(026); f = fopen("SYS:out/stream.txt", "w"); if (!f) return 20;
    fputs(wrong ? "alien\n" : "before\n", f);
    qsort(a, 60, sizeof a[0], compare);
    { mode_t m = umask(0); umask(m); note(F("context mask %p stream %p\n"), m, fputs("after\n", f) >= 0 && !fclose(f)); }
    for (i = 1; i < 60; i++) ok &= a[i - 1] < a[i];
    note(F("sorted %p calls %p\n"), ok, calls);
    CloseLibrary(QLibBase);
    return 0;
}
