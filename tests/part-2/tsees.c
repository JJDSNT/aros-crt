/* Original project material, MIT licence. What does a thread share with its program? The thread acts and ends; then the program looks.
 * usage: tsees CASES [n]      Run it linked as usual (calls go through the program's base) and linked with the *_rel libraries (each task has a base of its own)
 *   b base: which posixc base does the thread get from OpenLibrary(), which does it call through (the program's? one more?)
 *   o stdout: the same stream?          u umask()            f a number of a file opened by the thread      s a stream (FILE) opened by the thread
 *   v setenv()                          c chdir()            x atexit(), put down by the thread, is seen at the very end of the output
 *   e errno, has to stay apart          h a block of malloc(), used and given back by the program      l setlocale()
 *   m memory that a waiting thread takes, first and tenth (n: how many)
 *   H from here on without the hooks that give each new thread a posixc base (crt.thread-hooks.v1); put back at the end
 * POSIX: all but errno belong to the process. */
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <exec/semaphores.h>
#include <proto/exec.h>
#include <proto/dos.h>
static int op, num; static void *ptr, *ptr2; static char text[200]; static pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
static void bye(void) { write(1, "    x: the thread's atexit() function ran\n", 42); }
static void *used(void) { return (void *)stdout; }
static void *thread(void *a)
{
    struct Library *l;
    switch (op) {
    case 'b': if ((l = OpenLibrary("posixc.library", 0))) { ptr = l; CloseLibrary(l); } break;
    case 'o': ptr = used(); break;
    case 'u': num = umask(027); break;
    case 'f': num = open("T:tsees.f", O_CREAT | O_RDWR | O_TRUNC, 0644); write(num, "abc", 3); break;
    case 's': ptr = fopen("T:tsees.s", "w+"); if (ptr) fputs("abc", ptr); break;
    case 'v': num = setenv("TSEES", "thread", 1); break;
    case 'c': num = chdir("RAM:"); break;
    case 'x': num = atexit(bye); break;
    case 'e': errno = 77; num = errno; break;
    case 'h': if ((ptr = malloc(5000))) memset(ptr, 5, 5000); break;
    case 'l': ptr = setlocale(LC_ALL, "C"); break;
    case 'm': pthread_mutex_lock(&m); pthread_mutex_unlock(&m); break;
    }
    return NULL;
}
static int run(void) { pthread_t t; int r = pthread_create(&t, NULL, thread, NULL); if (r) { printf("    no thread: %d\n", r); return 0; } pthread_join(t, NULL); return 1; }
struct hooks { struct SignalSemaphore sem; struct MinList list; };
static struct MinNode *out[4];
static void hooks(int off)
{
    struct hooks *h; int i; Forbid(); h = (struct hooks *)FindSemaphore("crt.thread-hooks.v1"); Permit(); if (!h) { printf("    no hooks\n"); return; }
    ObtainSemaphore(&h->sem);
    if (off) for (i = 0; i < 4; i++) out[i] = (struct MinNode *)RemHead((struct List *)&h->list);
    else for (i = 0; i < 4; i++) if (out[i]) { AddTail((struct List *)&h->list, (struct Node *)out[i]); out[i] = NULL; }
    ReleaseSemaphore(&h->sem); if (off) { printf("    H: hooks taken out: %d\n", !!out[0] + !!out[1] + !!out[2] + !!out[3]); fflush(stdout); }
}
int main(int argc, char **argv)
{
    char *c = argc > 1 ? argv[1] : "boufsvcehlx"; char b[200]; struct Library *l; int i, n; IPTR free0, free1, free2;
    for (; *c; c++) {
        if (*c == 'H') { hooks(1); continue; }
        op = *c; num = -1; ptr = NULL; errno = 0;
        if (op == 'u') umask(022);
        if (op == 'c') getcwd(text, sizeof(text));
        if (op == 'm') {
            pthread_t t[10]; op = 'e'; run(); op = 'm'; pthread_mutex_lock(&m); Delay(5); free0 = AvailMem(MEMF_ANY);
            pthread_create(&t[0], NULL, thread, NULL); Delay(10); free1 = AvailMem(MEMF_ANY);
            for (i = 1; i < 10; i++) pthread_create(&t[i], NULL, thread, NULL); Delay(20); free2 = AvailMem(MEMF_ANY);
            pthread_mutex_unlock(&m); for (i = 0; i < 10; i++) pthread_join(t[i], NULL); Delay(5);
            printf("    m: the first takes %ld, each of nine more %ld; missing after the end %ld\n", (long)(free0 - free1), (long)(free1 - free2) / 9, (long)(free0 - AvailMem(MEMF_ANY))); fflush(stdout); continue;
        }
        if (!run()) continue;
        switch (op) {
        case 'b': l = OpenLibrary("posixc.library", 0); printf("    b: OpenLibrary() gives the thread %s base\n", l == ptr ? "the program's" : "ANOTHER"); if (l) CloseLibrary(l); break;
        case 'o': printf("    o: stdout is %s\n", ptr == used() ? "the same" : "ANOTHER"); break;
        case 'u': n = umask(022); printf("    u: umask of the program after it %03o: %s\n", n, n == 027 ? "shared" : "APART"); break;
        case 'f': if (num >= 0 && lseek(num, 0, SEEK_SET) == 0 && read(num, b, 3) == 3) printf("    f: number %d still open: shared\n", num); else printf("    f: number %d: GONE, errno %d\n", num, errno); if (num >= 0) close(num); break;
        case 's': i = open("T:tsees.s", O_RDONLY); n = i < 0 ? -1 : read(i, b, 9); if (i >= 0) close(i); printf("    s: of 3 characters not yet flushed %d are in the file already: the stream %s\n", n, n > 0 ? "was CLOSED with the thread" : "lives");
            if (n <= 0 && ptr) { n = fclose(ptr); printf("       closed by the program: %d\n", n); } break;
        case 'v': printf("    v: getenv() %s\n", getenv("TSEES") ? "shared" : "APART"); break;
        case 'c': getcwd(b, sizeof(b)); printf("    c: chdir() gave %d; the program is in %s: %s\n", num, b, strcmp(b, text) ? "shared" : "APART"); break;
        case 'x': printf("    x: atexit() gave %d\n", num); break;
        case 'e': printf("    e: errno of the program %d: %s\n", errno, errno == 77 ? "SHARED" : "apart"); break;
        case 'h': for (n = i = 0; ptr && i < 5000; i++) n += ((char *)ptr)[i] == 5; free(ptr); printf("    h: %d of 5000 whole, given back\n", n); break;
        case 'l': printf("    l: the name is %s\n", ptr == setlocale(LC_ALL, NULL) ? "the same" : "ANOTHER"); break;
        }
        fflush(stdout);
    }
    if (out[0]) hooks(0);
    return 0;
}
