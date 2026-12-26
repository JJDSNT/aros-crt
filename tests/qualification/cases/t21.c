/* Original project material, MIT licence.
 *
 * T21, QA-037: what ended threads leave behind. docs/complementary-test-set.md
 *   t21 KIND real|pass|wrong COUNT
 *     KIND p pthread with a key, q pthread, f process, k process with a key, t plain task
 *     pass    no C function is called; for p the key is set
 *     wrong   WRONG CASE: the same, and each loses 64 bytes
 */
#define LOG "SYS:out/t21.log"
#include "note.h"
#include <dos/dostags.h>
#include <exec/tasks.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WARM 20
static struct Task *parent;
static pthread_key_t key;
static char kind, how;
static volatile int good, destroyed;
static void destructor(void *v) { if (v == (void *)0x77) destroyed++; }

static void work(void)
{
    char b[32], *m;
    if (how == 'w') AllocMem(64, MEMF_ANY);
    if ((kind == 'p') && how == 'p') pthread_setspecific(key, (void *)0x77);
    if (how != 'r') { good++; return; }
    if (!(m = malloc(300))) return;
    memset(m, 1, 300); free(m);
    snprintf(b, sizeof b, "%d", 1234); errno = 5;
    if (kind == 'p' || kind == 'k') pthread_setspecific(key, (void *)0x77);
    if (!strcmp(b, "1234") && errno == 5) good++;
}
static void *thread(void *arg) { work(); return arg; }
static void task(void) { work(); Forbid(); Signal(parent, SIGBREAKF_CTRL_E); }

int main(int argc, char **argv)
{
    IPTR before = 0;
    int i, failed = 0, count;
    if (argc < 3) return 20;
    count = argc > 3 ? atoi(argv[3]) : 200; kind = argv[1][0]; how = argv[2][0]; parent = FindTask(NULL);
    if (pthread_key_create(&key, destructor)) return 20;
    for (i = 0; i < WARM + count; i++) {
        if (i == WARM) { Delay(25); before = AvailMem(MEMF_ANY); }
        if (kind == 'p' || kind == 'q') {
            pthread_t t;
            if (pthread_create(&t, NULL, thread, NULL) || pthread_join(t, NULL)) failed++;
            continue;
        }
        if (kind == 't') { if (!NewCreateTask(TASKTAG_PC, (IPTR)task, TASKTAG_NAME, (IPTR)"t21 task", TASKTAG_STACKSIZE, 32768, TAG_DONE)) { failed++; continue; } }
        else if (!CreateNewProcTags(NP_Entry, (IPTR)task, NP_Name, (IPTR)"t21 process", NP_StackSize, 32768, TAG_DONE)) { failed++; continue; }
        Wait(SIGBREAKF_CTRL_E);
    }
    Delay(25);
    before -= AvailMem(MEMF_ANY);
    note(F("result failed %p good %p destroyed %p lost %p count %p\n"), failed, good, destroyed, before, count);
    return 0;
}
