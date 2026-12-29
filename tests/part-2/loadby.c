/* Original project material, MIT licence. Who loaded the library? usage: loadby CASES
 *   p the program   t a thread of it, which ends at once   u a thread of a thread     k a thread that is still there when it is unloaded   n as t, and says the name   : opens the library, takes a block, closes it. Then it is unloaded, the PROGRAM lives. G2: the block is whole */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
APTR TaskResBase;
#define NAME "givethre1.library"
#define N 3000
static unsigned char *block;
static void *load(void *a) { struct Library *l = OpenLibrary(NAME, 0); if (l) { block = ((void *(*)(int))__AROS_GETVECADDR(l, 7))(N); if (block) memset(block, 5, N); CloseLibrary(l); } return NULL; }
static void *deeper(void *a) { pthread_t t; pthread_create(&t, NULL, load, NULL); pthread_join(t, NULL); return NULL; }
static volatile int go, loaded; static void *stays(void *a) { load(NULL); loaded = 1; while (!go) Delay(1); return NULL; }
static IPTR mine, his; static void *tells(void *a) { his = CurrentTaskRun(); load(NULL); return NULL; }
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, NAME); Permit(); return l; }
int main(int argc, char **argv)
{
    char *c; int i, n; pthread_t t; struct Library *l; void *m[300];
    for (c = argv[1]; *c; c++) {
        Forbid(); if ((l = there())) RemLibrary(l); Permit();
        if (there()) { printf("    %c: loaded before, no statement\n", *c); continue; }
        block = NULL; if (*c == 'p') load(NULL); else if (*c == 'k') { go = loaded = 0; pthread_create(&t, NULL, stays, NULL); while (!loaded) Delay(1); }
        else if (*c == 'n') { TaskResBase = OpenResource("task.resource"); if (!TASKRES_HASRUNS(TaskResBase)) continue; mine = CurrentTaskRun(); pthread_create(&t, NULL, tells, NULL); pthread_join(t, NULL); printf("    n: program %lx, thread %lx\n", (long)mine, (long)his); }
        else { pthread_create(&t, NULL, *c == 't' ? load : deeper, NULL); pthread_join(t, NULL); }
        if (!block) { printf("    %c: no block\n", *c); continue; }
        Forbid(); if ((l = there())) RemLibrary(l); Permit();
        for (i = 0; i < 300; i++) if ((m[i] = AllocMem(i < 150 ? N + 64 : 1000, MEMF_ANY))) memset(m[i], 9, i < 150 ? N + 64 : 1000);
        for (i = n = 0; i < N; i++) n += block[i] == 5;
        for (i = 0; i < 300; i++) if (m[i]) FreeMem(m[i], i < 150 ? N + 64 : 1000);
        printf("    %c: unloaded: %s; %d of %d whole\n", *c, there() ? "NO" : "yes", n, N); fflush(stdout); if (*c == 'k') { go = 1; pthread_join(t, NULL); }
    }
    return 0;
}
