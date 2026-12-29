/* Original project material, MIT licence. An ordinary C program that uses a block of a library after it has closed the library, and the library is gone. usage: lent CASE...
 *   m  main() loads it, gets a block, closes, it is unloaded: is the block whole? Then free() of it, and all goes on   t  the same in a thread, which ends; main() looks
 *   s  another program had loaded it and still lives; we open it as well, get a block, and close                       o  as s, but it stays loaded because the other has it open
 *   p  the library takes 20000 blocks of 100 bytes that stay out, then gives them back: how long, in ticks of 1/50 s
 *   n  100 rounds of m without looking: bytes for each round after the tenth                                           f  as n, but free() after the unloading */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#define LIB "givethree.library"
#define CALL(b, n, type) ((type)__AROS_GETVECADDR(b, n))
#define More(b, n) CALL(b, 7, unsigned char *(*)(int))(n)
#define Back(b, m) CALL(b, 9, void (*)(void *))(m)
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, LIB); Permit(); return l; }
static int unload(void) { struct Library *l; int i; for (i = 0; i < 20 && there(); i++) { Forbid(); l = there(); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there()) Delay(2); } return !there(); }
static void churn(void) { static APTR a[200]; int i, k; for (i = 0; i < 200; i++) if ((a[i] = AllocMem(i < 40 ? 66000 : 5100, MEMF_ANY))) memset(a[i], 0xEE, i < 40 ? 66000 : 5100); for (i = 0; i < 200; i++) if (a[i]) FreeMem(a[i], i < 40 ? 66000 : 5100); }
static int whole(unsigned char *m) { int i; if (!m) return 0; for (i = 0; i < 5000; i++) if (m[i] != (unsigned char)(i * 7)) return 0; return 1; }
static unsigned char *take(void) { struct Library *l = OpenLibrary(LIB, 0); unsigned char *m = l ? More(l, 5000) : NULL; if (l) CloseLibrary(l); return m; }
static void *thread(void *x) { return take(); }
static volatile int ready, go, keeps; static struct Task *me;
static void other(void) { struct Library *l = OpenLibrary(LIB, 0); if (!keeps) CloseLibrary(l); ready = 1; while (!go) Delay(1); if (keeps) CloseLibrary(l); Signal(me, SIGBREAKF_CTRL_F); }
int main(int argc, char **argv)
{
    char *p = argc > 1 ? argv[1] : ""; unsigned char *m; int i; me = FindTask(NULL);
    for (; *p; p++) {
        if (*p == 'n' || *p == 'f') { IPTR a = 0; for (i = 0; i < 110; i++) { if (i == 10) a = AvailMem(MEMF_ANY); m = take(); if (!unload()) puts("NOT unloaded"); if (*p == 'f') free(m); } printf("%c: bytes for each round %ld\n", *p, (long)((IPTR)a - AvailMem(MEMF_ANY)) / 100); continue; }
        if (*p == 'p') { static unsigned char *b[20000]; struct Library *l = OpenLibrary(LIB, 0); struct DateStamp x, y; int r; DateStamp(&x); for (r = 0; r < 200; r++) { for (i = 0; i < 20000; i++) b[i] = More(l, 100); for (i = 0; i < 20000; i++) Back(l, b[i]); } DateStamp(&y); CloseLibrary(l); unload(); printf("p: %ld ticks\n", (long)((y.ds_Minute - x.ds_Minute) * 3000 + y.ds_Tick - x.ds_Tick)); continue; }
        if (*p == 's' || *p == 'o') { ready = go = 0; keeps = *p == 'o'; CreateNewProcTags(NP_Entry, (IPTR)other, NP_Name, (IPTR)"other", TAG_DONE); while (!ready) Delay(1); }
        if (*p == 't') { pthread_t t; void *r = NULL; pthread_create(&t, NULL, thread, NULL); pthread_join(t, &r); m = r; } else m = take();
        if (*p != 'o' && !unload()) puts("NOT unloaded"); churn(); i = whole(m);
        printf("%c: %s\n", *p, i ? "whole" : "LOST"); fflush(stdout); if (i) { free(m); churn(); m = malloc(5000); free(m); }
        if (*p == 's' || *p == 'o') { go = 1; Wait(SIGBREAKF_CTRL_F); Delay(5); unload(); }
    }
    puts("done"); return 0;
}
