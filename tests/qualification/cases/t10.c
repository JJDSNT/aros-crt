/* Original project material, MIT licence.
 *
 * T10, QA-010: a program finds its own state after a program that it ran in its
 * own process. See docs/third-test-set.md. Reports to SYS:out/t10.log.
 *   t10 real     A runs B
 *   t10 pass     A runs nothing
 *   t10 wrong    WRONG CASE: B's acts are done by A itself
 *   t10 nested   B
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <exec/execbase.h>
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define S(x) ((CONST_STRPTR)(x))
static void note(const char *format, IPTR a, IPTR b)
{
    IPTR args[2] = { a, b };
    BPTR f = Open(S("SYS:out/t10.log"), MODE_READWRITE);
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}
static void caught(int s) { (void)s; }
static void byeA(void) { note("exit A\n", 0, 0); }
static void byeB(void) { note("exit B\n", 0, 0); }
static const char *locale(void) { char *l = setlocale(LC_CTYPE, NULL); return l ? l : "none"; }

static void acts(void)      /* of B */
{
    struct Library *l;
    int i;
    IPTR stays;
    umask(077);
    setlocale(LC_CTYPE, "C");
    signal(SIGINT, SIG_IGN);
    atexit(byeB);
    for (i = 3; i < 10; i++) close(i);
    for (i = 0; i < 4; i++) { int f = open("SYS:out/nested.txt", O_CREAT | O_WRONLY | O_APPEND, 0666); write(f, "B\n", 2); }
    if ((l = OpenLibrary(S("freetype2.library"), 0))) CloseLibrary(l);
    Forbid(); stays = FindName(&SysBase->LibList, S("freetype2.library")) != NULL; Permit();
    note("library stays %p\n", l && stays, 0);
    close(999);                         /* fails: errno is EBADF */
}

int main(int argc, char **argv)
{
    char *w = argc > 1 ? argv[1] : "";
    int fd, got, rc = 0;
    FILE *f;
    BPTR code;
    void (*was)(int);
    if (!strcmp(w, "nested")) { acts(); note("B ends\n", 0, 0); return 5; }
    umask(027);
    note("A locale was set %p\n", setlocale(LC_CTYPE, "C.UTF-8") != NULL, 0);
    note("A locale %s\n", (IPTR)locale(), 0);
    signal(SIGINT, caught);
    atexit(byeA);
    fd = open("SYS:out/file.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    f = fopen("SYS:out/stream.txt", "w");
    write(fd, "before\n", 7); fputs("before\n", f);
    code = LoadSeg(S("C:t10"));
    note("A ready %p\n", fd >= 0 && f && code, 0);
    errno = 77;
    if (w[0] == 'r') rc = RunCommand(code, 65536, (STRPTR)"nested\n", 7);
    else if (w[0] == 'w') { acts(); note("B ends\n", 0, 0); rc = 5; }
    got = errno;
    note("A goes on, errno %p result %p\n", got, rc);
    { mode_t m = umask(0); umask(m); note("A mask %p\n", m, 0); }
    note("A locale after %s\n", (IPTR)locale(), 0);
    was = signal(SIGINT, SIG_DFL);
    note("A handler own %p\n", was == caught, 0);
    note("A wrote %p %p\n", write(fd, "after\n", 6) == 6, fputs("after\n", f) >= 0 && fflush(f) == 0);
    if (code) UnLoadSeg(code);
    note("A ends\n", 0, 0);
    return 0;
}
