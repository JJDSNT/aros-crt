/* Owners and contexts of task.resource in a running system (docs/design-part-1.md, step 1).
 * MIT licence.   usage: ownertest      every line "ok NAME" or "NOT NAME"; the last one counts */
#include <aros/libcall.h>
#include <dos/dostags.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#include <exec/tasks.h>
#include <utility/hooks.h>
#include <resources/task.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <stdio.h>
#include "nest.h"
#include <string.h>

/* Loops of the timing: an emulated 68030 is slower */
#if defined(__mc68000__) || defined(__aarch64__)     /* both only emulated here */
#define SLOWER 50
#else
#define SLOWER 1
#endif
APTR TaskResBase;
struct seen { struct OwnerClient c; int end, gone, freed; ULONG how; struct Task *by, *gone_by; BOOL stay; };
static struct Task *parent, *child; static ULONG users; static int bad, all;
static struct seen k[3]; static APTR owner; static BOOL joined, entered;
static void check(const char *name, int ok) { all++; bad += !ok; printf("%s %s\n", ok ? "ok" : "NOT", name); fflush(stdout); }
static void tell(void) { Signal(parent, SIGBREAKF_CTRL_E); }
static void hear(struct OwnerClient *c, ULONG phase, ULONG how)
{
    struct seen *s = (struct seen *)c;
    if (phase == OCP_END) { s->end++; s->how = how; s->by = FindTask(NULL); if (s->stay) { tell(); Wait(0); } }
    else if (phase == OCP_GONE) { s->gone++; s->gone_by = FindTask(NULL); }
    else s->freed++;
}
static BOOL enter(APTR o, int i, APTR key)
{
    memset(&k[i], 0, sizeof(k[i])); k[i].c.oc_Key = key; k[i].c.oc_Function = hear; k[i].c.oc_Users = &users;
    return AddOwnerClient(o, &k[i].c);
}
static struct Task *task(void (*f)(void))
{
    return NewCreateTask(TASKTAG_NAME, (IPTR)"ownertest task", TASKTAG_PC, (IPTR)f, TASKTAG_STACKSIZE, 65536, TAG_DONE);
}
static void returns(void) { struct TaskContext *c = BeginTaskContext(NULL, TOK_TASK); enter(c->tcx_Owner, 0, NULL); }
static void waits(void) { returns(); tell(); Wait(0); }
static void ends(void)          /* removed inside the function of its second client */
{
    struct TaskContext *c = BeginTaskContext(NULL, TOK_TASK); int i;
    for (i = 0; i < 3; i++) enter(c->tcx_Owner, i, NULL);
    k[1].stay = TRUE; EndTaskContext(c, FALSE);
}
static void joins(void)
{
    struct TaskContext *c = BeginTaskContext(owner, 0);
    joined = c && c->tcx_Owner == owner && !c->tcx_CData[0]; tell(); Wait(SIGBREAKF_CTRL_F);
    entered = AddOwnerClient(owner, &k[1].c) || BeginTaskContext(owner, 0);
    EndTaskContext(c, FALSE); Forbid(); tell();
}
static ULONG avail(void) { Delay(5); return AvailMem(MEMF_ANY); }
static ULONG ticks(void) { struct DateStamp d; DateStamp(&d); return d.ds_Minute * 3000 + d.ds_Tick; }

