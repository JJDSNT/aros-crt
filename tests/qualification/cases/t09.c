/* Original project material, MIT licence.
 *
 * T09, QA-019 and QA-020: what exec() hands on, and what not. See
 * docs/third-test-set.md. Reports through dos.library to SYS:out/t09.log.
 *
 *   t09 real|wrong|pass a|b       a: after vfork(); b: without it
 *   t09 real|wrong|pass c|d|e     pipes; e: as d, the new program is t09s, built
 *                                 with -DAT_START: its library is opened before main()
 *   t09 new|idle|hold|lib ...     the new program
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <exec/execbase.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

int setenv(const char *name, const char *value, int overwrite);    /* not in every <stdlib.h> */

#define S(x) ((CONST_STRPTR)(x))
#define SELF "SYS:C/t09"
#define MODE 0666
#define FILEFLAGS (O_CREAT | O_WRONLY | O_TRUNC)

#ifdef AT_START
#include <aros/symbolsets.h>
struct Library *EarlyBase;
ADD2LIBS("freetype2.library", 0, struct Library *, EarlyBase);
#endif
static const char *program = SELF;

static void note(const char *format, IPTR a, IPTR b)
{
    IPTR args[2] = { a, b };
    BPTR f = Open(S("SYS:out/t09.log"), MODE_READWRITE);
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}
static int sig(const char *name, int make, int ticks)
{
    char path[48] = "SYS:out/sig-";
    BPTR f = BNULL;
    strcat(path, name);
    if (make) { if ((f = Open(S(path), MODE_NEWFILE))) Close(f); return f != BNULL; }
    for (;; ticks -= 5) {
        if ((f = Lock(S(path), SHARED_LOCK))) { UnLock(f); return 1; }
        if (ticks <= 0) return 0;
        Delay(5);
    }
}
static void directory(const char *who)
{
    char text[128];
    BPTR here = CurrentDir(BNULL);
    CurrentDir(here);
    if (!NameFromLock(here, (STRPTR)text, sizeof text)) strcpy(text, "?");
    note("%s directory %s\n", (IPTR)who, (IPTR)text);
}
static mode_t mask(void) { mode_t m = umask(0); umask(m); return m; }
static void caught(int s) { (void)s; }
static void bye(void) { note("exit function of the old program\n", 0, 0); }

/* What the new program finds. kind 0: default, 1: ignored, 2: a function */
static IPTR kind(int s)
{
    void (*was)(int) = signal(s, SIG_DFL);
    signal(s, was);
    return was == SIG_DFL ? 0 : was == SIG_IGN ? 1 : 2;
}
static void report(int kept, int marked, int stream)
{
    char *v = getenv("QVAR");
    int r;
    note("new mask %p\n", mask(), 0);
    directory("new");
    note("new variable %s\n", (IPTR)(v ? v : "none"), 0);
    note("new open %p\n", write(kept, "new\n", 4) == 4, 0);
    errno = 0; r = fcntl(marked, F_GETFD);
    note("new marked %p errno %p\n", r != -1, errno);
    note("new ignored %p caught %p\n", kind(SIGTERM), kind(SIGINT));
    note("new stream %p\n", write(stream, "new\n", 4) == 4, 0);
}
static char *arguments[6];
static void ready(const char *what, int a, int b, int c)
{
    /* Before vfork(): the child itself only calls execv() or _exit(). */
    static char n[3][12];
    sprintf(n[0], "%d", a); sprintf(n[1], "%d", b); sprintf(n[2], "%d", c);
    arguments[0] = "t09"; arguments[1] = (char *)what; arguments[2] = n[0]; arguments[3] = n[1]; arguments[4] = n[2]; arguments[5] = NULL;
}
static pid_t child(void)
{
    pid_t p = vfork();
    if (p == 0) { execv(program, arguments); _exit(99); }
    return p;
}
static int result(pid_t p) { int s = -1; return waitpid(p, &s, 0) == p && WIFEXITED(s) ? WEXITSTATUS(s) : -1; }

