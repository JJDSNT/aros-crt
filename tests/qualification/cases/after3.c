/* Original project material, MIT licence.
 *
 * Diagnostics after the third test set, not judged. Reports to SYS:out/after3.log.
 *   after3 errno    A sets errno to 77 and runs B, which only tells what it finds
 *   after3 exit     vfork(), the child calls _exit(); does the parent's exit function run?
 *   after3 exit0    the same without vfork()
 */
#include <proto/dos.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define S(x) ((CONST_STRPTR)(x))
static void note(const char *format, IPTR a)
{
    BPTR f = Open(S("SYS:out/after3.log"), MODE_READWRITE);
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)&a); Close(f);
}
static void bye(void) { note("exit function runs\n", 0); }

int main(int argc, char **argv)
{
    int found = errno;
    char *w = argc > 1 ? argv[1] : "";
    if (!strcmp(w, "nested")) { note("B starts with errno %p\n", found); return 0; }
    if (!strcmp(w, "errno"))
    {
        BPTR code = LoadSeg(S("C:after3"));
        note("A starts with errno %p\n", found);
        if (!code) return 20;
        errno = 77;
        RunCommand(code, 65536, (STRPTR)"nested\n", 7);
        found = errno;
        note("A finds errno %p\n", found);
        UnLoadSeg(code);
        return 0;
    }
    atexit(bye);
    note(!strcmp(w, "exit") ? "with vfork\n" : "without vfork\n", 0);
    if (!strcmp(w, "exit")) { int s; pid_t p = vfork(); if (p == 0) _exit(7); waitpid(p, &s, 0); }
    note("main returns\n", 0);
    return 0;
}
