/* Original project material, MIT licence.
 *
 * T11, QA-025: four threads fail in different C functions at once; each has to
 * read the error of its own call.
 *   t11          the test
 *   t11 wrong    WRONG CASE: the threads hand errno on in one shared variable
 */
#include <proto/dos.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define THREADS 4
#define ROUNDS 100
static int alone[THREADS], differs[THREADS], overlapped[THREADS], wrong;
static volatile int shared, calls;

static void fail(int which)
{
    switch (which) {
    case 0: open("SYS:q-no-such-file", O_RDONLY); break;
    case 1: close(999); break;
    case 2: { volatile long v = strtol("99999999999999999999999999", NULL, 10); (void)v; break; }
    case 3: mkdir("SYS:C", 0777); break;
    }
}

static void *worker(void *arg)
{
    int me = (int)(IPTR)arg, i, mine, got;
    for (i = 0; i < ROUNDS; i++) {
        errno = 0;
        fail(me);
        mine = ++calls;
        shared = errno;
        Delay(1);                       /* the others get the processor */
        if (calls != mine) overlapped[me]++;
        got = wrong ? shared : errno;
        if (got != alone[me]) differs[me]++;
    }
    return NULL;
}

int main(int argc, char **argv)
{
    pthread_t t[THREADS];
    int i, started;
    wrong = argc > 1;
    for (i = 0; i < THREADS; i++) { errno = 0; fail(i); alone[i] = errno; }
    for (started = 0; started < THREADS; started++)
        if (pthread_create(&t[started], NULL, worker, (void *)(IPTR)started)) break;
    for (i = 0; i < started; i++) pthread_join(t[i], NULL);
    Printf("threads %p rounds %p\n", (IPTR)started, (IPTR)ROUNDS);
    for (i = 0; i < THREADS; i++)
        Printf("thread %p alone %p overlapped %p differs %p\n", (IPTR)i, (IPTR)alone[i], (IPTR)overlapped[i], (IPTR)differs[i]);
    return 0;
}
