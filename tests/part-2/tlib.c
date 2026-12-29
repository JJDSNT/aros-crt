/* Original project material, MIT licence. A library with one base that uses the C library, by itself or in a thread that it makes in a client's call.
 * Built in four forms (tlib.sh). inthread 1: a thread, as any source would make it. 2: the maker SAYS for which base of the library the thread works (relative forms only) */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <proto/dos.h>
void *tlib_own; static int own(struct Library *base) { tlib_own = base; return TRUE; } ADD2INITLIB(own, 0)
static volatile int go, done; static int op; static void *result; static FILE *f;
#ifdef RELATIVE
extern char *__aros_getoffsettable(void); extern void __aros_setoffsettable(void *base);
#define HERE __aros_getoffsettable()
extern void *__aros_getbase_PosixCBase(void);
#define POSIXC __aros_getbase_PosixCBase()
#define SAY(b) __aros_setoffsettable(b)
#else
#define HERE NULL
extern struct Library *PosixCBase;
#define POSIXC PosixCBase
#define SAY(b)
#endif
static void *act(void *a)
{
    if (a) SAY(a);
    switch (op) {
    case 'o': result = (void *)stdout; break;
    case 'u': umask(027); result = NULL; break;
    case 'V': { mode_t v = umask(0); umask(v); result = (void *)(IPTR)v; break; }
    case 'p': result = (void *)POSIXC; break;
    case 'U': result = (void *)(IPTR)umask(022); break;
    case 'f': result = (void *)(IPTR)open("T:tlib.f", O_CREAT | O_RDWR | O_TRUNC, 0644); if ((int)(IPTR)result >= 0) write((int)(IPTR)result, "abc", 3); break;
    case 's': f = fopen("T:tlib.s", "w+"); if (f) fputs("abc", f); result = f; break;
    case 'S': result = (void *)(IPTR)(f ? fclose(f) : -9); f = NULL; break;
    case 'e': errno = 77; result = NULL; break;
    case 'E': result = (void *)(IPTR)errno; break;
    case 'k': while (!go) Delay(2); { void *b = malloc(100); if (b) memset(b, 1, 100); free(b); } umask(022); done = 1; break;
    case 'g': go = 1; break;
    case 'K': result = (void *)(IPTR)done; break;
    case 'z': errno = 0; break;
    case 'h': result = malloc(5000); if (result) memset(result, 5, 5000); break;
    case 'H': free(result); result = NULL; break;
    }
    return NULL;
}
void *Act(int what, int inthread) { pthread_t t; op = what; if (what == 'k') { int r; go = done = 0; r = pthread_create(&t, NULL, act, NULL); if (!r) pthread_detach(t); Delay(10); return (void *)(IPTR)r; } if (!inthread) act(NULL); else if (pthread_create(&t, NULL, act, inthread == 2 ? HERE : NULL)) return (void *)-99; else pthread_join(t, NULL); return result; }
void *Fd(int what, int fd) { char b[4]; return (void *)(IPTR)(what == 'r' ? (lseek(fd, 0, SEEK_SET) == 0 && read(fd, b, 3) == 3) : close(fd)); }
