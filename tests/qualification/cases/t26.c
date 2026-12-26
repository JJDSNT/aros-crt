/* Original project material, MIT licence.
 *
 * T26, QA-011: a library is unloaded while another program runs.
 * docs/complementary-test-set.md
 *   t26 use LIB          A: sets its state, chdir(), uses LIB, ends
 *   t26 real|pass|wrong LIB   B: sets its state, causes the unloading, looks
 *       pass    without unloading
 *       wrong   WRONG CASE: changes its state itself instead
 */
#define LOG "SYS:out/t26.log"
#include "note.h"
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int late;
static void bye(void) { note(F("exit function %s\n"), F(late ? "after" : "early")); }
static int there(const char *l) { int r; Forbid(); r = FindName(&SysBase->LibList, S(l)) != NULL; Permit(); return r; }
int main(int argc, char **argv)
{
    struct Library *l;
    char *w, *lib, *m;
    int i, ok, found, before, after;
    mode_t mask;
    FILE *f;
    if (argc < 3) return 20;
    w = argv[1]; lib = argv[2];
    if (!strcmp(w, "use")) {
        umask(077); setlocale(LC_ALL, "C.UTF-8");
        ok = chdir("RAM:") == 0;
        l = OpenLibrary(S(lib), 0); if (l) CloseLibrary(l);
        note(F("A used %p directory %p\n"), l != NULL, ok);
        return 0;
    }
    note(F("registered %p\n"), atexit(bye) == 0); before = there(lib);
    f = fopen("SYS:out/stream.txt", "w"); fputs("before\n", f);
    m = malloc(5000); memset(m, 0x33, 5000);
    umask(026); setlocale(LC_ALL, "C.UTF-8"); errno = 77;
    if (w[0] == 'r') { note(F("unloading\n"), 0); errno = 77; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, S(lib)); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); }
    else if (w[0] == 'w') { umask(0); setlocale(LC_ALL, "C"); errno = 1; fputs("alien\n", f); m[7] = 0; }
    found = errno; after = there(lib);
    note(F("loaded before %p after %p\n"), before, after);
    mask = umask(0); umask(mask);
    for (i = 0, ok = 1; i < 5000; i++) ok &= m[i] == 0x33;
    note(F("mask %p\nlocale %s\nerrno %p\nmemory %p\n"), mask, F(setlocale(LC_ALL, NULL)), found, ok);
    free(m); fputs("after\n", f); fclose(f);
    if (w[0] == 'w') _exit(0);
    note(F("main ends\n"), 0); late = 1;
    return 0;
}
