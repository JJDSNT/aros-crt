/* Original project material, MIT licence. When is a run told to be over for good (TNA_LASTUSE), in all kinds of life that we know?
 * usage: lastuse CASE...    each case runs this program again (`do CASE ADDRESS`), or makes tasks; a hook writes down all that task.resource tells.
 * The judge knows no mechanism. For each run that was seen: told once; nobody who works in it does anything after that; not before TNA_RUNENDS, if that comes; its first task is the
 * one that began it; a task removed by another is in none of exec's lists any more. "told under Forbid()": there a hook can not wait, so not close a file. lastuse speed [OTHERS]: what threads and programs cost */
#include <exec/exec.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
#include <utility/hooks.h>
#include <aros/libcall.h>
#include <aros/cpu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>
#include <sys/wait.h>
#ifndef TNA_LASTUSE
#define TNA_LASTUSE 6
#endif
#define TaskResBase (SysBase->lb_TaskResBase)
enum { WORK = 100, BAD };
struct Shared { volatile LONG n, forbidden; struct Task *volatile added, *volatile victim, *volatile mainp; struct { int kind; IPTR run, moved; struct Task *task, *first; } e[6000]; } *s;
static void note(int kind, IPTR run, struct Task *task, struct Task *first, IPTR moved) { Forbid(); if (s->n < 6000) { int i = s->n++; s->e[i].kind = kind; s->e[i].run = run; s->e[i].task = task; s->e[i].first = first; s->e[i].moved = moved; } Permit(); }
static void work(void) { note(WORK, CurrentTaskRun(), FindTask(NULL), NULL, 0); }
static int listed(struct Task *t) { struct Node *n; int f = 0; Disable(); for (n = SysBase->TaskReady.lh_Head; n->ln_Succ; n = n->ln_Succ) f |= n == &t->tc_Node; for (n = SysBase->TaskWait.lh_Head; n->ln_Succ; n = n->ln_Succ) f |= n == &t->tc_Node; Enable(); return f; }
AROS_UFH3(static IPTR, hears, AROS_UFHA(struct Hook *, h, A0), AROS_UFHA(struct Task *, task, A2), AROS_UFHA(struct TaskNotifyMsg *, m, A1))
{
    AROS_USERFUNC_INIT
    if (m->tnm_Action == TNA_ADDED) s->added = task;
    if (m->tnm_Action == TNA_RUNENDS && (m->tnm_Run & 1)) note(TNA_RUNENDS, m->tnm_Run, task, NULL, 0);
    if (m->tnm_Action == TNA_LASTUSE && (m->tnm_Run & 1) && SysBase->TDNestCnt >= 0) s->forbidden++;       /* one CPU */
    if (m->tnm_Action == TNA_LASTUSE) { if (s->victim && listed(s->victim)) note(BAD, m->tnm_Run, task, NULL, 0); note(TNA_LASTUSE, m->tnm_Run, task, m->tnm_Parent, m->tnm_Former); }
    return 0;
    AROS_USERFUNC_EXIT
}
/* --- what the cases do --- */
static void *shortone(void *a) { work(); return a; }
static void *longone(void *a) { int i; for (i = 0; i < 4; i++) { work(); Delay(5); } work(); return a; }
static void *chainone(void *a) { pthread_t t; if ((IPTR)a > 1) { pthread_create(&t, NULL, chainone, (void *)((IPTR)a - 1)); pthread_detach(t); } Delay(5); work(); return a; }
static void *forever(void *a) { for (;;) { work(); Delay(2); pthread_testcancel(); } return a; }
static struct TaskPlace place[2];
static void proc(void) { work(); }
static void plain(void) { work(); }
static void plainwaits(void) { work(); Wait(0); }
static struct Task *task_(void *pc, APTR user)
{
    struct { struct Task t; UBYTE stack[32768]; } *m = NULL; struct MemList *ml = AllocMem(sizeof(*ml), MEMF_PUBLIC | MEMF_CLEAR); m = AllocMem(sizeof *m, MEMF_PUBLIC | MEMF_CLEAR);
    ml->ml_NumEntries = 1; ml->ml_ME[0].me_Addr = m; ml->ml_ME[0].me_Length = sizeof *m; NEWLIST(&m->t.tc_MemEntry); AddHead(&m->t.tc_MemEntry, &ml->ml_Node);
    m->t.tc_Node.ln_Type = NT_TASK; m->t.tc_Node.ln_Name = "lastuse plain"; m->t.tc_SPLower = m->stack; m->t.tc_SPUpper = m->stack + sizeof m->stack; m->t.tc_UserData = user;
    return AddTask(&m->t, pc, NULL);
}
static void plainmakes(void) { work(); OfferTaskRun(&place[0], CurrentTaskRun(), &place[0]); task_(plain, &place[0]); work(); }       /* the child runs after us: same priority */
static int helper(const char *c)
{
    pthread_t t; int i; char b[80];
    #define IS(x) !strcmp(c, x)
    s->mainp = FindTask(NULL); work();
    if (IS("exit")) exit(3);
    if (IS("Exit")) Exit(5);
    if (IS("join")) { pthread_create(&t, NULL, longone, NULL); pthread_join(t, NULL); work(); }
    if (IS("late")) { pthread_create(&t, NULL, longone, NULL); pthread_detach(t); Delay(2); work(); Exit(0); }
    if (IS("cancel")) { pthread_create(&t, NULL, forever, NULL); Delay(5); work(); exit(0); }
    if (IS("chain")) { pthread_create(&t, NULL, chainone, (void *)5); pthread_detach(t); work(); Exit(0); }
    if (IS("many")) { for (i = 0; i < 100; i++) { while (pthread_create(&t, NULL, i % 3 ? shortone : chainone, (void *)(IPTR)(i % 4))) Delay(1); pthread_detach(t); } work(); Exit(0); }
    if (IS("threadgoes")) { pthread_create(&t, NULL, forever, NULL); s->victim = s->added; Delay(5); Forbid(); RemTask(s->victim); s->victim = NULL; Permit(); work(); Exit(0); }
    if (IS("neverran") && TASKRES_HASPLACES(TaskResBase)) { struct Process *p; OfferTaskRun(&place[0], CurrentTaskRun(), &place[0]); Forbid(); p = CreateNewProcTags(NP_Entry, (IPTR)proc, NP_UserData, (IPTR)&place[0], TAG_DONE); s->victim = (struct Task *)p; RemTask((struct Task *)p); s->victim = NULL; Permit(); work(); }
    if (IS("nomaking") && TASKRES_HASPLACES(TaskResBase)) { OfferTaskRun(&place[0], CurrentTaskRun(), &place[0]); LeaveTaskRun(&place[0]); work(); }
    if (IS("nested")) { sprintf(b, "C:lastuse do join %p", s); SystemTagList(b, NULL); work(); }
    if (IS("vforkexit")) { pid_t p = vfork(); if (!p) { work(); _exit(0); } waitpid(p, &i, 0); work(); }
    if (IS("vforkexec")) { pid_t p; sprintf(b, "%p", s); p = vfork(); if (!p) { work(); execl("C:lastuse", "lastuse", "do", "join", b, NULL); _exit(1); } waitpid(p, &i, 0); work(); }
    if (IS("maingoes")) { pthread_create(&t, NULL, longone, NULL); pthread_detach(t); Wait(0); }
    if (IS("selfgoes")) { work(); RemTask(NULL); }
    return 0;
}
static BPTR seg;
static void runsit(void) { char *a = AllocVec(80, MEMF_CLEAR); work(); sprintf(a, "do selfgoes %p\n", s); RunCommand(seg, 65536, a, strlen(a)); work(); }
static int judge(const char *name)
{
    static struct { IPTR run; int told, at, last, ends, works; struct Task *first, *is; IPTR moved; } r[3000]; int n = 0, i, k, wait, bad, runs = 0, moved = 0; IPTR mine = CurrentTaskRun(); char why[120];
    for (wait = 0; wait < 60; wait++) {
        n = 0; bad = 0; why[0] = 0; moved = 0; Forbid(); runs = s->n;
        for (i = 0; i < runs; i++) {
            if (s->e[i].run == mine) continue;
            for (k = 0; k < n && r[k].run != s->e[i].run; k++); if (k == n) { memset(&r[n], 0, sizeof r[0]); r[n++].run = s->e[i].run; }
            if (s->e[i].kind == TNA_LASTUSE) { r[k].told++; r[k].at = i; r[k].is = s->e[i].first; r[k].moved = s->e[i].moved; }
            else { r[k].last = i; if (s->e[i].kind == WORK) { if (!r[k].works++) r[k].first = s->e[i].task; } if (s->e[i].kind == BAD) { bad++; strcpy(why, "the removed task was still there; "); } }
        }
        Permit();
        for (k = 0; k < n; k++) {
            if (r[k].moved) moved++;
            if (r[k].told != 1) { bad++; sprintf(why + strlen(why) % 60, "run %ld told %d times; ", (long)r[k].run, r[k].told); }
            else if (r[k].at < r[k].last) { bad++; sprintf(why + strlen(why) % 60, "run %ld told too early; ", (long)r[k].run); }
            else if (r[k].is && r[k].first && r[k].is != r[k].first && strncmp(name, "vfork", 5)) { bad++; sprintf(why + strlen(why) % 60, "run %ld: another first task; ", (long)r[k].run); }
        }
        if (!bad && wait > 5) break; Delay(5);
    }
    printf("%-11s %s  runs %d, record handed on in %d, events %d, told under Forbid() %ld  %s\n", name, bad ? "FAIL" : "pass", n, moved, runs, (long)s->forbidden, why); fflush(stdout); return bad;
}
AROS_UFH3S(LONG, nothing, AROS_UFHA(char *, a, A0), AROS_UFHA(ULONG, l, D0), AROS_UFHA(struct ExecBase *, S, A6)) { AROS_USERFUNC_INIT return 0; AROS_USERFUNC_EXIT }
static double now(void) { struct timeval t; gettimeofday(&t, NULL); return t.tv_sec * 1e6 + t.tv_usec; }
static void waits(void) { Wait(SIGBREAKF_CTRL_C); }
/* others: so many processes more wait in the system, each in a run of its own. Medians are taken outside */
static void speed(int others)
{
    int i, k, n = 200000; pthread_t t; double a; char *q = AllocVec(80, MEMF_CLEAR); static struct Process *w[4000]; struct TaskPlace p;
    for (i = 0; i < others; i++) if (!(w[i] = CreateNewProcTags(NP_Entry, (IPTR)waits, NP_StackSize, 8192, TAG_DONE))) { printf("only %d others\n", others = i); break; }
    Delay(25);
    for (k = 0; k < 3; k++) {
        a = now(); for (i = 0; i < 10000; i++) { pthread_create(&t, NULL, (void *(*)(void *))FindTask, NULL); pthread_join(t, NULL); } printf("others %d thread %.2f us  ", others, (now() - a) / 10000);
        a = now(); for (i = 0; i < n; i++) { strcpy(q, "\n"); if (RunCommand(seg, 65536, q, 1)) return; } printf("program %.3f us  ", (now() - a) / n);
        if (TASKRES_HASPLACES(TaskResBase)) { IPTR run = CurrentTaskRun(); a = now(); for (i = 0; i < 1000000; i++) { OfferTaskRun(&p, run, &p); LeaveTaskRun(&p); } printf("offer and leave %.3f us", now() * 1e-6 - a * 1e-6); }
        printf("\n"); fflush(stdout);
    }
    for (i = 0; i < others; i++) Signal((struct Task *)w[i], SIGBREAKF_CTRL_C); Delay(50);
}
int main(int argc, char **argv)
{
    static struct Hook hook; int i, bad = 0; char b[80];
    if (argc == 4 && !strcmp(argv[1], "do")) { s = (struct Shared *)strtoul(argv[3], NULL, 16); return helper(argv[2]); }
    if (argc > 1 && !strcmp(argv[1], "speed")) { { static struct { IPTR size; BPTR next; struct FullJumpVec v; } h __attribute__((aligned(16))); h.size = sizeof h; __AROS_SET_FULLJMP(&h.v, nothing); seg = MKBADDR(&h.next); } speed(argc > 2 ? atoi(argv[2]) : 0); return 0; }
    s = AllocMem(sizeof *s, MEMF_PUBLIC | MEMF_CLEAR); hook.h_Entry = (HOOKFUNC)hears; AddTaskNotifyHook(&hook); seg = LoadSeg("C:lastuse");
    for (i = 1; i < argc; i++) {
        char *c = argv[i]; Delay(10); s->n = 0; s->forbidden = 0; s->victim = NULL; sprintf(b, "do %s %p\n", c, s);
        if (!strcmp(c, "process")) CreateNewProcTags(NP_Entry, (IPTR)proc, TAG_DONE);
        else if (!strcmp(c, "task")) task_(plain, NULL);
        else if (!strcmp(c, "taskgoes")) { struct Task *t = task_(plainwaits, NULL); Delay(5); s->victim = t; Forbid(); RemTask(t); s->victim = NULL; Permit(); }
        else if (!strcmp(c, "tasktask")) { if (TASKRES_HASPLACES(TaskResBase)) task_(plainmakes, NULL); }
        else if (!strcmp(c, "selfgoes")) CreateNewProcTags(NP_Entry, (IPTR)runsit, NP_StackSize, 65536, NP_Cli, TRUE, TAG_DONE);
        else if (!strcmp(c, "flush")) { struct Library *l = OpenLibrary("asl.library", 0); CloseLibrary(l); AllocMem(~0UL >> 2, MEMF_ANY); l = OpenLibrary("asl.library", 0); CloseLibrary(l); AllocMem(~0UL >> 2, MEMF_ANY); }
        else if (!strcmp(c, "maingoes")) {
            struct Process *p = CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, FALSE, NP_StackSize, 65536, NP_Cli, TRUE, NP_Arguments, (IPTR)b, TAG_DONE);
            Delay(8); s->victim = (struct Task *)p; Forbid(); RemTask((struct Task *)p); s->victim = NULL; Permit();
        }
        else { char d[90]; sprintf(d, "C:lastuse %s", b); d[strlen(d) - 1] = 0; SystemTagList(d, NULL); }
        bad += judge(c) != 0;
    }
    printf("%d of %d cases fail\n", bad, argc - 1); fflush(stdout); RemTaskNotifyHook(&hook); return bad ? 10 : 0;
}
