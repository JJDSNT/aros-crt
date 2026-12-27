/* Original project material, MIT licence. docs/s5-tests.md: T25 b, T33 p, T34.
 *   ends leave return|sigint|break|abort     T25 b: umask, directory, a locked file, a stream not
 *                       written, a library that stays; then the end. break: CTRL-C to itself, then sigsuspend()
 *   ends keep           WRONG CASE of leave: goes on for 4 s, while another process looks
 *   ends look           another process or the next program: what is left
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
    if (!strcmp(w, "compute")) {
        pthread_t t; point = v[0] == 'p'; pthread_create(&t, NULL, work, NULL); Delay(25); note(F("computes %p, main returns\n"), n > 1000);
    }
    return 0;
}
