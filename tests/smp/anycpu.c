/* Original project material, MIT licence. On SMP a task stays on one processor
 * unless it asks. This asks for the process that runs it, the Shell of the test;
 * its children inherit it. "anycpu seen" then starts 8 busy processes and tells
 * on which processors they ran: without that, a pass on SMP says nothing. */
#include <dos/dostags.h>
#include <exec/tasks.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <sched.h>
#include <stdio.h>
APTR TaskResBase;
static volatile unsigned long seen[8]; static volatile int ready[8]; static struct Task *parent; static struct SignalSemaphore sem; static int next;
static void busy(void)
{
    int me, i; volatile long k;
    ObtainSemaphore(&sem); me = next++; ReleaseSemaphore(&sem);
    for (i = 0; i < 400; i++) { for (k = 0; k < 100000; k++); seen[me] |= 1UL << sched_getcpu(); }
    ObtainSemaphore(&sem); ready[me] = 1; ReleaseSemaphore(&sem);
}
int main(int argc, char **argv)
{
    unsigned long all = 0; int i, n, t;
    if (!(TaskResBase = OpenResource("task.resource"))) return 20;
    i = SetTaskAffinity(NULL, (APTR)TASKAFFINITY_ANY);
    if (argc < 2) return 0;
    InitSemaphore(&sem);
    for (n = 0; n < 8; n++) CreateNewProcTags(NP_Entry, (IPTR)busy, NP_Name, (IPTR)"busy", NP_StackSize, 65536, TAG_DONE);
    for (t = 0; t < 1000; t++) { ObtainSemaphore(&sem); for (n = i = 0; i < 8; i++) n += ready[i]; ReleaseSemaphore(&sem); if (n == 8) break; Delay(5); }
    for (i = 0; i < 8; i++) all |= seen[i];
    printf("affinity %d, finished %d, processors 0x%lx\n", (int)SetTaskAffinity(NULL, (APTR)TASKAFFINITY_ANY), n, all);
    return 0;
}
