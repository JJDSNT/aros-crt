/* Original project material, MIT licence. docs/base-and-name.md, trial 1: a process of the program that has a C library of its own and also calls through the program's base.
 *   twobase KIND    p plain process   c the same, with a CLI   t pthread_create()   n plain process without an own C library */
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dos/dostags.h>
#include <proto/dos.h>
#include <proto/exec.h>
extern struct Library *PosixCBase;      /* what the stubs of the C library call through. Only one task runs at a time here */
static struct Library *program, *own; static struct Task *boss; static int pfd, ofd, nfd = -1; static volatile int done; static char kind;
static void say(CONST_STRPTR what, IPTR n) { IPTR v[2]; v[0] = (IPTR)what; v[1] = n; VPrintf("  %-58s %ld\n", (void *)v); Flush(Output()); }
static BPTR out;
static void tell(CONST_STRPTR what, IPTR n) { IPTR v[2]; v[0] = (IPTR)what; v[1] = n; VFPrintf(out, "  %-58s %ld\n", (void *)v); Flush(out); }
static int put(struct Library *base, int fd) { int r; PosixCBase = base; r = write(fd, "x", 1); PosixCBase = program; return r; }
static int make(struct Library *base, const char *path) { int r; PosixCBase = base; r = open(path, O_CREAT | O_TRUNC | O_RDWR, 0666); PosixCBase = program; return r; }
static int mask(struct Library *base, int set) { int r; PosixCBase = base; r = umask(0); umask(set < 0 ? r : set); PosixCBase = program; return r; }
static void body(void)
{
    if (kind != 'n') {
        own = OpenLibrary("posixc.library", 0); tell("own base is the program's (1 yes)", own == program);
        ofd = make(own, "T:own"); tell("own base: opens a file, number ok", ofd > 2); mask(own, 033);
        tell("own base: writes to its number", put(own, ofd)); tell("own base: writes to the program's number", put(own, pfd));
    }
    tell("PROGRAM'S base: writes to the program's number", put(program, pfd));
    if (kind != 'n') tell("PROGRAM'S base: writes to the process's number", put(program, ofd));
    tell("PROGRAM'S base: umask (program 9, process 27)", mask(program, -1));
    nfd = make(program, "T:new"); tell("PROGRAM'S base: opens a file, number ok", nfd > 2);
    if (kind != 'n') {
        tell("own base: writes to that number", put(own, nfd)); CloseLibrary(own);
        tell("own library closed. PROGRAM'S base: program's number", put(program, pfd)); tell("PROGRAM'S base: umask", mask(program, -1));
    }
    Forbid(); done = 1; Signal(boss, SIGBREAKF_CTRL_F);
}
static void *thread(void *a) { body(); return NULL; }
int main(int argc, char **argv)
{
    pthread_t t; struct stat st; kind = argc > 1 ? argv[1][0] : 'p'; program = PosixCBase; boss = FindTask(NULL); out = Output(); SetSignal(0, SIGBREAKF_CTRL_F);
    Printf("twobase %s\n", (IPTR)argv[1]); umask(011); pfd = open("T:prog", O_CREAT | O_TRUNC | O_RDWR, 0666); if (pfd < 3) return 20;
    if (kind == 't') pthread_create(&t, NULL, thread, NULL);
    else if (!CreateNewProcTags(NP_Entry, (IPTR)body, NP_Name, (IPTR)"twobase process", NP_StackSize, 100000, NP_Cli, kind == 'c', TAG_DONE)) return 20;
    while (!done) Wait(SIGBREAKF_CTRL_F);
    if (kind == 't') pthread_join(t, NULL); Delay(25);
    say("program, afterwards: its own number", put(program, pfd)); say("program: the file opened through its base", put(program, nfd)); say("program: umask", mask(program, -1));
    say("bytes in the program's file", stat("T:prog", &st) ? -1 : st.st_size); say("bytes in the new file", stat("T:new", &st) ? -1 : st.st_size);
    return 0;
}
