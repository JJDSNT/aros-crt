/* Original project material, MIT licence. Are a library's places in the C library those of its client's own program? docs/scopes-of-state.md    usage: place LIBRARY */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <proto/exec.h>
struct Library *SlibBase; IPTR Do(int what, IPTR n, char *t);
static void mine(int s) { }
int main(int argc, char **argv)
{
    char a[] = "a b c", b[] = "x y z", *p; time_t t = 0; struct tm *m; long x, y;
    if (!(SlibBase = OpenLibrary(argv[1], 0))) return 20;
    m = gmtime(&t); printf("%s: gmtime() of program and library: %s place\n", argv[1], m == (struct tm *)Do('g', 1000000000, 0) ? "THE SAME" : "another");
    strtok(a, " "); Do('K', 0, b); p = strtok(NULL, " "); printf("program's strtok() after the library's: %s (b)\n", p ? p : "nothing");
    srand(1); rand(); x = rand(); srand(1); rand(); Do('R', 99, 0); Do('r', 0, 0); y = rand(); printf("program's rand() after the library's: %s\n", x == y ? "goes on" : "DISTURBED");
    signal(SIGUSR1, mine); printf("library finds handler %ld (0 none, 9 the program's)\n", (long)Do('H', 0, 0));
    { static const char *n[] = { "stdc.library", "stdcio.library", "posixc.library" }; int i; for (i = 0; i < 3; i++) { struct Library *q = OpenLibrary(n[i], 0); printf("%s: jump table %d, data %d\n", n[i], q->lib_NegSize, q->lib_PosSize); CloseLibrary(q); } }
    CloseLibrary(SlibBase); return 0;
}
