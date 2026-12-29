/* Original project material, MIT licence. What abort() ends, and in whose name: called by the program itself and by mlib.library that works for it. docs/slice-4-libraries.md
 * usage: abrt WHO [h] [i]    p the program   l the library   P, L the same from a thread of the program, main() waits up to 3 s     h the program has a handler for SIGABRT, which returns   i it ignores it (no requester)
 *        E exit(3), b _exit(4) in place of abort()
 * What is said, each to T:abrt.log: the handler ran; the exit function ran (after exit() it must, after abort() and _exit() it must not: C 7.22.4); the set EXIT ran; main() went on */
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <proto/dos.h>
struct Library *MlibBase; int Do(int what, int n, const char *t);
static int on; static char call = 'a';
static void note(const char *t) { BPTR f = Open("T:abrt.log", MODE_READWRITE); if (f) { Seek(f, 0, OFFSET_END); Write(f, (APTR)t, strlen(t)); Close(f); } }
static void handler(int s) { note("      handler of the program RAN\n"); }
static void bye(void) { note("      atexit() function of the program ran\n"); }
static void ends(void) { if (on) note("      set EXIT of the program ran\n"); }
ADD2EXIT(ends, 0);
static void *go(void *a) { if (*(char *)a == 'l' || *(char *)a == 'L') Do(call, 0, ""); else if (call == 'E') exit(3); else if (call == 'b') _exit(4); else abort(); note("      the call CAME BACK\n"); return NULL; }
int main(int argc, char **argv)
{
    pthread_t t; int i;
    if (argv[1][0] == 's') { char b[100]; BPTR f = Open("T:abrt.log", MODE_OLDFILE); while (f && FGets(f, b, 100)) printf("%s", b); if (f) Close(f); DeleteFile("T:abrt.log"); return 0; }
    if (!(MlibBase = OpenLibrary("mlib.library", 0))) return 5;
    on = 1; atexit(bye); for (i = 2; i < argc; i++) if (argv[i][0] == 'E' || argv[i][0] == 'b') call = argv[i][0]; else signal(SIGABRT, argv[i][0] == 'h' ? handler : SIG_IGN);
    if (argv[1][0] == 'p' || argv[1][0] == 'l') go(argv[1]);
    pthread_create(&t, NULL, go, argv[1]); for (i = 0; i < 150; i++) Delay(1); note("      main() WENT ON: the program did not end\n"); return 0;
}
