/* Original project material, MIT licence. docs/s5-tests.md: T25 b, T33 p, T34.
 *   ends leave return|sigint|break|abort     T25 b: umask, directory, a locked file, a stream not
 *                       written, a library that stays; then the end. break: CTRL-C to itself, then sigsuspend()
 *   ends keep           WRONG CASE of leave: goes on for 4 s, while another process looks
 *   ends look           another process or the next program: what is left
 *   ends spawn           T24 b: a process that opens the C library itself outlives the command.
 *                        "shares": WRONG CASE, it writes with the bases of the command that ended
 *                        "cli": the process has a CLI, and so a table of files of its own
 *   ends next            the next command, while that process works; "moved": WRONG CASE
 *   ends early          T33 p: what a constructor made is used by main();  "none": WRONG CASE
 *   ends compute point|never    T34: a thread computes, with a point of cancellation or without */
#define LOG "SYS:out/ends.log"
#include "../qualification/cases/note.h"
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#include <aros/libcall.h>
#include <dos/dostags.h>
/* abort() and the default action ask a person to press OK. Here the answer is given at once:
   EasyRequestArgs() of intuition.library is replaced until it has answered once, or the exit functions run. */
static struct Library *intui; static APTR asked; static volatile int answered;
static void back(void) { if (asked) SetFunction(intui, -98 * LIB_VECTSIZE, asked); asked = NULL; note(F("requesters answered %p\n"), answered); }
static IPTR ok_(void) { answered++; back(); return 1; }   /* abort() runs no exit functions: put back here */
static char *early; static int earlyfd = -2, earlyerr;
static void __attribute__((constructor)) first(void)
{
#ifdef EARLY
    early = malloc(300000); if (early) memset(early, 0x21, 300000);
    earlyfd = open("RAM:early.txt", O_CREAT | O_RDWR | O_TRUNC, 0666); errno = 5; earlyerr = errno;
#endif
}
static volatile int point; static volatile unsigned long n;
static void *work(void *a) { for (;;) { n++; if (point) pthread_testcancel(); } return a; }
extern struct Library *StdCBase, *PosixCBase;
static int parents, shares;
static void stays(void)
{
    struct Library *c, *x; unsigned char *p; int i, ok = 1, f, w, e; mode_t m;
    c = OpenLibrary(S("stdc.library"), 0); x = OpenLibrary(S("posixc.library"), 0); note(F("process has bases %p\n"), c && x);
    give_signal("ready"); await_signal("next", 15);
    if (!shares) { StdCBase = c; PosixCBase = x; }       /* the program has ended, its variables are free */
    p = malloc(100000); if (p) memset(p, 0x51, 100000);
    f = open("RAM:own.txt", O_CREAT | O_RDWR | O_TRUNC, 0666); w = write(f, "own\n", 4); m = umask(0);
    errno = 0; i = write(parents, "late\n", 5); e = errno;
    note(F("process own file %p mask %p program's number %p errno %p\n"), w, m, i, e);
    for (i = 0; p && i < 100000; i++) ok &= p[i] == 0x51;
    note(F("process memory %p\n"), p && ok); free(p); close(f); errno = 1; Forbid(); Permit(); give_signal("late");
    if (!shares) { CloseLibrary(x); CloseLibrary(c); }
}
int main(int argc, char **argv)
{
    char *w = argc > 1 ? argv[1] : "", *v = argc > 2 ? argv[2] : ""; int start = errno;
    if (!strcmp(w, "leave") || !strcmp(w, "keep")) {
        struct Library *l; int fd; FILE *f;
        umask(077); fd = open("RAM:lock.txt", O_CREAT | O_RDWR, 0666); f = fopen("RAM:data.txt", "w"); l = OpenLibrary(S("freetype2.library"), 0);
        note(F("set %p %p %p %p\n"), fd >= 0 && !flock(fd, LOCK_EX | LOCK_NB), f && fputs("data\n", f) >= 0, chdir("RAM:") == 0, l != NULL); if (l) CloseLibrary(l);
        if (w[0] == 'k') { give_signal("kept"); Delay(200); return 0; }
        if ((intui = OpenLibrary(S("intuition.library"), 0))) { asked = SetFunction(intui, -98 * LIB_VECTSIZE, (APTR)ok_); atexit(back); }
        if (!strcmp(v, "sigint")) raise(SIGINT);
        if (!strcmp(v, "abort")) abort();
        if (!strcmp(v, "break")) { sigset_t s; sigemptyset(&s); SetSignal(SIGBREAKF_CTRL_C, SIGBREAKF_CTRL_C); sigsuspend(&s); }
        note(F("came to its end\n"), 0); return 0;
    }
    if (!strcmp(w, "look")) {
        char d[64] = "", b[8] = ""; int fd = open("RAM:lock.txt", O_RDWR), g = open("RAM:data.txt", O_RDONLY); mode_t m = umask(0);
        if (g >= 0) read(g, b, 5); if (b[4] == '\n') b[4] = 0;
        note(F("free %p data %s errno %p umask %p directory %s\n"), fd >= 0 && !flock(fd, LOCK_EX | LOCK_NB), F(b[0] ? b : "none"), start, m, F(getcwd(d, 64) ? d : "none"));
    }
    if (!strcmp(w, "early")) {
        int i, ok = early != NULL, r = earlyfd < 0 ? -1 : write(earlyfd, "early\n", 6);
        for (i = 0; ok && i < 300000; i++) ok = early[i] == 0x21;
        note(F("early memory %p file %p errno there %p\n"), ok, r, earlyerr);   /* neither given back */
    }
    if (!strcmp(w, "free")) { BPTR f = Lock(S("RAM:early.txt"), EXCLUSIVE_LOCK); note(F("early file free %p\n"), f != BNULL); if (f) UnLock(f); }
    if (!strcmp(w, "spawn")) {
        shares = !strcmp(v, "shares"); parents = dup2(open("RAM:parents.txt", O_CREAT | O_RDWR | O_TRUNC, 0666), 40);
        note(F("spawned %p\n"), CreateNewProcTags(NP_Entry, (IPTR)stays, NP_Name, (IPTR)"ends stays", NP_StackSize, 65536, NP_Cli, !strcmp(v, "cli"), TAG_DONE) != NULL);
        note(F("ready %p\n"), await_signal("ready", 10)); return 0;
    }
    if (!strcmp(w, "next")) {
        int seen, kept; unsigned char *p = malloc(100000); int i, ok = p != NULL; mode_t m; BPTR f;
        if (p) memset(p, 0x52, 100000); { static APTR o[4000]; int k; for (k = 0; k < 4000; k++) if ((o[k] = AllocMem(16 + k % 60 * 16, MEMF_ANY))) memset(o[k], 0x5A, 16 + k % 60 * 16); }
        { static APTR o[3000]; int k; for (k = 0; k < 3000; k++) if ((o[k] = AllocMem(4096, MEMF_ANY))) memset(o[k], 0x5A, 4096); }  /* what the program gave back gets a new owner */
        umask(026); errno = 55; give_signal("next"); seen = await_signal("late", 15); kept = errno; if (v[0]) kept = 1, umask(0);
        m = umask(0); for (i = 0; ok && i < 100000; i++) ok = p[i] == 0x52;
        f = Lock(S("RAM:parents.txt"), EXCLUSIVE_LOCK); note(F("late %p next errno %p mask %p memory %p"), seen, kept, m, ok); note(F(" program's file free %p\n"), f != BNULL); if (f) UnLock(f);
    }
    if (!strcmp(w, "compute")) {
        pthread_t t; point = v[0] == 'p'; pthread_create(&t, NULL, work, NULL); Delay(25); note(F("computes %p, main returns\n"), n > 1000);
    }
    return 0;
}
