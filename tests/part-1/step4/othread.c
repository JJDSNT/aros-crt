/* A thread of a program: in whose name does it run? With a C library. MIT licence.
 *   othread memory    a new thread cannot join its owner: it must not run for nobody */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <aros/libcall.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <resources/task.h>
APTR TaskResBase; static void *seen;
static void *whose(void) { struct TaskContext *c = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(FALSE) : NULL; return c ? c->tcx_Owner : NULL; }
static void *inner(void *a) { seen = whose(); return NULL; }
static void *outer(void *a) { pthread_t t; pthread_create(&t, NULL, inner, NULL); pthread_join(t, NULL); return whose(); }
/* BeginTaskContext() of a new thread fails, as without memory. Not AllocMem(): dos needs that before our code runs, and gives an alert */
static APTR old_begin; static struct Task *me_task; static volatile int fail, ran; static char hit[40] = "nobody";
static AROS_LH2(APTR, no_context, AROS_LHA(APTR, o, A0), AROS_LHA(ULONG, k, D0), struct Library *, base, 22, Task)
{
    AROS_LIBFUNC_INIT
    if (fail && FindTask(NULL) != me_task && FindTask(NULL)->tc_Node.ln_Name && !strncmp(FindTask(NULL)->tc_Node.ln_Name, "pthread", 7)) { const char *n = FindTask(NULL)->tc_Node.ln_Name; fail = 0; strncpy(hit, n ? n : "?", 39); return NULL; }
    return AROS_CALL2(APTR, old_begin, AROS_LCA(APTR, o, A0), AROS_LCA(ULONG, k, D0), struct Library *, base);
    AROS_LIBFUNC_EXIT
}
static void *quiet(void *a) { ran = 1; return whose(); }
static int memory(void *me)
{
    int k, i, bad = 0; me_task = FindTask(NULL); old_begin = SetFunction(TaskResBase, -22 * LIB_VECTSIZE, AROS_SLIB_ENTRY(no_context, Task, 22));
    for (k = 0; k < 40; k++) { pthread_t t; void *r = NULL; int e; ran = 0; fail = k & 1; e = pthread_create(&t, NULL, quiet, NULL); if (!e) pthread_join(t, &r);
        i = e || (k & 1 ? ran || r != PTHREAD_CANCELED : !ran || r != me); if (k < 2 || i) printf("   %d %s: create %d, ran %d, %s, asked by %s\n", k, k & 1 ? "fails" : "works", e, ran, r == me ? "for the run" : r == PTHREAD_CANCELED ? "PTHREAD_CANCELED" : "for nobody", hit);
        bad += i; fail = 0; strcpy(hit, "nobody"); }
    SetFunction(TaskResBase, -22 * LIB_VECTSIZE, old_begin);
    printf("%s M3 a thread that cannot join does not run, its joiner is told, and the next one works: %d of 40 wrong\n", bad ? "NOT" : "ok", bad); return bad ? 10 : 0;
}
int main(int argc, char **argv)
{
    pthread_t t; void *me, *r = NULL; int a, b; TaskResBase = OpenResource("task.resource"); me = whose();
    if (argc > 1) return memory(me);
    pthread_create(&t, NULL, outer, NULL); pthread_join(t, &r); a = me && r == me; b = me && seen == me;
    printf("%s P8 a thread of a program runs in the name of the run\n%s P8 a thread that this thread starts, too\n", a ? "ok" : "NOT", b ? "ok" : "NOT"); return a && b ? 0 : 10;
}
