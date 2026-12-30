/* Original project material, MIT licence. What the C library keeps for each opening, one function of the library for each. docs/shared-opening-client-state.md
 * Do(what, n, text): R srand(n)  r rand()  K strtok(text)  k its next word  g gmtime(n)  e getenv(text)  s a handler, number n, for SIGUSR1  H whose handler is there  l setlocale(text)
 *   L which locale  A atexit()  N errno = n  n errno
 *   G lgamma() of n/10, m its signgam   U getpwuid(n)   T strerror() of a dos error n   t localeconv()
 *   w writes text to the number n   C opens a file of its own and hands its number to the library named in text, which is to write to it: how much, or -errno
 *   W the same to a FILE   F as C, with a FILE
 *   o fopen(text)  z fclose  O open(text)  c close  d fdopen(n)  P text to stdout */
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <locale.h>
#include <math.h>
#include <pwd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <proto/exec.h>
#include <proto/dos.h>
static void h1(int s) { } static void h2(int s) { }
static void bye(void) { BPTR f = Open("SYS:out/end.txt", MODE_NEWFILE); if (f) { Write(f, "ran\n", 4); Close(f); } }
struct Library *NextBase; IPTR NextDo(int what, IPTR n, char *t);   /* the same function of another library: its stub, renamed by forms.sh */
IPTR Do(int what, IPTR n, char *t)
{
    void (*h)(int); time_t s = n;
    switch (what) {
    case 'R': srand(n); return 0;
    case 'r': return rand();
    case 'K': return (IPTR)strtok(t, " ");
    case 'k': return (IPTR)strtok(NULL, " ");
    case 'g': return (IPTR)gmtime(&s);
    case 'e': return (IPTR)getenv(t);
    case 's': return signal(SIGUSR1, n == 1 ? h1 : h2) == SIG_ERR;
    case 'H': h = signal(SIGUSR1, SIG_DFL); if (h != SIG_DFL) signal(SIGUSR1, h); return h == h1 ? 1 : h == h2 ? 2 : h == SIG_DFL ? 0 : 9;
    case 'l': return (IPTR)setlocale(LC_ALL, t);
    case 'L': return (IPTR)setlocale(LC_ALL, NULL);
    case 'A': return atexit(bye);
    case 'w': errno = 0; { long k = write(n, t, strlen(t)); return k < 0 ? -errno : k; }
    case 'W': errno = 0; { int k = fputs(t, (FILE *)n) < 0 || fflush((FILE *)n) ? -errno : (int)strlen(t); return k; }
    case 'F': { struct Library *l = NextBase = OpenLibrary(t, 0); FILE *f = fopen("T:chain", "w"); IPTR k = l && f ? NextDo('W', (IPTR)f, "from the first\n") : -999; if (f) fclose(f); if (l) CloseLibrary(l); return k; }
    case 'o': return (IPTR)fopen(t, "w");
    case 'Q': { int i; for (i = 0; i < 1000000; i++) fputc('x', (FILE *)n); return 0; }
    case 'z': return fclose((FILE *)n);
    case 'O': return open(t, O_CREAT | O_TRUNC | O_WRONLY, 0666);
    case 'c': return close(n);
    case 'd': return (IPTR)fdopen(n, "w");
    case 'P': return printf("%s", t) < 0 || fflush(stdout) ? -1 : 0;
    case 'C': { struct Library *l = NextBase = OpenLibrary(t, 0); int fd = open("T:chain", O_CREAT | O_TRUNC | O_WRONLY, 0666); IPTR k = l ? NextDo('w', fd, "from the first\n") : -999; close(fd); if (l) CloseLibrary(l); return k; }
    case 'G': lgamma((long)n / 10.0); return 0;
    case 'm': return signgam;
    case 'U': return (IPTR)getpwuid(n);
    case 'T': return (IPTR)strerror(n);
    case 't': return (IPTR)localeconv();
    case 'N': errno = n; return 0;
    case 'n': return errno;
    }
    return 0;
}
