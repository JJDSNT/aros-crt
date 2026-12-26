/* Original project material, MIT licence.
 *
 * A client of L (or, built with USE_Z, of z1; built with ALLOW_SHARE it lets L
 * use its C library state, by the private interface of the line dw2). Does what its arguments say, in
 * their order, and reports through dos.library to SYS:out/prog.log.
 *
 *   tag=NAME  lib=LIBRARY
 *   own=PATH stream=PATH       L opens a log of its own
 *   ownwrite=TEXT ownprint=TEXT  L writes to it
 *   file=PATH                  this program's file
 *   out                        this program's file is its output, number 1
 *   atown                      put this program's file on the number of L's log
 *   say=TEXT                   the program writes to its file
 *   lib-say=TEXT               L writes to the program's file
 *   fail failquiet             errno after a failure in L, and in own code
 *   failk failb          failure in L: no such file / no such number; errno is looked at
 *   err                only by this step, so that another program can fail in between
 *   swap=N swapown=N swaplose=N   memory goes both ways between L and program;
 *                              own: without L; lose: L frees nothing;
 *                              swapfrom, swapgive: only from L, only to L
 *   thread=STEP                (built with THREADS) that step in a pthread; for
 *                              fail, failquiet and failown main keeps an errno
 *                              thread=lib-say: L writes, handed the descriptor by the thread
 *   keep=TEXT kept keepnot     L keeps memory of its own; is it intact; free it too early
 *   umask=OCTAL mask           set the umask; tell it
 *   nest=PROGRAM+ARGUMENTS     run a program in this process, as a Shell does
 *   signal=NAME await=NAME     files SYS:out/sig-NAME; 20 s at most
 */
#include <proto/dos.h>
#include "log.h"
#include <proto/exec.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#ifdef THREADS
#include <pthread.h>
#endif
#include <unistd.h>
#include <sys/stat.h>
#ifdef USE_Z
#include <zlib.h>
#else
#include <proto/qone.h>
struct Library *QLibBase;
#endif
#ifdef ALLOW_SHARE
extern struct Library *CrtBase;
void __progonly_allow_shareable(struct Library *base);
void __progonly_disallow_shareable(struct Library *base);
#endif

#define S(x) ((CONST_STRPTR)(x))
static const char *tag = "?";

static void note(const char *format, IPTR a, IPTR b, IPTR c)
{
    IPTR args[4] = { (IPTR)tag, a, b, c };
    append_("SYS:out/prog.log", format, args);
}

static int say(int fd, const char *text)
{
    char b[64];
    int n = strlen(text);
    memcpy(b, text, n); b[n++] = '\n';
    return write(fd, b, n);
}

#ifdef THREADS
static unsigned char *own_alloc(int size) { unsigned char *m = malloc(size); if (m) memset(m, 0xA5, size); return m; }
static int swap(int kind, int rounds)       /* 's' with L, 'o' own, 'l' lose; one way only: 'f' L gives, 'g' L frees */
{
    int pass, i, k, bad = 0;
    IPTR before = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass) before = AvailMem(MEMF_ANY);
        for (i = 0; i < rounds; i++) {
            int size = 16 + i * 37 % 1985;
            unsigned char *m = kind == 'o' || kind == 'g' ? own_alloc(size) : QAlloc(size);
            if (!m) { bad++; continue; }
            for (k = 0; k < size; k++) if (m[k] != 0xA5) { bad++; break; }
            free(m);
            if (!(m = malloc(size))) { bad++; continue; }
            memset(m, 0x5A, size);
            if (kind == 'o' || kind == 'f') free(m);
            else if (kind == 'l' ? QFreeNot(m, size) : QFree(m, size)) bad++;
        }
    }
    before -= AvailMem(MEMF_ANY);
    note("%s swapped %p bad %p missing %p\n", rounds, bad, before);
    return 0;
}
static int threadfd, threadhere, threadgot, threadrc;
static volatile int threadfailed;
static void *threadstep(void *arg)
{
    char *w = arg, *v = strchr(w, '=');
    if (!strncmp(w, "swap", 4)) { threadrc = swap(w[4] == '=' ? 's' : w[4], atoi(v + 1)); return NULL; }
    if (!strncmp(w, "lib-say", 7)) { threadrc = QFdWrite(threadfd, "L"); return NULL; }
    errno = 0; open("SYS:q-no-such-file", O_RDONLY); threadhere = errno;
    errno = 0; threadrc = !strcmp(w, "failown") ? open("SYS:q-no-such-file", O_RDONLY) : !strcmp(w, "failquiet") ? QFailQuiet() : QFail();
    threadfailed = 1;
    Delay(10);                              /* main goes on meanwhile */
    threadgot = errno;
    return NULL;
}
static int inthread(char *step, int fd)
{
    pthread_t t;
    int mine;
    threadfd = fd; errno = 77;
    if (pthread_create(&t, NULL, threadstep, step)) return -1;
    if (!strcmp(step, "failquiet")) close(999);
    for (int k = 0; k < 250 && !threadfailed; k++) Delay(1);
    if (step[0] == 'f' && !threadfailed) note("%s step order FAILED\n", 0, 0, 0);
    mine = errno;
    pthread_join(t, NULL);
    if (step[0] == 'f') { note("%s thread %p %p main %p\n", threadhere, threadgot, mine); return threadrc == -1 ? 0 : -1; }
    return threadrc;
}
#endif

