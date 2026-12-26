/* Original project material, MIT licence.
 *
 * T28, QA-027: memory belongs to the program, not to one of its threads.
 *   t28 real|pass|wrong join|detach
 *     real    a pthread takes and leaves blocks and ends; main() goes on
 *     pass    the same part, called as a function
 *     wrong   WRONG CASE: called, and the blocks are given back too early,
 *             as if they had gone with the thread
 * Afterwards other memory is taken from the system and written over, as any
 * program would do. A block that has been given back does not survive that.
 */
#define LOG "SYS:out/t28.log"
#include "note.h"
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#define SMALL 5000
#define LARGE 200000
#define OTHERS 48
static char *mine[2], *theirs[2];
static struct Task * volatile task;
static volatile int ran;
static int size(int i) { return i ? LARGE : SMALL; }
static int whole(const char *b, int n, int v) { int i; for (i = 0; i < n && b[i] == v; i++) ; return i == n; }
/* Is this task still in the system? The address is only compared. */
static int lives(struct Task *t)
{
    struct List *l[2] = { &SysBase->TaskReady, &SysBase->TaskWait };
    struct Node *n;
    int i, r = 0;
    Disable();
    for (i = 0; i < 2; i++) for (n = l[i]->lh_Head; n->ln_Succ; n = n->ln_Succ) if ((struct Task *)n == t) r = 1;
    Enable();
    return r;
}
static void *part(void *arg)
{
    int i;
    task = FindTask(NULL);
    for (i = 0; i < 2; i++) if ((theirs[i] = malloc(size(i)))) memset(theirs[i], 0x33, size(i));
    free(malloc(300));
    ran = 1;
    return arg;
}

int main(int argc, char **argv)
{
    static void *other[OTHERS];
    pthread_t t;
    char *more, *grown;
    int i, k, real, wrong, taken = 0, ok;
    if (argc < 3) return 20;
    real = argv[1][0] == 'r'; wrong = argv[1][0] == 'w';
    for (i = 0; i < 2; i++) { if (!(mine[i] = malloc(size(i)))) return 20; memset(mine[i], 0x55, size(i)); }
    for (k = 0; k < 3; k++) {
        if (k) for (i = 0; i < 2; i++) free(theirs[i]);
        ran = 0;
        if (!real) part(NULL);
        else {
            if (pthread_create(&t, NULL, part, NULL)) return 20;
            if (argv[2][0] == 'j') pthread_join(t, NULL); else pthread_detach(t);
            for (i = 0; i < 250 && (!ran || lives(task)); i++) Delay(2);
        }
    }
    note(F("ran %p thread gone %p\n"), ran, !real || !lives(task));
    if (wrong) for (i = 0; i < 2; i++) { memset(mine[i], 0xAA, size(i)); memset(theirs[i], 0xAA, size(i)); }
    for (i = 0; i < OTHERS; i++) if ((other[i] = AllocMem(65536, MEMF_ANY))) { memset(other[i], 0xAA, 65536); taken++; }
    note(F("others %p\n"), taken);
    note(F("mine %p %p\n"), whole(mine[0], SMALL, 0x55), whole(mine[1], LARGE, 0x55));
    ok = whole(theirs[0], SMALL, 0x33) && whole(theirs[1], LARGE, 0x33);
    note(F("theirs %p\n"), ok);
    more = wrong ? NULL : malloc(SMALL);
    if (more) memset(more, 0x66, SMALL);
    note(F("new %p\n"), more && whole(more, SMALL, 0x66));
    /* only now, for this may crash on damaged memory; the lines above stay */
    if (!wrong && ok && whole(mine[0], SMALL, 0x55)) {
        grown = realloc(mine[0], 3 * SMALL);
        note(F("grown %p\n"), grown && whole(grown, SMALL, 0x55));
        free(grown); free(theirs[0]); free(theirs[1]);
    } else note(F("grown %p\n"), 0);
    for (i = 0; i < OTHERS; i++) if (other[i]) FreeMem(other[i], 65536);
    note(F("main ends\n"), 0);
    if (wrong || !ok) Exit(0);
    return 0;
}
