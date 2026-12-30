/* Original project material, MIT licence. A block of a library that was closed and unloaded: does it stay as long as somebody lives in whose name the library was opened, and go then?
 * usage: openers CASE...    needs givethree.library and chainx.library. The judge knows no mechanism: it stands in front of FreeMem() and sees when a watched block goes, how often, and
 * what else could run meanwhile. "ask" as the first word: LDModuleHeld() has to say the same each time (only where lddemon has it).
 *   closed      a program opened it, took a block, closed; ends          proc     the same in a process without any C memory of its own     thread   its main() has ended, a thread goes on
 *   both        two openers, one ends                                    twice    loaded two times, a holder for each, the second ends first     order   the first ends first
 *   module      the opener is another library, that is unloaded later    last     the block is given back by free() after the unloading: once, not twice
 *   removed     the opener is removed under Forbid(), 60 times, while others work with the C library: nobody else may run before Permit()
 *   stalled     another task is stopped at each allocation of its opening of the C library in turn, some of them with its lock; then the opener is removed under Forbid()
 *   nomem       each allocation of the opening fails in turn, library loaded; "load": the same while it is loaded: no block lost; what stays is counted
 *   asked       K6 judged by H1 and H8 as proposed, a hypothesis: each keeps what he had made, and only that
 *   asker       who did not open it asks for a block, in the opening of another one: told, not judged
 *   grow        bytes for each of 60 rounds of `closed`                  speed N  what an opening and a program cost, while N processes live that have opened five libraries */
