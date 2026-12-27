/* A thread of a program: in whose name does it run? With a C library. MIT licence. */
#include <pthread.h>
#include <stdio.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <resources/task.h>
APTR TaskResBase; static void *seen;
static void *whose(void) { struct TaskContext *c = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(FALSE) : NULL; return c ? c->tcx_Owner : NULL; }
static void *inner(void *a) { seen = whose(); return NULL; }
static void *outer(void *a) { pthread_t t; pthread_create(&t, NULL, inner, NULL); pthread_join(t, NULL); return whose(); }
int main(void)
{
    pthread_t t; void *me, *r = NULL; int a, b; TaskResBase = OpenResource("task.resource"); me = whose();
    pthread_create(&t, NULL, outer, NULL); pthread_join(t, &r); a = me && r == me; b = me && seen == me;
    printf("%s P8 a thread of a program runs in the name of the run\n%s P8 a thread that this thread starts, too\n", a ? "ok" : "NOT", b ? "ok" : "NOT"); return a && b ? 0 : 10;
}
