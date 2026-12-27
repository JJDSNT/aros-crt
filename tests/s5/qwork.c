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
 *   WSpin(fd)           the worker reads that number again and again for 3 s, while the
 *                       caller goes on or ends;   WSpun(counts)  waits for that: how often
 *                       A's text, B's, something else, an error
 *   WTake(block, size)  keeps memory that the client hands over for good, bytes 0x44;
 *   WTaken()            1 if it is whole; frees it
 */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dos.h>
enum { OWN = 1, MEMORY, FAIL, READ, WRITE, CALL, SPIN, STOP };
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
static int spun[4], spinning;
static void spin(int fd)
{
    struct DateStamp a, b; char t[8]; int n;
    memset(spun, 0, sizeof spun); DateStamp(&a);
    do {
        lseek(fd, 0, SEEK_SET); n = read(fd, t, 6);
        spun[n < 0 ? 3 : n == 6 && t[0] == 'A' ? 0 : n == 6 && t[0] == 'B' ? 1 : 2]++;
        DateStamp(&b);
    } while ((b.ds_Minute - a.ds_Minute) * 3000 + b.ds_Tick - a.ds_Tick < 150);
}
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
        else if (k == SPIN) { spin(job.fd); spinning = r = 0; }
        else if (k == STOP) { if (log_ >= 0) close(log_); log_ = -1; free(kept); kept = NULL; r = 0; }
        job.result = r; job.kind = 0;
        if (job.client) Signal(job.client, SIGBREAKF_CTRL_F);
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
int WSpin(int fd)
{
    pthread_mutex_lock(&lock); job.fd = fd; job.client = NULL; job.kind = SPIN; spinning = 1;
    pthread_cond_signal(&more); pthread_mutex_unlock(&lock); return 0;
}
int WSpun(int *c)
{
    pthread_mutex_lock(&lock);
    while (spinning) { pthread_mutex_unlock(&lock); Delay(1); pthread_mutex_lock(&lock); }
    memcpy(c, spun, sizeof spun); pthread_mutex_unlock(&lock);
    return 0;
}
static unsigned char *taken; static int takensize;
int WTake(void *block, int size) { taken = block; takensize = size; return 0; }
int WTaken(void) { int i; if (!taken) return -1; for (i = 0; i < takensize; i++) if (taken[i] != 0x44) return 0; free(taken); taken = NULL; return 1; }
/* Ways to hand memory over: the library's own function gives the block that the client
   fills (as png_malloc()); the library copies; the library reallocates what it was given. */
void *WAlloc(int size) { return malloc(size); }
int WTakeCopy(const void *block, int size) { void *p = malloc(size); if (!p) return -1; memcpy(p, block, size); return WTake(p, size); }
int WTakeGrow(void *block, int size) { void *p = realloc(block, size + 5000); return p ? WTake(p, size) : -1; }