static int states(int wrong, int pass, int fork)
{
    int kept, marked, code;
    FILE *flushed, *pending;
    umask(wrong ? 033 : 027);
    kept = open("SYS:out/kept.txt", FILEFLAGS, MODE);
    marked = open("SYS:out/marked.txt", FILEFLAGS, MODE);
    flushed = fopen("SYS:out/flushed.txt", "w");
    pending = fopen("SYS:out/pending.txt", "w");
    note("old files %p\n", kept >= 0 && marked >= 0 && flushed && pending, 0);
    if (chdir(wrong ? "SYS:C" : "SYS:S")) note("old chdir FAILED\n", 0, 0);
    setenv("QVAR", wrong ? "other" : "kept", 1);
    write(kept, "old\n", 4);
    if (wrong) lseek(kept, 0, SEEK_SET); else if (fcntl(marked, F_SETFD, FD_CLOEXEC)) note("old mark FAILED\n", 0, 0);
    signal(SIGTERM, wrong ? SIG_DFL : SIG_IGN);
    signal(SIGINT, wrong ? SIG_IGN : caught);
    note("old ignored %p caught %p\n", kind(SIGTERM), kind(SIGINT));
    atexit(bye);
    if (wrong) bye();
    fputs(wrong ? "flushed\nflushed\n" : "flushed\n", flushed); fflush(flushed);
    fputs("pending\n", pending);
    ready(wrong ? "new-wrong" : "new", kept, marked, fileno(flushed));
    if (pass) {
        int gone = dup(marked);
        close(gone); signal(SIGINT, SIG_DFL);
        report(kept, gone, fileno(flushed));
        signal(SIGINT, caught);
        if (!fork) _exit(7);
        code = 7;       /* no vfork(): it is part of what is tested */
    } else if (!fork) {
        execv(SELF, arguments);
        note("exec FAILED errno %p\n", errno, 0);
        return 20;
    } else code = result(child());
    note("old result %p\n", code, 0);
    if (wrong) { close(marked); umask(0); chdir("SYS:C"); }
    note("parent mask %p marked %p\n", mask(), fcntl(marked, F_GETFD) != -1);
    directory("parent");
    note("parent open %p\n", write(kept, "parent\n", 7) == 7, 0);
    note("parent ends\n", 0, 0);
    return 0;
}

static int pipes(int wrong, int pass, int d)
{
    int p[2], keep = -1, n, got = 0;
    pid_t c = -1, h = -1;
    char b[64];
    note("old pipe %p\n", pipe(p) == 0, 0);
    if (pass) { if (d) write(p[1], "line\n", 5); else note("idle begins\n", 0, 0); }
    else {
        if (wrong && d) { ready("hold", 0, 0, 0); h = child(); }
        fcntl(p[0], F_SETFD, FD_CLOEXEC);
        if (!wrong || d) fcntl(p[1], F_SETFD, FD_CLOEXEC);
        if (d) { keep = dup(1); fcntl(keep, F_SETFD, FD_CLOEXEC); dup2(p[1], 1); }
        ready(d ? "lib" : "idle", 0, 0, 0);
        if (d == 2) program = SELF "s";
        c = child();
        if (d) { dup2(keep, 1); close(keep); }
    }
    close(p[1]);
    sig("go", 1, 0);
    while ((n = read(p[0], b + got, sizeof b - 1 - got)) > 0) got += n;
    b[got] = 0;
    if (got && b[got - 1] == '\n') b[got - 1] = 0;
    note("end of data %p text %s\n", n == 0, (IPTR)(got ? b : "-"));
    note("late %p\n", sig("late", 0, 0), 0);
    sig("seen", 1, 0);
    if (pass) { if (!d) note("idle saw %p\n", sig("seen", 0, 0), 0); else note("library stays %p\n", 1, 0); }
    else note("old result %p\n", result(c), 0);
    if (h > 0) result(h);
    note("parent ends\n", 0, 0);
    return 0;
}

int main(int argc, char **argv)
{
    char *w = argc > 1 ? argv[1] : "";
    if (!strncmp(w, "new", 3) && argc == 5) {
        if (w[3]) signal(SIGINT, SIG_IGN);   /* the wrong case must not depend on what exec() hands on */
        report(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]));
        exit(w[3] ? 8 : 7);
    }
    if (!strcmp(w, "idle")) { note("idle begins\n", 0, 0); note("idle saw %p\n", sig("seen", 0, 500), 0); exit(7); }
    if (!strcmp(w, "hold")) { sig("late", 0, 1000); Delay(25); exit(7); }
    if (!strcmp(w, "lib")) {
        struct Library *l = OpenLibrary(S("freetype2.library"), 0);
        IPTR stays;
        if (l) CloseLibrary(l);
        Forbid(); stays = FindName(&SysBase->LibList, S("freetype2.library")) != NULL; Permit();
        note("library stays %p\n", l && stays, 0);
        write(1, "line\n", 5);
        exit(7);
    }
    if (argc != 3) return 20;
    if (argv[2][0] < 'c') return states(w[0] == 'w', w[0] == 'p', argv[2][0] == 'a');
    return pipes(w[0] == 'w', w[0] == 'p', argv[2][0] - 'c');
}
