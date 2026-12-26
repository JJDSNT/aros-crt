/* Original project material, MIT licence.
 *
 * T05, QA-036: a program ends although its thread is blocked. See
 * docs/fourth-test-set.md. Reports to SYS:out/t05.log.
 *   t05 real|pass|wrong a|b|c   a: read() on a pipe, b: mutex, c: condition
 *       pass    the thread is released and joined before main() returns
 *       wrong   WRONG CASE: the same, but main() never returns
 *   t05 watch                   run by somebody else, 10 s later
 */
#include <proto/dos.h>
#include <fcntl.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define S(x) ((CONST_STRPTR)(x))
static void note(const char *format, IPTR a, IPTR b, IPTR c)
{
    IPTR args[3] = { a, b, c };
    BPTR f = Open(S("SYS:out/t05.log"), MODE_READWRITE);
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t wake = PTHREAD_COND_INITIALIZER;
static int ends[2], released;
static volatile int blocks;

static void *worker(void *arg)
{
    char c = 0, kind = *(char *)arg;
    if (kind == 'c') pthread_mutex_lock(&lock);
    blocks = 1;
    if (kind == 'a') read(ends[0], &c, 1);
    else if (kind == 'b') pthread_mutex_lock(&lock);
    else while (!released) pthread_cond_wait(&wake, &lock);
    if (kind != 'a') pthread_mutex_unlock(&lock);
    blocks = 2;
    return NULL;
}

int main(int argc, char **argv)
{
    pthread_t t;
    int fd, i;
    char kind;
    if (argc < 2) return 20;
    if (!strcmp(argv[1], "watch")) {
        BPTR f = Lock(S("SYS:out/sig-ended"), SHARED_LOCK);
        if (f) UnLock(f);
        note("ended %p\n", f != BNULL, 0, 0);
        i = DeleteFile(S("RAM:held.txt")) != 0;
        note("deleted %p ioerr %p\n", i, i ? 0 : IoErr(), 0);
        return 0;
    }
    kind = argv[2][0];
    fd = open("RAM:held.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    write(fd, "held\n", 5);
    if (pipe(ends)) return 20;
    if (kind == 'b') pthread_mutex_lock(&lock);
    if (pthread_create(&t, NULL, worker, argv[2])) return 20;
    for (i = 0; i < 250 && !blocks; i++) Delay(1);
    Delay(25);
    note("held %p blocked %p\n", fd >= 0, blocks == 1, 0);
    if (argv[1][0] != 'r') {
        if (kind == 'a') write(ends[1], "x", 1);
        else if (kind == 'b') pthread_mutex_unlock(&lock);
        else { pthread_mutex_lock(&lock); released = 1; pthread_cond_signal(&wake); pthread_mutex_unlock(&lock); }
        pthread_join(t, NULL);
        note("joined %p\n", blocks == 2, 0, 0);
    }
    { BPTR f = Open(S("SYS:out/sig-ready"), MODE_NEWFILE); if (f) Close(f); }
    if (argv[1][0] == 'w') for (;;) Delay(50);
    note("main returns\n", 0, 0, 0);
    return 0;
}
