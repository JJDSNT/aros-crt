/* Original project material, MIT licence. A library with one base for all, as FreeType and Mesa declare it: it works for itself and for its client. docs/slice-2.md
 * Do(what, n, text):  s text to stderr   p text to stdout   i a character from stdin, -1 at its end
 *   w text to the descriptor n   c close n   o opens a log of its own, gives its number   l text to that log   u umask() as it stands   U umask(n)
 *   k keeps a dup() of the client's descriptor n as its log
 *   h the handle behind the descriptor n, to *t; gives how often two were in here at once
 *   g text, packed by z1.library, to a copy of the descriptor n   x system(text)   a abort(), 77 if it returns   n the number of its log    d dup2(n, 1)   t stderr from a thread of its own
 *   j the same, but the library has a handler for SIGABRT, which ends the thread
 *   E exit(3)   b _exit(4)
 *   Z a thread of the library calls abort()
 *   A atexit(): the function says in T:mlib.end that it ran   W a thread of the library that waits on a condition for ever; its cleanup function says there that it ran */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#ifndef NOZ
#include <zlib.h>
#endif
#include <proto/exec.h>
static int own = -1; static volatile int in, both; int __get_default_file(int fd, long *fh);
#include <proto/dos.h>
static void note(const char *t) { BPTR f = Open("T:mlib.end", MODE_READWRITE); if (f) { Seek(f, 0, OFFSET_END); Write(f, t, strlen(t)); Close(f); } }
static void bye(void) { note("    atexit() function of the library ran\n"); }
static void gone(void *a) { note("    the library's thread was cancelled\n"); }
static pthread_mutex_t mx = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
static void *waits(void *a) { pthread_cleanup_push(gone, NULL); pthread_mutex_lock(&mx); for (;;) pthread_cond_wait(&cv, &mx); pthread_cleanup_pop(0); return NULL; }
static void ownend(int sig) { note("    the library's own handler: this thread ends\n"); pthread_exit(NULL); }
static void *fails(void *t) { abort(); note("    abort() CAME BACK in the library's thread\n"); return NULL; }
static void *say(void *t) { return (void *)(long)(fputs(t, stderr) < 0 || fflush(stderr) ? -1 : 0); }
int Do(int what, int n, const char *t)
{
    pthread_t th; void *r; mode_t v;
    switch (what) {
    case 's': return (int)(long)say((void *)t);
    case 'p': return printf("%s", t) < 0 || fflush(stdout) ? -1 : 0;
    case 'i': return getchar();
    case 'w': return write(n, t, strlen(t));
    case 'c': return close(n);
    case 'o': return own = open(t, O_CREAT | O_WRONLY | O_TRUNC, 0666);
    case 'n': return own;
    case 'l': return write(own, t, strlen(t));
    case 'u': v = umask(0); umask(v); return v;
    case 'U': return umask(n);
    case 'd': return dup2(n, 1);
    case 'k': case 'q': return own = dup(n);
    case 'e': return errno;
#ifndef NOZ
    case 'g': { gzFile g = gzdopen(dup(n), "wb"); int k = g ? gzputs(g, t) : -1; if (g) k = gzclose(g) ? -2 : k; return k; }
#endif
    case 'x': return system(t);
    case 'a': abort(); return 77;
    case 'E': exit(3); return 77;
    case 'b': _exit(4); return 77;
    case 'A': return atexit(bye);
    case 'j': signal(SIGABRT, ownend); return pthread_create(&th, NULL, fails, NULL);
    case 'Z': return pthread_create(&th, NULL, fails, NULL);
    case 'W': return pthread_create(&th, NULL, waits, NULL);
    case 'h': Forbid(); if (++in > 1) both++; Permit(); { long fh = 0; __get_default_file(n, &fh); *(long *)t = fh; } Forbid(); in--; Permit(); return both;
    case 't': if (pthread_create(&th, NULL, say, (void *)t)) return -99; pthread_join(th, &r); return (int)(long)r;
    }
    return -98;
}