static __attribute__((unused)) int kepthere;
int main(int argc, char **argv)
{
    int i, fd = -1, r = 0;
    for (i = 1; i < argc; i++) {
        char *w = argv[i], *v = strchr(w, '=');
        if (v) *v++ = 0; else v = "";
        r = 0;
        if (!strcmp(w, "tag")) { tag = v; note("begin %s\n", 0, 0, 0); continue; }
        else if (!strcmp(w, "file")) r = fd = open(v, O_CREAT | O_WRONLY | O_TRUNC, 0666);
        else if (!strcmp(w, "out")) fd = 1;
        else if (!strcmp(w, "say")) r = say(fd, v);
        else if (!strcmp(w, "nest")) {
            char line[128], *p = strchr(v, '+');
            BPTR code;
            if (p) *p++ = 0; else p = "";
            strcpy(line, p); strcat(line, "\n");
            for (p = line; *p; p++) if (*p == '+') *p = ' ';
            code = LoadSeg(S(v));
            r = code ? RunCommand(code, 65536, (STRPTR)line, strlen(line)) : -1;
            if (code) UnLoadSeg(code);
        }
        else if (!strcmp(w, "signal") || !strcmp(w, "await")) {
            char name[48] = "SYS:out/sig-";
            BPTR f = BNULL;
            int k;
            strcat(name, v);
            if (w[0] == 's') { if ((f = Open(S(name), MODE_NEWFILE))) Close(f); }
            else for (k = 0; k < 200 && !f; k++) if ((f = Lock(S(name), SHARED_LOCK))) UnLock(f); else Delay(5);
            r = f ? 0 : -1;
        }
#ifdef USE_Z
        else if (!strcmp(w, "lib-say")) {
            gzFile z = gzdopen(dup(fd), "wT");      /* T: no compression */
            r = z ? gzputs(z, v) + gzputs(z, "\n") : -1;
            if (z && gzclose(z) != Z_OK) r = -1;
        }
#else
#ifdef ALLOW_SHARE
        else if (!strcmp(w, "lib")) {
            __progonly_allow_shareable(CrtBase);
            r = (QLibBase = OpenLibrary(S(v), 0)) ? 0 : -1;
            __progonly_disallow_shareable(CrtBase);
        }
#else
        else if (!strcmp(w, "lib")) r = (QLibBase = OpenLibrary(S(v), 0)) ? 0 : -1;
#endif
        else if (!strcmp(w, "own")) r = QOwnOpen(v);
        else if (!strcmp(w, "stream")) r = QOwnStream(v);
        else if (!strcmp(w, "ownwrite")) r = QOwnWrite(v);
        else if (!strcmp(w, "ownprint")) r = QOwnPrint(v);
        else if (!strcmp(w, "atown")) {
            int n = QOwnNumber();
            errno = 0;
            if (n >= 0 && n != fd) { if ((r = dup2(fd, n)) == n) { close(fd); fd = n; } }
            if (r < 0 && errno == EBADF) { note("%s number %p refused\n", n, 0, 0); r = 0; }     /* no program can hold it: POSIX, dup2() */
            note("%s place %p own %p\n", fd, n, 0);
        }
#ifdef THREADS
        else if (!strncmp(w, "swap", 4)) r = swap(w[4] ? w[4] : 's', atoi(v));
        else if (!strcmp(w, "thread")) r = inthread(v, fd);
#endif
        else if (!strcmp(w, "lib-say")) r = QFdWrite(fd, v);
        else if (!strcmp(w, "umask")) umask(strtol(v, NULL, 8));
        else if (!strcmp(w, "mask")) { mode_t m = umask(0); umask(m); note("%s mask %p\n", m, 0, 0); }
        else if (!strcmp(w, "keep")) r = QKeep(v);
        else if (!strcmp(w, "keepnot")) r = QKeepNot();
        else if (!strcmp(w, "kept")) { r = QKept(); note("%s kept %p\n", r, 0, 0); r = 0; }
        else if (!strcmp(w, "failk") || !strcmp(w, "failb")) {     /* errno is looked at later, by "err" */
            int bad = w[4] == 'b';
            errno = 0; if (bad) close(999); else open("SYS:q-no-such-file", O_RDONLY);
            kepthere = errno;
            errno = 0; r = (bad ? QFdWrite(999, "x") : QFail()) == -1 ? 0 : -1;
        }
        else if (!strcmp(w, "err")) { int there = errno; note("%s errno %p %p\n", kepthere, there, 0); }
        else if (!strcmp(w, "fail") || !strcmp(w, "failquiet")) {
            int here, there;
            errno = 0; open("SYS:q-no-such-file", O_RDONLY); here = errno;
            errno = 0; r = w[4] ? QFailQuiet() : QFail(); there = errno;
            note("%s errno %p %p\n", here, there, 0);
            r = r == -1 ? 0 : -1;
        }
#endif
        else r = -9;
        note(r < 0 ? "%s step %s FAILED\n" : "%s step %s ok\n", (IPTR)w, 0, 0);
    }
#ifndef USE_Z
    if (QLibBase) CloseLibrary(QLibBase);
#endif
    note("end %s\n", 0, 0, 0);
    return 0;
}
