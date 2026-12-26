/* Original project material, MIT licence.
 *
 * T19, QA-003: the state in which a program starts. See
 * docs/fourth-test-set.md. Reports to SYS:out/t19.log.
 *   t19 set        A: sets everything, uses a library that stays, ends
 *   t19 nest       A: the same, and runs B while it is still running
 *   t19 report     B: tells what it finds
 *   t19 wrong      WRONG CASE: B does A's acts first
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <errno.h>
#include <locale.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>

#define S(x) ((CONST_STRPTR)(x))
static void note(const char *format, IPTR a, IPTR b, IPTR c)
{
    IPTR args[3] = { a, b, c };
    BPTR f = Open(S("SYS:out/t19.log"), MODE_READWRITE);
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}
static void bye(void) { note("exit A\n", 0, 0, 0); }
static void acts(void)
{
    struct Library *l;
    int i, set = setlocale(LC_ALL, "C.UTF-8") != NULL;
    signal(SIGINT, SIG_IGN); srand(12345); for (i = 0; i < 7; i++) rand();
    atexit(bye);
    if ((l = OpenLibrary(S("freetype2.library"), 0))) CloseLibrary(l);
    errno = 77;
    note("A set locale %p library %p\n", set, l != NULL, 0);
    errno = 77;
}
int main(int argc, char **argv)
{
    int found = errno;                  /* before anything else */
    char *w = argc > 1 ? argv[1] : "";
    if (w[0] == 'w') { acts(); found = errno; }
    if (w[0] == 'w' || w[0] == 'r') {
        char *l = setlocale(LC_ALL, NULL);
        void (*h)(int) = signal(SIGINT, SIG_DFL);
        note("B errno %p default %p random %p\n", found, h == SIG_DFL, rand());
        note("B locale %s\nB ends\n", (IPTR)(l ? l : "none"), 0, 0);
        return 0;
    }
    if (w[0] == 'n') {
        BPTR code = LoadSeg(S("C:t19"));
        if (!code) return 20;
        acts();
        RunCommand(code, 65536, (STRPTR)"report\n", 7);
        UnLoadSeg(code);
    } else acts();
    note("A ends\n", 0, 0, 0);
    return 0;
}
