/* Original project material, MIT licence. Streams that are handed on. docs/a-stream-says-whose-it-is.md
 *   streams X Y      X, Y: libraries of slib.c in any two forms          streams puts HEX TEXT        (used by itself)        streams speed */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <proto/exec.h>
#include <proto/dos.h>
struct Library *SlibBase; IPTR Do(int what, IPTR n, char *t);
static struct Library *X, *Y;
static IPTR in(struct Library *l, int w, IPTR n, char *t) { SlibBase = l; return Do(w, n, t); }
static const char *text(const char *f) { static char b[100]; int k; BPTR h = Open(f, MODE_OLDFILE); if (!h) return "(no file)"; k = Read(h, b, 99); Close(h); b[k < 0 ? 0 : k] = 0; for (k = 0; b[k]; k++) if (b[k] == '\n') b[k] = '/'; return b; }
static int say(FILE *f, char *t) { errno = 0; return fputs(t, f) < 0 || fflush(f) ? -errno : (int)strlen(t); }
int main(int argc, char **argv)
{
    FILE *f, *g; long k, m; char c[80];
    if (!strcmp(argv[1], "puts")) { f = (FILE *)strtoul(argv[2], NULL, 16); printf("  another program writes: %d\n", say(f, "B\n")); return 0; }
    if (!strcmp(argv[1], "open")) { f = fopen("T:p", "w"); say(f, "A\n"); sprintf(c, "C:streams puts %lx", (long)f); SystemTagList(c, NULL); printf("  file: %s\n", text("T:p")); f = NULL; printf("%s", ""); k = (long)Open("T:addr", MODE_NEWFILE); Write((BPTR)k, c, strlen(c)); Write((BPTR)k, "\n", 1); Close((BPTR)k); return 0; }
    if (!strcmp(argv[1], "late")) { const char *b = strstr(text("T:addr"), "puts "); FILE *o = (FILE *)(b ? strtoul(b + 5, NULL, 16) : 0); int r; printf("  address %s, number in it %d;", o == stdin ? "of my stdin" : o == stdout ? "of my stdout" : o == stderr ? "of my stderr" : "none of my three", fileno(o)); r = say(o, "late\n"); printf("  after its opener's end: %d, ", r); printf("file: %s\n", text("T:p")); return 0; }
    if (!strcmp(argv[1], "child")) { pid_t c; int st = 0, n; Y = OpenLibrary(argv[2], 0); f = fopen("T:c1", "w"); fflush(stdout);
        if (!(c = vfork())) { n = open("T:c2", O_CREAT | O_TRUNC | O_WRONLY, 0666); dup2(n, fileno(f)); st = in(Y, 'W', (IPTR)f, "Y in the child\n"); _exit(st < 0 ? 99 : st); }
        waitpid(c, &st, 0); k = in(Y, 'W', (IPTR)f, "Y in the parent\n"); printf("F13 child %d, parent %ld; ", WEXITSTATUS(st), k); printf("parent's file: %s, ", text("T:c1")); printf("child's: %s\n", text("T:c2")); fclose(f); return 0; }
    if (!strcmp(argv[1], "speed")) { clock_t a; int i, r, w; Y = OpenLibrary("sone.library", 0); f = fopen("NIL:", "w"); g = (FILE *)in(Y, 'o', 0, "NIL:");
        for (w = 0; w < 3; w++) { printf("%s", w == 0 ? "program, its own stream:" : w == 1 ? "library, its own:" : "library, its client's:"); for (r = 0; r < 5; r++) { a = clock(); if (w) in(Y, 'Q', (IPTR)(w == 1 ? g : f), 0); else for (i = 0; i < 1000000; i++) fputc('x', f); printf(" %ld", (long)(clock() - a)); } printf("\n"); } return 0; }
    if (!(X = OpenLibrary(argv[1], 0)) || !(Y = OpenLibrary(argv[2], 0))) return 20;
    printf("%s, %s\n", argv[1], argv[2]);
    f = (FILE *)in(X, 'o', 0, "T:f1"); m = fileno(f); k = in(Y, 'W', (IPTR)f, "Y\n"); printf("F1 Y writes to X's stream: %ld, ", k); printf("%s\n", text("T:f1"));
    k = in(Y, 'w', m, "n\n"); printf("F2 Y writes to X's number: %ld\n", k);
    k = say(f, "A\n"); printf("F3 A writes himself: %ld, %s\n", k, text("T:f1"));
    k = in(Y, 'z', (IPTR)f, NULL); printf("F4 Y closes it: %ld, X's number then: %ld\n", k, (long)in(X, 'w', m, "late\n")); if (k) in(X, 'z', (IPTR)f, NULL);
    f = (FILE *)in(X, 'o', 0, "T:f5a"); m = fileno(f); in(X, 'z', (IPTR)f, NULL); k = in(X, 'O', 0, "T:f5b"); printf("F5 X closed it; number %s given again; Y writes to the old stream: ", k == m ? "is" : "NOT"); printf("%ld, ", (long)in(Y, 'W', (IPTR)f, "old\n")); in(X, 'c', k, 0); printf("other file: %s\n", text("T:f5b"));
    f = fopen("T:f7", "w"); k = in(Y, 'W', (IPTR)f, "Y\n"); printf("F7 Y writes to A's stream: %ld, %s\n", k, text("T:f7")); fclose(f);
    m = open("T:f8", O_CREAT | O_TRUNC | O_WRONLY, 0666); g = (FILE *)in(X, 'd', m, NULL); k = in(X, 'W', (IPTR)g, "X\n"); printf("F8 X's stream on A's number: X %ld, ", k); printf("Y %ld, ", (long)in(Y, 'W', (IPTR)g, "Y\n")); printf("%s, ", text("T:f8")); k = in(X, 'z', (IPTR)g, NULL); printf("closed %ld, A's number then %d\n", k, (int)write(m, "x", 1));
    fflush(stdout); k = in(X, 'P', 0, "F9 X's stdout reaches this program\n"); 
    f = (FILE *)in(X, 'o', 0, "T:f6"); in(Y, 'W', (IPTR)f, "Y\n"); CloseLibrary(X); { APTR z; int i; for (i = 0; i < 3; i++) if ((z = AllocMem(~0UL >> 2, MEMF_ANY))) FreeMem(z, ~0UL >> 2); }
    Forbid(); k = (long)FindName(&SysBase->LibList, argv[1]); Permit(); printf("F6 X %s; ", k ? "STAYS" : "is gone"); fflush(stdout); if (!k) printf("A writes to its stream: %d, Y: %ld\n", say(f, "gone\n"), (long)in(Y, 'W', (IPTR)f, "gone\n"));
    CloseLibrary(Y); return 0;
}
