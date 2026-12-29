/* Original project material, MIT licence. F109: at which step of vfork() in a thread is the list of the thread's own port damaged? usage: tport [TRIES [DIRECTORY [END]]]   END 1: the thread ends at once after _exit(), so together with the child; more: it waits so many ticks first
 * Looks at pr_MsgPort without a call of dos between the steps. An empty list: head = its tail field (+8 or +4), tail 0, tailpred = the list. Prints only from main() */
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define N 12
static struct { const char *at; long head, tail, pred; ULONG sig; int type; } seen[N]; static volatile int n, done; static volatile pid_t kid; static const char *where = "SYS:"; static int end;
static void look(const char *at)
{
    struct Process *p = (struct Process *)FindTask(NULL); struct List *l = &p->pr_MsgPort.mp_MsgList; if (n >= N) return;
    Forbid(); seen[n].at = at; seen[n].head = (char *)l->lh_Head - (char *)l; seen[n].tail = l->lh_Tail ? (char *)l->lh_Tail - (char *)l : 0; seen[n].pred = (char *)l->lh_TailPred - (char *)l; seen[n].sig = p->pr_Task.tc_SigRecvd; seen[n].type = p->pr_MsgPort.mp_SigBit; n++; Permit();
}
static void *thread(void *a)
{
    BPTR l; look("start"); l = Lock(where, SHARED_LOCK); look("Lock()"); if (l) UnLock(l); look("UnLock()");
    if ((kid = vfork()) == 0) { look("as the child"); _exit(4); }
    look("after _exit()"); if (end) { if (end > 1) Delay(end); done = 1; return NULL; } l = Lock(where, SHARED_LOCK); look("Lock() after"); if (l) UnLock(l); look("UnLock() after"); done = 1; return NULL;
}
int main(int argc, char **argv)
{
    int i, k, st, tries = argc > 1 ? atoi(argv[1]) : 1; if (argc > 2) where = argv[2]; if (argc > 3) end = atoi(argv[3]);
    for (i = 0; i < tries; i++) {
        pthread_t t; n = done = 0; kid = 0; pthread_create(&t, NULL, thread, NULL); for (k = 0; k < 100 && !done; k++) usleep(20000);
        printf("  try %d: %s\n", i, done ? "ended" : "THE THREAD STOPPED"); if (!done || !i) for (k = 0; k < n; k++) printf("    %-15s head %ld tail %ld pred %ld, signals %lx, bit %d\n", seen[k].at, seen[k].head, seen[k].tail, seen[k].pred, (long)seen[k].sig, seen[k].type);
        fflush(stdout); if (!done) return 20; pthread_join(t, NULL); st = -1; waitpid(kid, &st, 0); printf("    exit code %d (4)\n", WIFEXITED(st) ? WEXITSTATUS(st) : -1);
    }
    return 0;
}