#include <exec/exec.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <proto/debug.h>
#include <libraries/debug.h>
#include <intuition/intuitionbase.h>
#include <resources/task.h>
#include <utility/hooks.h>
#include <aros/libcall.h>
#include <aros/cpu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/time.h>
#define TaskResBase (SysBase->lb_TaskResBase)
#define Y "givethree.library"
#define X "chainx.library"
#define CALL(b, n, type) ((type)__AROS_GETVECADDR(b, n))
#define MORE(y) CALL(y, 7, unsigned char *(*)(int))(5000)
enum { W = 6 };
static struct Shared { unsigned char *volatile block[W]; volatile LONG freed[W], ready[W], go[W], opened[W]; struct Task *volatile task[W]; volatile IPTR module; APTR volatile from[60]; volatile LONG size[60]; volatile LONG gone[W], n, fail, failed, stall, stalled; struct Task *volatile failtask; volatile LONG ran, stop; } *s;
static int asks, bad; struct Library *DebugBase;
static void (*oldfree)(void); static void *(*oldalloc)(void);
AROS_LH2(static void, newfree, AROS_LHA(APTR, p, A1), AROS_LHA(IPTR, size, D0), struct ExecBase *, SysBase, 35, Exec)
{
    AROS_LIBFUNC_INIT
    int i; for (i = 0; i < W; i++) if (s->block[i] && !s->gone[i] && (UBYTE *)s->block[i] >= (UBYTE *)p && (UBYTE *)s->block[i] < (UBYTE *)p + size) { Forbid(); s->freed[i]++; Permit(); }
    AROS_CALL2NR(void, oldfree, AROS_LCA(APTR, p, A1), AROS_LCA(IPTR, size, D0), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
AROS_LH2(static APTR, newalloc, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    int i; APTR m;
    if (s->failtask == FindTask(NULL) && s->n < 60) { s->size[s->n] = size; s->from[s->n] = __builtin_return_address(0); }
    if (s->failtask == FindTask(NULL) && ++s->n == s->fail) { if (s->stall) { s->stalled = 1; while (s->stall) Delay(1); } else { s->failed++; return NULL; } }
    m = AROS_CALL2(APTR, oldalloc, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase);
    for (i = 0; i < W; i++) if (s->freed[i] && (UBYTE *)s->block[i] >= (UBYTE *)m && (UBYTE *)s->block[i] < (UBYTE *)m + size) s->gone[i] = 1;      /* somebody else has the place now */
    return m;
    AROS_LIBFUNC_EXIT
}
AROS_UFH3(static IPTR, hears, AROS_UFHA(struct Hook *, h, A0), AROS_UFHA(struct Task *, task, A2), AROS_UFHA(struct TaskNotifyMsg *, m, A1))
{
    AROS_USERFUNC_INIT
    if (m->tnm_Action == TNA_RUNENDS && m->tnm_Run && !(m->tnm_Run & 1)) s->module = m->tnm_Run;
    return 0;
    AROS_USERFUNC_EXIT
}
static BOOL held(IPTR module) { APTR base = OpenResource("lddemon.resource"); return AROS_LC1(BOOL, LDModuleHeld, AROS_LCA(IPTR, module, D0), APTR, base, 2, Lddemon); }
static struct Library *there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
/* the number of its last loading */
static IPTR unload(const char *n) { struct Library *l; int i; for (i = 0; i < 40 && there(n); i++) { Forbid(); l = there(n); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there(n)) Delay(1); } if (there(n)) { printf("  %s NOT unloaded\n", n); bad++; } return s->module; }
static int whole(int i) { int k; if (!s->block[i] || s->freed[i]) return 0; for (k = 0; k < 5000; k++) if (s->block[i][k] != (unsigned char)(k * 7)) return 0; return 1; }
static void take(int i) { struct Library *y = OpenLibrary(Y, 0); if (y) { s->opened[i] = 1; s->gone[i] = 1; s->block[i] = MORE(y); s->freed[i] = 0; s->gone[i] = 0; CloseLibrary(y); } }
static void waitfor(volatile LONG *p) { int i; for (i = 0; i < 500 && !*p; i++) Delay(1); if (!*p) { printf("  a helper did not answer\n"); bad++; } }
/* --- helpers --- */
static void holder(int i) { s->task[i] = FindTask(NULL); take(i); s->ready[i] = 1; while (!s->go[i]) Delay(1); }
static void proc(void) { holder((IPTR)FindTask(NULL)->tc_UserData); }
static void *threaded(void *i) { s->ready[(IPTR)i] = 1; while (!s->go[(IPTR)i]) Delay(1); return NULL; }
static int helper(const char *c)
{
    pthread_t t; int i = c[1] - '0'; void *own = malloc(100);
    if (*c == 'T') { s->task[i] = FindTask(NULL); take(i); pthread_create(&t, NULL, threaded, (void *)(IPTR)i); pthread_detach(t); Delay(2); Exit(0); }
    if (*c == 'A') { struct Library *y = there(Y); s->gone[i] = 1; s->block[i] = MORE(y); s->freed[i] = 0; s->gone[i] = 0; s->ready[i] = 1; while (!s->go[i]) Delay(1); free(own); return 0; }
    if (*c == 'R') { if (whole(0)) { unsigned char *n; s->gone[0] = 1; n = realloc(s->block[0], 6000); if (n) s->block[0] = n; s->freed[0] = 0; s->gone[0] = 0; } s->ready[i] = 1; free(own); return 0; }
    holder(i); free(own); return 0;
}
static void start(char kind, int i)
{
    char b[80]; s->ready[i] = s->go[i] = s->opened[i] = 0; s->block[i] = NULL; s->freed[i] = 0;
    if (kind == 'P') CreateNewProcTags(NP_Entry, (IPTR)proc, NP_UserData, (IPTR)i, NP_Name, (IPTR)"openers proc", TAG_DONE);
    else { sprintf(b, "Run >NIL: <NIL: openers do %c%d %p", kind, i, s); SystemTags(b, TAG_DONE); }
    waitfor(&s->ready[i]); if (kind == 'T') Delay(10);
}
static void say(const char *name, const char *when, int i, int stays, IPTR module)
{
    int ok = stays ? whole(i) : s->freed[i] == 1, q = !asks || !module || held(module) == stays;
    if (!ok || !q) bad++;
    printf("  %-8s %-44s %s  %s%s\n", name, when, stays ? "must stay" : "must go  ", ok ? "right" : stays ? "LOST" : s->freed[i] ? "FREED MORE THAN ONCE" : "KEPT", q ? "" : ", AND LDModuleHeld() SAYS OTHERWISE"); fflush(stdout);
}
static void end(int i) { s->go[i] = 1; Delay(20); }
static void one(const char *name, char kind) { IPTR m; start(kind, 0); m = unload(Y); say(name, "closed and unloaded, the opener lives", 0, 1, m); end(0); say(name, "the opener has ended", 0, 0, m); }
/* --- under Forbid(): nobody else may run before Permit() --- */
static void witness(void) { while (!s->stop) { Wait(SIGBREAKF_CTRL_F); s->ran++; } s->ready[3] = 0; }
static void works(void) { while (!s->stop) { struct Library *l = OpenLibrary("stdc.library", 0); CloseLibrary(l); s->n++; } Forbid(); s->ready[2]--; }
static void removed(void)
{
    int i, broke = 0, lost = 0, now = 0, kept = 0; struct Task *w; s->stop = 0; s->n = 0; s->ready[2] = 3; s->ready[3] = 1;
    w = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)witness, NP_Priority, 5, TAG_DONE); for (i = 0; i < 3; i++) CreateNewProcTags(NP_Entry, (IPTR)works, TAG_DONE);
    for (i = 0; i < 60; i++) {
        LONG before, f; struct Task *v; start('P', 0); unload(Y); lost += !whole(0); v = s->task[0]; Delay(1);
        Forbid(); before = s->ran; Signal(w, SIGBREAKF_CTRL_F); RemTask(v); f = s->freed[0]; if (s->ran != before) broke++; Permit();
        now += f == 1; Delay(3); kept += s->freed[0] != 1;
    }
    s->stop = 1; Signal(w, SIGBREAKF_CTRL_F); Delay(20); if (broke || lost || kept) bad++;
    printf("  removed  60 times: Forbid() broken %d, lost before %d, given back at once %d, a moment later %d, NOT given back %d; the others opened the C library %ld times\n", broke, lost, now, 60 - now - kept, kept, (long)s->n); fflush(stdout);
}
static void opensc(void) { struct Library *l; s->n = 0; Forbid(); s->failtask = FindTask(NULL); Permit(); l = OpenLibrary("stdc.library", 0); s->failtask = NULL; s->ready[1] = 1; if (l) CloseLibrary(l); }
static void stalled(void)
{
    int k, broke = 0, now = 0, later = 0, kept = 0, lost = 0; struct Task *w; s->stop = 0; s->ready[3] = 1; w = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)witness, NP_Priority, 5, TAG_DONE);
    for (k = 1; k < 60; k++) {
        LONG before, f; int i; start('P', 0); unload(Y); lost += !whole(0); s->ready[1] = s->stalled = 0; s->stall = 1; s->fail = k; CreateNewProcTags(NP_Entry, (IPTR)opensc, TAG_DONE);
        for (i = 0; i < 200 && !s->stalled && !s->ready[1]; i++) Delay(1);
        if (!s->stalled) { s->stall = 0; s->go[0] = 1; Delay(5); break; }
        Forbid(); before = s->ran; Signal(w, SIGBREAKF_CTRL_F); RemTask(s->task[0]); f = s->freed[0]; if (s->ran != before) broke++; Permit();
        s->stall = 0; waitfor(&s->ready[1]); Delay(3); if (f == 1) now++; else if (s->freed[0] == 1) later++; else kept++;
    }
    s->stop = 1; Signal(w, SIGBREAKF_CTRL_F); Delay(5); if (broke || lost || kept) bad++;
    printf("  stalled  at %d allocations: Forbid() broken %d, lost before %d, given back at once %d, by the one with the lock %d, NOT given back %d\n", k - 1, broke, lost, now, later, kept); fflush(stdout);
}
static void starving(void)
{
    int i = 0; struct Library *y; s->task[i] = FindTask(NULL); s->n = 0; Forbid(); s->failtask = FindTask(NULL); Permit(); y = OpenLibrary(Y, 0); s->failtask = NULL;
    if (y) { s->opened[i] = 1; s->gone[i] = 1; s->block[i] = MORE(y); s->freed[i] = 0; s->gone[i] = 0; CloseLibrary(y); } s->ready[i] = 1; while (!s->go[i]) Delay(1);
}
/* keeps it loaded, and has ended before the block is looked for: he is an opener too */
static void keeper(void) { struct Library *y = OpenLibrary(Y, 0); s->ready[1] = 1; while (!s->go[1]) Delay(1); CloseLibrary(y); }
/* no judge: by the letter of H1 who did not open is no holder. Told is what happens */
static void asks_only(void) { struct Library *y = there(Y); s->gone[0] = 1; s->block[0] = MORE(y); s->freed[0] = 0; s->gone[0] = 0; s->ready[0] = 1; while (!s->go[0]) Delay(1); }
static void asker(int program)
{
    s->ready[0] = s->go[0] = s->ready[1] = s->go[1] = 0; CreateNewProcTags(NP_Entry, (IPTR)keeper, TAG_DONE); waitfor(&s->ready[1]); if (program) start('A', 0); else { CreateNewProcTags(NP_Entry, (IPTR)asks_only, TAG_DONE); waitfor(&s->ready[0]); }
    printf("  asker    %s did not open it, and asked for a block: with the library loaded %s, ", program ? "a C program" : "a process", whole(0) ? "there" : "GONE"); s->go[1] = 1; Delay(5); unload(Y); printf("its only opener ended and it unloaded: %s, ", whole(0) ? "there" : "gone"); s->go[0] = 1; Delay(5); printf("the asker ended too: %s\n", s->freed[0] ? "gone" : "there"); fflush(stdout);
}
/* K6, by H1 and H8 as proposed (a hypothesis): judged only if asked for. A and B are programs that never opened it; the opener ends first */
static void asked(void)
{
    struct Library *y; IPTR m; int k; for (k = 0; k < W; k++) { s->ready[k] = s->go[k] = s->freed[k] = 0; s->block[k] = NULL; }
    CreateNewProcTags(NP_Entry, (IPTR)keeper, TAG_DONE); s->ready[1] = 0; Delay(5); y = there(Y); start('A', 0); start('A', 2); start('A', 3);
    s->go[1] = 1; Delay(5); m = unload(Y); asks = 0;
    say("asked", "never opened it, had it made, lives", 0, 1, 0); start('R', 4); Delay(20); say("asked", "enlarged by another one, who has ended", 0, 1, 0); end(2); say("asked", "another one has ended: his goes", 2, 0, 0); say("asked", "  and that of who lives stays", 0, 1, 0); say("asked", "  and the third one's", 3, 1, 0);
    end(0); say("asked", "he has ended", 0, 0, 0); say("asked", "the third one lives", 3, 1, 0); if (whole(3)) free(s->block[3]); s->go[3] = 1; Delay(20); say("asked", "freed by somebody else, after the library", 3, 0, 0); asks = 1;
}
static void nomem(int load)
{
    int k, refused = 0, lost = 0, kept = 0, hit = 0, fine = 0;
    for (k = 1; k < 200; k++) {
        unload(Y); s->ready[1] = s->go[1] = 0; if (!load) { CreateNewProcTags(NP_Entry, (IPTR)keeper, TAG_DONE); waitfor(&s->ready[1]); } s->fail = k; s->failed = 0; s->ready[0] = s->go[0] = s->opened[0] = 0; s->block[0] = NULL; s->freed[0] = 0;
        CreateNewProcTags(NP_Entry, (IPTR)starving, NP_Cli, TRUE, NP_Input, (IPTR)Open("NIL:", MODE_OLDFILE), NP_Output, (IPTR)Open("NIL:", MODE_NEWFILE), TAG_DONE);       /* without an output, a library that can not open another one asks the user in a window, and waits */ waitfor(&s->ready[0]);
        if (!s->ready[0]) { struct Task *v = s->task[0]; char *mod = NULL, *sym = NULL; struct TagItem t[] = { { DL_ModuleName, (IPTR)&mod }, { DL_SymbolName, (IPTR)&sym }, { TAG_DONE, 0 } }; DecodeLocationA(s->from[k - 1], t); printf("  stands still: allocation %d of %ld bytes failed, asked for by %s %s; the task: state %d, waits for %lx, allocations %ld\n", k, (long)s->size[k - 1], mod ? mod : "?", sym ? sym : "?", v->tc_State, (long)v->tc_SigWait, (long)s->n); { struct IntuitionBase *IntuitionBase = (APTR)OpenLibrary("intuition.library", 0); struct Screen *c = IntuitionBase->FirstScreen; struct Window *u; for (u = c ? c->FirstWindow : NULL; u; u = u->NextWindow) printf("    window \"%s\", its port signals task %p, the helper is %p\n", u->Title ? (char *)u->Title : "", u->UserPort ? u->UserPort->mp_SigTask : NULL, v); } bad++; return; } s->go[1] = 1; Delay(4); unload(Y);
        if (s->failed) hit++;
        if (!s->opened[0]) refused++; else if (!whole(0)) lost++;
        s->go[0] = 1; Delay(4); if (s->opened[0]) { if (s->freed[0] != 1) kept++; else fine++; }
        if (!s->failed) break;
    }
    if (lost) bad++;
    printf("  %-8s %d allocations failed one by one: opening refused %d, block lost %d, right in all %d, right but NOT given back at the end %d\n", load ? "load" : "nomem", hit, refused, lost, fine - 1, kept); fflush(stdout);
}
/* --- cost --- */
static const char *const libs[5] = { "z1.library", "bz2.library", "lzma.library", "png.library", Y };
static void idle(void) { int i; for (i = 0; i < 5; i++) { struct Library *l = OpenLibrary(libs[i], 0); if (l) CloseLibrary(l); } s->n++; Wait(SIGBREAKF_CTRL_C); }
AROS_UFH3S(LONG, empty, AROS_UFHA(char *, a, A0), AROS_UFHA(ULONG, l, D0), AROS_UFHA(struct ExecBase *, S, A6)) { AROS_USERFUNC_INIT return 0; AROS_USERFUNC_EXIT }
static struct Library *volatile yy;
AROS_UFH3S(LONG, opens, AROS_UFHA(char *, a, A0), AROS_UFHA(ULONG, l, D0), AROS_UFHA(struct ExecBase *, S, A6)) { AROS_USERFUNC_INIT CloseLibrary(OpenLibrary(Y, 0)); return 0; AROS_USERFUNC_EXIT }
static double now(void) { struct timeval t; gettimeofday(&t, NULL); return t.tv_sec * 1e6 + t.tv_usec; }
static BPTR code(APTR f) { struct { IPTR size; BPTR next; struct FullJumpVec v; } *h = AllocMem(64, MEMF_PUBLIC | MEMF_CLEAR); h->size = 64; __AROS_SET_FULLJMP(&h->v, f); return MKBADDR(&h->next); }
static void speed(int others)
{
    static struct Process *w[4000]; struct Library *keep[5]; int i, k, n = 50000; double a, e, o, p; BPTR s1 = code(empty), s2 = code(opens); char *q = AllocVec(80, MEMF_CLEAR);
    for (i = 0; i < 5; i++) if (!(keep[i] = OpenLibrary(libs[i], 0))) printf("no %s\n", libs[i]);
    s->n = 0; for (i = 0; i < others; i++) if (!(w[i] = CreateNewProcTags(NP_Entry, (IPTR)idle, NP_StackSize, 16384, TAG_DONE))) { printf("only %d\n", others = i); break; }
    for (i = 0; i < 1500 && s->n < others; i++) Delay(1);
    for (k = 0; k < 3; k++) {
        a = now(); for (i = 0; i < n; i++) CloseLibrary(OpenLibrary(Y, 0)); o = (now() - a) / n;
        a = now(); for (i = 0; i < n; i++) { strcpy(q, "\n"); RunCommand(s1, 65536, q, 1); } e = (now() - a) / n;
        a = now(); for (i = 0; i < n; i++) { strcpy(q, "\n"); RunCommand(s2, 65536, q, 1); } p = (now() - a) / n;
        printf("others %d open again %.3f us  empty program %.3f us  program that opens %.3f us\n", others, o, e, p); fflush(stdout);
    }
    for (i = 0; i < others; i++) Signal((struct Task *)w[i], SIGBREAKF_CTRL_C); Delay(50); for (i = 0; i < 5; i++) CloseLibrary(keep[i]);
}
int main(int argc, char **argv)
{
    static struct Hook hook; int i, k; IPTR m, m2; DebugBase = OpenLibrary("debug.library", 0);
    if (argc == 4 && !strcmp(argv[1], "do")) { s = (struct Shared *)strtoul(argv[3], NULL, 16); return helper(argv[2]); }
    s = AllocMem(sizeof *s, MEMF_PUBLIC | MEMF_CLEAR);
    if (argc > 2 && !strcmp(argv[1], "speed")) { speed(atoi(argv[2])); return 0; }
    hook.h_Entry = (HOOKFUNC)hears; AddTaskNotifyHook(&hook);
    Forbid(); oldfree = (void *)SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, AROS_SLIB_ENTRY(newfree, Exec, 35)); oldalloc = (void *)SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(newalloc, Exec, 33)); Permit();
    for (k = 1; k < argc; k++) {
        char *c = argv[k]; memset((void *)s, 0, sizeof *s);
        #define IS(x) !strcmp(c, x)
        if (IS("ask")) asks = 1;
        if (IS("closed")) one(c, 'C');
        if (IS("proc")) one(c, 'P');
        if (IS("thread")) one(c, 'T');
        if (IS("both")) { start('C', 0); start('P', 1); m = unload(Y); say(c, "two openers", 0, 1, m); end(0); say(c, "one has ended: his block", 0, 1, m); say(c, "one has ended: the other's block", 1, 1, m); end(1); say(c, "both have ended: the first block", 0, 0, m); say(c, "both have ended: the second block", 1, 0, m); }
        if (IS("twice") || IS("order")) { struct Library *a, *b; int f = IS("order") ? 0 : 1;
            start('P', 0); a = there(Y); m = unload(Y); start('P', 1); b = there(Y); m2 = unload(Y); printf("  %-8s both loadings: base %s address, number %s\n", c, a == b ? "the same" : "another", m == m2 ? "the same" : "another");
            end(f); say(c, "the holder of one has ended: its block", f, 0, m == m2 ? 0 : f ? m2 : m); say(c, "the holder of one has ended: the other block", !f, 1, m == m2 ? 0 : f ? m : m2); end(!f); say(c, "both have ended", !f, 0, m == m2 ? 0 : f ? m : m2); }
        if (IS("module")) { struct Library *x; unload(X); unload(Y); x = OpenLibrary(X, 0); if (!x) { puts("no chainx"); bad++; continue; } s->block[0] = CALL(x, 7, unsigned char *(*)(void))(); CALL(x, 10, void (*)(void))(); m = unload(Y); say(c, "the library that opened it lives", 0, 1, m); CloseLibrary(x); unload(X); Delay(5); say(c, "the library that opened it is unloaded", 0, 0, m); }
        if (IS("last")) { start('C', 0); m = unload(Y); say(c, "closed and unloaded, the opener lives", 0, 1, m); free(s->block[0]); say(c, "after free()", 0, 0, 0); end(0); say(c, "the opener has ended", 0, 0, m); }
        if (IS("removed")) removed();
        if (IS("asked")) asked();
        if (IS("asker")) { asker(0); asker(1); }
        if (IS("stalled")) stalled();
        if (IS("nomem")) nomem(0);
        if (IS("load")) nomem(1);
        if (IS("grow")) { IPTR a = 0; for (i = 0; i < 70; i++) { if (i == 10) { Delay(20); a = AvailMem(MEMF_ANY); } start('P', 0); unload(Y); s->go[0] = 1; Delay(4); } Delay(20); printf("  grow     bytes for each round %ld\n", (long)(a - AvailMem(MEMF_ANY)) / 60); }
        fflush(stdout);
    }
    Forbid(); SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, (VOID_FUNC)oldfree); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, (VOID_FUNC)oldalloc); Permit(); RemTaskNotifyHook(&hook);
    printf("openers: %s\n", bad ? "NOT RIGHT" : "all right"); return bad ? 10 : 0;
}