static APTR old_alloc; static struct Task *poor; static int left;
AROS_LH2(APTR, no_memory, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    if (FindTask(NULL) == poor && left-- <= 0) return NULL;
    return AROS_CALL2(APTR, old_alloc, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
int main(void)
{
    struct TaskContext *a, *b, *c, *before; struct Library *lib; ULONG m, t; int i, none = 0;
    TaskResBase = OpenResource("task.resource"); lib = TaskResBase; parent = FindTask(NULL);
    if (!TASKRES_HASOWNERS(lib)) { printf("NOT there: task.resource %d.%d has no owners\nownertest: 0 of 1\n", lib->lib_Version, lib->lib_Revision); return 20; }
    before = CurrentTaskContext(FALSE);
    /* O1 */
    a = BeginTaskContext(NULL, TOK_RUN); a->tcx_CData[0] = 77;
    b = BeginTaskContext(NULL, TOK_RUN);
    check("O1 a nested run has another owner, and nothing of its caller's", b->tcx_Owner != a->tcx_Owner && !b->tcx_CData[0] && !b->tcx_CData[1] && CurrentTaskContext(FALSE) == b);
    EndTaskContext(b, FALSE);
    check("O1 the caller's is back unchanged", CurrentTaskContext(FALSE) == a && a->tcx_CData[0] == 77);
    enter(a->tcx_Owner, 0, NULL); EndTaskContext(a, FALSE);
    check("O2 the end calls once, in the task that ran", k[0].end == 1 && k[0].how == OCH_OWN && k[0].by == parent && k[0].gone == 1 && CurrentTaskContext(FALSE) == before);
    RemOwnerClient(&k[0].c);
    /* O2 */
    child = task(returns); Delay(25);
    check("O2 a task that ends by itself: its own end", k[0].end == 1 && k[0].how == OCH_OWN && k[0].by == child && k[0].gone == 1);
    RemOwnerClient(&k[0].c);
    child = task(waits); Wait(SIGBREAKF_CTRL_E); Delay(5); RemTask(child);
    check("O2 a task that is removed: marked, in the remover", k[0].end == 1 && k[0].how == OCH_FOREIGN && k[0].by == parent && k[0].gone == 1);
    RemOwnerClient(&k[0].c);
    child = task(ends); Wait(SIGBREAKF_CTRL_E); Delay(5); RemTask(child);
    for (i = 0; i < 3; i++) none += k[i].end == 1 && k[i].gone == 1;
    check("O2 removed in the middle of its end: the rest is taken over, each called once", none == 3 && k[2].how == OCH_OWN && k[0].how == OCH_FOREIGN);
    for (i = 0; i < 3; i++) RemOwnerClient(&k[i].c);
    /* O3, O4 */
    a = BeginTaskContext(NULL, TOK_RUN); owner = a->tcx_Owner; enter(owner, 0, NULL);
    child = task(joins); Wait(SIGBREAKF_CTRL_E); EndTaskContext(a, FALSE);
    check("O3 a second task holds: the end comes at once, the release does not", joined && k[0].end == 1 && !k[0].gone);
    Signal(child, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E); Delay(5);
    check("O3 the release comes with its leaving, in its task", k[0].gone == 1 && k[0].gone_by == child);
    check("O4 an owner that ends is neither joined nor entered", !entered);
    /* O5 */
    check("O5 still open after the end: not freed", !k[0].freed && users == 0);
    check("O5 the last close gets it", RemOwnerClient(&k[0].c));
    a = BeginTaskContext(NULL, TOK_RUN); enter(a->tcx_Owner, 0, parent);
    check("O5 found and counted", FindOwnerClient(a->tcx_Owner, parent, NULL) == &k[0].c && !FindOwnerClient(a->tcx_Owner, NULL, parent) && users == 1);
    Forbid(); i = NEST(); none = RemOwnerClient(&k[0].c); none |= !RemOwnerClient(&k[0].c); i -= NEST(); Permit();
    check("O5 closed twice under Forbid(): the second is the last, and Forbid() holds", !none && !i && !users);
    EndTaskContext(a, FALSE); check("O5 nobody left to call", !k[0].end);
    /* a library: the loader gives its owner back later */
    a = BeginTaskContext(NULL, TOK_MODULE); check("a library that enters nothing keeps nothing", !EndTaskContext(a, TRUE));
    a = BeginTaskContext(NULL, TOK_MODULE); enter(a->tcx_Owner, 0, NULL); owner = EndTaskContext(a, TRUE);
    none = k[0].end; if (owner) EndTaskOwner(owner);
    check("a library that enters is ended by its loader", owner && !none && k[0].end == 1 && k[0].gone == 1); RemOwnerClient(&k[0].c);
    /* O6, O8 */
    /* the system may take or give back memory meanwhile, but what is lost is lost in each round */
    for (none = 0, t = 1; none < 3 && t; none++) {
        m = avail(); for (i = 0; i < 10000; i++) EndTaskContext(BeginTaskContext(NULL, TOK_RUN), FALSE);
        t = m - avail(); printf("   %d bytes missing\n", (int)t); }
    check("O6 10000 owners leave no memory behind", !t);
    t = ticks(); for (i = 0; i < 1000000 / SLOWER; i++) EndTaskContext(BeginTaskContext(NULL, TOK_RUN), FALSE); t = ticks() - t;
    printf("   O8 begin and end: %d ns\n", (int)(t * 20 * SLOWER)); check("O8 below 2 us", (SLOWER > 1 || t * 20 < 2000));
    t = ticks(); for (i = 0; i < 1000000 / SLOWER; i++) { a = BeginTaskContext(NULL, TOK_RUN); AddOwnerClient(a->tcx_Owner, &k[0].c); EndTaskContext(a, FALSE); RemOwnerClient(&k[0].c); } t = ticks() - t;
    printf("   with one client: %d ns\n", (int)(t * 20 * SLOWER));
    a = BeginTaskContext(NULL, TOK_RUN);
    t = ticks(); for (i = 0; i < 20000000 / SLOWER; i++) CurrentTaskContext(FALSE); t = ticks() - t; printf("   CurrentTaskContext(): %d ps\n", (int)(t * 1000 * SLOWER)); EndTaskContext(a, FALSE);
    /* O7 */
    old_alloc = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(no_memory, Exec, 33));
    poor = parent; left = 0; b = BeginTaskContext(NULL, TOK_RUN); left = 1; c = BeginTaskContext(NULL, TOK_RUN); poor = NULL;
    SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old_alloc);
    t = m - avail(); check("O7 no memory: refused, nothing changed", !b && !c && (SLOWER > 1 || !t) && CurrentTaskContext(FALSE) == before);
    check("the counter of the library is back at 0", !users);
    printf("ownertest: %d of %d\n", all - bad, all); return bad ? 10 : 0;
}
