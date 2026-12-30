/* Original project material, MIT licence. Client of byhand.library. docs/base-and-name.md, trial 2
 *   byhand a       first client; it runs a second one while it lives, then goes on      byhand first   first client only: ends, the library keeps its base
 *   byhand b [N]   a later client; N: a number of the first one                         byhand end     the library closes its base */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/byhand.h>
extern struct Library *PosixCBase; struct Library *ByHandBase; static char me;
static void say(CONST_STRPTR what, IPTR n) { IPTR v[3]; v[0] = (IPTR)(me == 'A' ? "A" : "B"); v[1] = (IPTR)what; v[2] = n; VPrintf("  %s %-56s %ld\n", (void *)v); Flush(Output()); }
static int size(const char *p) { struct stat s; return stat(p, &s) ? -1 : (int)s.st_size; }
int main(int argc, char **argv)
{
    char *w = argc > 1 ? argv[1] : "b", c[40]; int fd, n; APTR base; me = w[0] == 'b' ? 'B' : 'A';
    if (!(ByHandBase = OpenLibrary("byhand.library", 0))) { Printf("no library\n"); return 20; }
    if (w[0] == 'e') { HClose(); say("the library has closed its base", 1); CloseLibrary(ByHandBase); return 0; }
    fd = open(me == 'A' ? "T:a" : "T:b", O_CREAT | O_TRUNC | O_RDWR, 0666); umask(me == 'A' ? 011 : 033);
    base = HOpen(); say("the library's base is mine (1 yes)", base == PosixCBase);
    say("library writes to my number", HWrite(fd)); say("library: umask (A 9, B 27)", HMask());
    if (me == 'A') say("library opens its log, number ok", HLog("T:log") > 2);
    say("library writes to its log", HLine());
    if (argc > 2) say("library writes to A's number, given by B", HWrite(atoi(argv[2])));
    n = HFile(me == 'A' ? "T:fa" : "T:fb"); say("library opens a file for me; I write to it", write(n, "m", 1));
    if (w[0] == 'a') {
        sprintf(c, "C:byhand b %d", fd); SystemTags(c, TAG_DONE);
        say("again: library writes to my number", HWrite(fd)); say("again: library writes to its log", HLine()); say("bytes in A's file", size("T:a")); HClose();
    }
    if (me == 'B') { say("bytes in B's file", size("T:b")); say("bytes in the log", size("T:log")); }
    CloseLibrary(ByHandBase); return 0;
}
