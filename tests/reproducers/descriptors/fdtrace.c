/* The operations of upstream's fd_concurrent test, but every failure tells
 * which step failed, with errno and IoErr().
 *
 *   fdtrace RUNS ROUNDS MODE [THREADS [0]]
 *     MODE: letters of the operations each thread does in turn:
 *       f  create, write, seek, read and close a file of its own in T:
 *       d  opendir("T:"), closedir
 *       p  pipe, close both ends
 *       w  as f, but written, closed and opened again to be read
 *       q  what pipe() does, by dos.library calls, with a name that no other
 *          thread uses; each step reported by itself
 *       s  the same, but all threads use the same names in turn (collision)
 *     "0": number 0 is closed first, as upstream's test does, so that the
 *     threads also get a number that fd.library does not track */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <exec/semaphores.h>

#define MAXT 16
static struct SignalSemaphore sem;
static int rounds, failures, printed;
static const char *mode;
/* where each thread is, for the watch in main() */
static struct { struct Task *task; const char *volatile step; volatile int round, ended; } at[MAXT];

static int fail(long id, int i, const char *step, long got, long want)
{
    int e = errno; LONG io = IoErr();
    ObtainSemaphore(&sem);
    failures++;
    if (printed++ < 40)
    {
        printf("  thread %ld round %d %s: got %ld, wanted %ld, errno %d, IoErr %ld\n", id, i, step, got, want, e, (long)io);
        fflush(stdout);
    }
    ReleaseSemaphore(&sem);
    return 0;
}
#define TRY(what, expr, want) do { long g_; at[id].step = what; errno = 0; SetIoErr(0); g_ = (long)(expr); if (g_ != (long)(want)) fail(id, i, what, g_, (long)(want)); } while (0)

static void *worker(void *arg)
{
    long id = (long)arg;
    char path[40], text[32], buf[32];
    int i, fd, fds[2], len, ops = strlen(mode);
    DIR *dir;

    if (rounds == 1) { ObtainSemaphore(&sem); printf("  thread %ld getpid() %ld\n", id, (long)getpid()); ReleaseSemaphore(&sem); }
    snprintf(path, sizeof path, "T:fdtrace_%ld", id);
    len = snprintf(text, sizeof text, "thread %ld", id);
    at[id].task = FindTask(NULL);
    for (i = 0; i < rounds; i++) switch (at[id].round = i, mode[(i + id) % ops]) {
    case 'f': case 'w':
        errno = 0; SetIoErr(0);
        at[id].step = "open";
        if ((fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0644)) < 0) { fail(id, i, "open", fd, 3); break; }
        TRY("write", write(fd, text, len), len);
        if (mode[(i + id) % ops] == 'w') {
            TRY("close after write", close(fd), 0);
            errno = 0; SetIoErr(0);
            at[id].step = "open again";
            if ((fd = open(path, O_RDONLY)) < 0) { fail(id, i, "open again", fd, 3); break; }
        } else TRY("lseek", lseek(fd, 0, SEEK_SET), 0);
        memset(buf, 0, sizeof buf);
        TRY("read", read(fd, buf, sizeof buf), len);
        TRY("compare", memcmp(buf, text, len), 0);
        TRY("close", close(fd), 0);
        break;
    case 'd':
        errno = 0; SetIoErr(0);
        at[id].step = "opendir";
        if (!(dir = opendir("T:"))) { fail(id, i, "opendir", 0, 1); break; }
        TRY("closedir", closedir(dir), 0);
        break;
    case 'q': case 's': {
        BPTR wr, rd;
        char name[48];
        snprintf(name, sizeof name, "PIPE:fdt-%ld-%d", mode[(i + id) % ops] == 's' ? 99L : id, i);
        SetIoErr(0); errno = 0;
        at[id].step = "Open for writing";
        if (!(wr = Open(name, MODE_NEWFILE))) { fail(id, i, "Open for writing", 0, 1); break; }
        SetIoErr(0); at[id].step = "Open for reading";
        if (!(rd = Open(name, MODE_OLDFILE))) fail(id, i, "Open for reading", 0, 1);
        else { at[id].step = "Close the reader"; Close(rd); }
        at[id].step = "Close the writer"; Close(wr);
        break; }
    case 'p':
        errno = 0; SetIoErr(0);
        at[id].step = "pipe";
        if (pipe(fds)) { fail(id, i, "pipe", -1, 0); break; }
        TRY("close pipe 1", close(fds[1]), 0);
        TRY("close pipe 0", close(fds[0]), 0);
        break;
    }
    at[id].step = "unlink"; unlink(path);
    at[id].step = "end"; at[id].ended = 1;
    return NULL;
}
int main(int argc, char **argv)
{
    pthread_t t[MAXT];
    int run, runs, n = 4, bad = 0;
    long i;
    if (argc < 4) return 20;
    runs = atoi(argv[1]); rounds = atoi(argv[2]); mode = argv[3];
    if (argc > 4) n = atoi(argv[4]);
    InitSemaphore(&sem);
    printf("getpid() %ld\n", (long)getpid());
    if (argc > 5) close(0);
    for (run = 0; run < runs; run++) {
        int before = failures, last = -1, sum, quiet = 0, ended;
        memset(at, 0, sizeof at);
        for (i = 0; i < n; i++) if (pthread_create(&t[i], NULL, worker, (void *)i)) { printf("no thread\n"); return 20; }
        /* 15 s without one more round in any thread: say where each one is */
        for (;;) {
            for (sum = ended = 0, i = 0; i < n; i++) { sum += at[i].round; ended += at[i].ended; }
            if (ended == n) break;
            quiet = sum == last ? quiet + 1 : 0; last = sum;
            if (quiet == 75) {
                for (i = 0; i < n; i++) {
                    struct Task *k = at[i].task;
                    printf("  thread %ld round %d of %d at %s", i, at[i].round, rounds, at[i].ended ? "end" : at[i].step ? at[i].step : "start");
                    if (k && !at[i].ended) {
                        struct Process *pr = (struct Process *)k;
                        printf(": task %p state %d waits %08lx has %08lx, port %p sigbit %d %s", k, k->tc_State,
                            (unsigned long)k->tc_SigWait, (unsigned long)k->tc_SigRecvd, &pr->pr_MsgPort, pr->pr_MsgPort.mp_SigBit,
                            IsListEmpty(&pr->pr_MsgPort.mp_MsgList) ? "empty" : "has a message");
                    }
                    printf("\n");
                }
                printf("fdtrace %s: STUCK in run %d\n", mode, run + 1); fflush(stdout);
                Wait(0);
            }
            Delay(10);
        }
        for (i = 0; i < n; i++) pthread_join(t[i], NULL);
        if (failures != before) bad++;
        printf("run %d: %d failures\n", run + 1, failures - before); fflush(stdout);
    }
    printf("fdtrace %s: %d of %d runs with a failure, %d failures\n", mode, bad, runs, failures);
    return 0;
}
