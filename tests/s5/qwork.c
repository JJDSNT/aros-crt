/* Original project material, MIT licence.
 *
 * A library with a worker of its own (docs/s5-tests.md), as Mesa and OpenAL have
 * them. The worker waits on a condition, as theirs do. A client waits for the end
 * of a job by a signal of exec: the test must not rest on what it tests.
 *   WStart(path)        starts the worker, which opens a log of its own and keeps
 *                       1000 bytes.   WStop()  ends it and joins
 *   WOwn(text)          the worker writes a line to its log; number of bytes
 *   WMemory()           1 if its bytes are whole; then it takes new ones
 *   WSpoil()            writes over them, as a new owner would (for a wrong case)
 *   WFail()             the worker fails; the errno that it sees
 *   WRead(fd, to)       the worker reads 6 bytes from a number of the caller;
 *                       -errno if it cannot
 *   WReadCopy(fd, to)   the same, with a copy that is made in the caller's call
 *   WWrite(fd, text)    the worker writes to a number of the caller
 *   WHold(fd, copy)     keeps a number, or a copy of it, for later WStep(to);
 *   WHeld()             that number, only for the record;  WDrop()  closes it
 *   WCall(f, data)      the worker calls a function of the program
 */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <proto/exec.h>
#include <dos/dos.h>
enum { OWN = 1, MEMORY, FAIL, READ, WRITE, CALL, STOP };
static struct { int kind, fd, result, taken; const char *text; char *to; int (*f)(void *); void *data; struct Task *client; } job;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t more = PTHREAD_COND_INITIALIZER;
static pthread_t worker;
static int lives, log_ = -1, held = -1, ready;
static unsigned char *kept;
static const char *logpath;
static void renew(void) { if ((kept = malloc(1000))) memset(kept, 0x5C, 1000); }
static int whole(void) { int i; if (!kept) return -1; for (i = 0; i < 1000; i++) if (kept[i] != 0x5C) return 0; return 1; }
static int get(int fd, char *to) { int n = read(fd, to, 6); return n < 0 ? -errno : n; }
static void *work(void *arg)
{
    log_ = open(logpath, O_CREAT | O_WRONLY | O_TRUNC, 0666); renew();
    pthread_mutex_lock(&lock);
    ready = 1; Signal(job.client, SIGBREAKF_CTRL_F);
    for (;;) {
        int r = -1, k;
        while (!job.kind) pthread_cond_wait(&more, &lock);
        k = job.kind;
        if (k == OWN) r = write(log_, job.text, strlen(job.text));
        else if (k == MEMORY) { r = whole(); if (r == 1) { free(kept); renew(); } }
        else if (k == FAIL) { errno = 0; r = open("SYS:w-no-such", O_RDONLY) < 0 ? errno : -1; }
        else if (k == READ) r = get(job.fd, job.to);
        else if (k == WRITE) { r = write(job.fd, job.text, strlen(job.text)); if (r < 0) r = -errno; }
        else if (k == CALL) r = job.f(job.data);
        else if (k == STOP) { if (log_ >= 0) close(log_); log_ = -1; free(kept); kept = NULL; r = 0; }
        job.result = r; job.kind = 0;
        Signal(job.client, SIGBREAKF_CTRL_F);
        if (k == STOP) break;
    }
    pthread_mutex_unlock(&lock);
    return arg;
}
static int give(int kind)
{
    if (!lives) return -1000;
    SetSignal(0, SIGBREAKF_CTRL_F); job.client = FindTask(NULL); job.kind = kind;
    pthread_cond_signal(&more); pthread_mutex_unlock(&lock);
    Wait(SIGBREAKF_CTRL_F);
    pthread_mutex_lock(&lock);
    return job.result;
}
#define JOB(kind, ...) ({ int r_; pthread_mutex_lock(&lock); __VA_ARGS__; r_ = give(kind); pthread_mutex_unlock(&lock); r_; })
int WStart(const char *path)
{
    if (lives) return 0;
    logpath = path; ready = 0; job.client = FindTask(NULL); SetSignal(0, SIGBREAKF_CTRL_F);
    if (pthread_create(&worker, NULL, work, NULL)) return -1;
    Wait(SIGBREAKF_CTRL_F); lives = 1;
    return log_ >= 0 && kept ? 1 : -2;
}
int WStop(void) { int r; if (!lives) return -1; r = JOB(STOP, (void)0); lives = 0; pthread_join(worker, NULL); return r; }
int WOwn(const char *text) { return JOB(OWN, job.text = text); }
int WMemory(void) { return JOB(MEMORY, (void)0); }
int WSpoil(void) { volatile unsigned char *k = kept; if (k) k[500] = 0; return k != NULL; }
int WFail(void) { return JOB(FAIL, (void)0); }
int WRead(int fd, char *to) { return JOB(READ, job.fd = fd; job.to = to); }
int WWrite(int fd, const char *text) { return JOB(WRITE, job.fd = fd; job.text = text); }
int WReadCopy(int fd, char *to) { int c = dup(fd), r; if (c < 0) return -2000 - errno; r = WRead(c, to); close(c); return r; }
int WHold(int fd, int copy) { held = copy ? dup(fd) : fd; return held < 0 ? -errno : 0; }
int WHeld(void) { return held; }
int WStep(char *to) { return WRead(held, to); }
int WDrop(void) { int r = close(held) ? -errno : 0; held = -1; return r; }
int WCall(APTR f, APTR data) { return JOB(CALL, job.f = (int (*)(void *))f; job.data = data); }
int WLives(void) { return lives; }
