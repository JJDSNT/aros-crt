/* Original project material, MIT licence. A library that has a base for each client and one C library for itself. docs/one-c-library-in-the-joined-build.md
 * usage: onecrt LIBRARY CASE...     LIBRARY as slib.c. The judge is a client that sees its own results, and bytes that are free
 *   threads  two tasks of one client, each with a copy: one begins strtok(), the other goes on; one closes, the results of the other stay
 *   lent     B calls through A's base, never having opened the library: nobody is stopped; whose results?
 *   nomem    each allocation of a client's opening fails in turn, library loaded: served or refused, never with another client's place; bytes lost
 *   grow     bytes for each of 50 clients, that come one after the other          leave  the same, of clients that never close
 *   shell    bytes for each of 50 programs (`suse LIBRARY g B`), one after the other
 *   held     (LIBRARY opens y1.library, a copy of z1 under a name that the system does not open) this program opens and closes LIBRARY, both are unloaded: is this program known as one that has opened y1? As a copy of png.library: yes, of mlib.library, with one base: no
 *   time     a million calls of strtok() by the library and by this program       close  what a client's last closing does: semaphores asked for, and whether it waited */
#include <exec/exec.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
#include <utility/hooks.h>
#include <aros/libcall.h>
#include <aros/cpu.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
struct Library *SlibBase; IPTR Do(int what, IPTR n, char *t);
#define DO(base, w, n, t) (SlibBase = (base), Do(w, n, t))      /* the stub hands the base on; only one task at a time gets here */
static const char *lib; static struct Library *mine; static volatile int step, bad;
static void step_to(int n) { step = n; } static void wait_for(int n) { int i; for (i = 0; i < 500 && step < n; i++) Delay(1); if (step < n) { puts("  a helper did not answer"); bad++; } }
static IPTR avail(void) { Delay(5); return AvailMem(MEMF_ANY); }
static void *second(void *x)
{
    struct Library *b = OpenLibrary(lib, 0); char *p;
    SlibBase = b; p = (char *)Do('k', 0, 0); printf("  threads  another copy %s; the second goes on with strtok(): %s (b)\n", b != mine ? "yes" : "NO", p ? p : "nothing"); if (!p || *p != 'b') bad++;
    SlibBase = b; Do('g', 1000000000, 0); CloseLibrary(b); return NULL;
}
static void threads(void)
{
    pthread_t t; char a[] = "a b c", *p; struct tm *m;
    SlibBase = mine; Do('K', 0, a); pthread_create(&t, NULL, second, NULL); pthread_join(t, NULL);
    SlibBase = mine; m = (struct tm *)Do('g', 0, 0); SlibBase = mine; p = (char *)Do('k', 0, 0); printf("  threads  the second has closed, the first goes on: %s (c), %d (1970)\n", p ? p : "nothing", m->tm_year + 1900); if (!p || *p != 'c' || m->tm_year != 70) bad++;
}
static volatile int lentyear;
static void lentproc(void) { struct tm *m; SlibBase = mine; m = (struct tm *)Do('g', 1000000000, 0); lentyear = m->tm_year + 1900; step_to(1); }
static void lent(void)
{
    struct tm *m; SlibBase = mine; m = (struct tm *)Do('g', 0, 0); step = 0; CreateNewProcTags(NP_Entry, (IPTR)lentproc, NP_Cli, TRUE, TAG_DONE); wait_for(1);
    printf("  lent     a process that never opened it gets %d (2001); mine is still %d (1970)\n", lentyear, m->tm_year + 1900); if (lentyear != 2001) bad++;
}
/* --- allocations that fail --- */
static void *(*oldalloc)(void); static struct Task *volatile who; static volatile int n, fail, failed;
AROS_LH2(static APTR, newalloc, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    if (who == FindTask(NULL) && ++n == fail) { failed = 1; return NULL; }
    return AROS_CALL2(APTR, oldalloc, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
static volatile int served, wrong;
static void starving(void)
{
    struct Library *b; struct tm *m; n = failed = 0; who = FindTask(NULL); b = OpenLibrary(lib, 0); who = NULL; served = b != NULL;
    if (b) { m = (struct tm *)DO(b, 'g', 1000000000, 0); if (!m || m->tm_year != 101) wrong++; CloseLibrary(b); }
    step_to(1);
}
static void starve(void) { BPTR in = Open("NIL:", MODE_OLDFILE), out = Open("NIL:", MODE_NEWFILE); step = 0; CreateNewProcTags(NP_Entry, (IPTR)starving, NP_Cli, TRUE, NP_Input, (IPTR)in, NP_Output, (IPTR)out, TAG_DONE); wait_for(1); Delay(3); }
static void nomem(void)
{
    int k, refused = 0, right = 0, mixed = 0; IPTR a, b, lost = 0; struct tm *m; SlibBase = mine; m = (struct tm *)Do('g', 0, 0); wrong = 0;
    Forbid(); oldalloc = (void *)SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, (APTR)AROS_SLIB_ENTRY(newalloc, Exec, 33)); Permit(); fail = 0; starve(); starve();
    for (k = 1; k < 100; k++) { fail = k; a = avail(); starve(); b = avail(); if (!failed) break; if (served) right++; else refused++; if (a > b) { lost += a - b; printf("  nomem    allocation %d: %ld bytes less\n", k, (long)(a - b)); } if (m->tm_year != 70) { mixed++; m = (struct tm *)Do('g', 0, 0); } }
    Forbid(); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, (APTR)oldalloc); Permit();
    printf("  nomem    %d allocations: refused %d, served all the same %d, wrong results %d, my result changed %d, bytes lost %ld\n", k - 1, refused, right, wrong, mixed, (long)lost); if (wrong || mixed || lost) bad++;
}
static volatile int leaves;
static void visitor(void) { struct Library *b = OpenLibrary(lib, 0); char t[] = "x y z"; if (b) { DO(b, 'g', 5, 0); DO(b, 'K', 0, t); DO(b, 'T', 1205, 0); DO(b, 't', 0, 0); if (!leaves) CloseLibrary(b); } step_to(1); }
static void grow(int l)
{
    int i; IPTR a, b, c; leaves = l; for (i = 0; i < 5; i++) { step = 0; CreateNewProcTags(NP_Entry, (IPTR)visitor, NP_Cli, TRUE, TAG_DONE); wait_for(1); }
    a = avail(); for (i = 0; i < 50; i++) { step = 0; CreateNewProcTags(NP_Entry, (IPTR)visitor, NP_Cli, TRUE, TAG_DONE); wait_for(1); if (i == 24) b = avail(); } c = avail();
    printf("  %-8s 50 clients: %ld bytes for each of the first 25, %ld of the second\n", l ? "leave" : "grow", (long)(a - b) / 25, (long)(b - c) / 25); if (!l && (long)(b - c) > 0) bad++;
}
static void shell(void)
{
    char c[80]; int i; IPTR a, b, d; sprintf(c, "suse >NIL: %s g B", lib); for (i = 0; i < 5; i++) SystemTagList(c, NULL); a = avail(); for (i = 0; i < 50; i++) { SystemTagList(c, NULL); if (i == 24) b = avail(); } d = avail();
    printf("  shell    50 programs: %ld bytes for each of the first 25, %ld of the second\n", (long)(a - b) / 25, (long)(b - d) / 25);
}
/* --- who has opened z1 --- */
#define TaskResBase (SysBase->lb_TaskResBase)
static volatile IPTR over;
AROS_UFH3(static IPTR, hears, AROS_UFHA(struct Hook *, h, A0), AROS_UFHA(struct Task *, task, A2), AROS_UFHA(struct TaskNotifyMsg *, m, A1))
{
    AROS_USERFUNC_INIT
    if (m->tnm_Action == TNA_RUNENDS && m->tnm_Run && !(m->tnm_Run & 1)) over = m->tnm_Run;
    return 0;
    AROS_USERFUNC_EXIT
}
static struct Library *there(const char *k) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, k); Permit(); return l; }
static IPTR unload(const char *k) { struct Library *l; int i; over = 0; for (i = 0; i < 40 && there(k); i++) { Forbid(); l = there(k); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there(k)) Delay(1); } if (there(k)) { printf("  %s NOT unloaded, open %d times\n", k, there(k)->lib_OpenCnt); bad++; } return over; }
static void held(void)
{
    static struct Hook h; IPTR a, b; APTR base = OpenResource("lddemon.resource"); h.h_Entry = (HOOKFUNC)hears; AddTaskNotifyHook(&h);
    CloseLibrary(mine); mine = NULL; a = unload(lib); b = unload("y1.library"); RemTaskNotifyHook(&h);
    printf("  held     %s: %s; y1.library, which it opened: %s\n", lib, a && AROS_LC1(BOOL, LDModuleHeld, AROS_LCA(IPTR, a, D0), APTR, base, 2, Lddemon) ? "held" : "not held", !b ? "NOT SEEN" : AROS_LC1(BOOL, LDModuleHeld, AROS_LCA(IPTR, b, D0), APTR, base, 2, Lddemon) ? "held" : "not held");
}
static double now(void) { struct timeval v; gettimeofday(&v, NULL); return v.tv_sec * 1e6 + v.tv_usec; }
static void timed(void)
{
    static char t[] = "abc"; double a, b, c; int i; SlibBase = mine;
    a = now(); for (i = 0; i < 1000000; i++) { SlibBase = mine; Do('K', 0, t); } b = now(); for (i = 0; i < 1000000; i++) strtok(t, " "); c = now();
    printf("  time     strtok(): in the library %.3f us, in the program %.3f\n", (b - a) / 1e6, (c - b) / 1e6);
}
/* --- what a closing asks for --- */
static void (*oldobtain)(void); static volatile int obtains, waits;
AROS_LH1(static void, newobtain, AROS_LHA(struct SignalSemaphore *, sem, A0), struct ExecBase *, SysBase, 94, Exec)
{
    AROS_LIBFUNC_INIT
    if (who == FindTask(NULL)) { obtains++; if (sem->ss_Owner && sem->ss_Owner != who) waits++; }
    AROS_CALL1NR(void, oldobtain, AROS_LCA(struct SignalSemaphore *, sem, A0), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
static void closer(void) { struct Library *b = OpenLibrary(lib, 0); who = FindTask(NULL); if (b) CloseLibrary(b); who = NULL; step_to(1); }
static void closing(void)
{
    Forbid(); oldobtain = (void *)SetFunction((struct Library *)SysBase, -94 * LIB_VECTSIZE, (APTR)AROS_SLIB_ENTRY(newobtain, Exec, 94)); Permit(); obtains = waits = step = 0;
    CreateNewProcTags(NP_Entry, (IPTR)closer, NP_Cli, TRUE, TAG_DONE); wait_for(1); Forbid(); SetFunction((struct Library *)SysBase, -94 * LIB_VECTSIZE, (APTR)oldobtain); Permit();
    printf("  close    a client's last closing asks for %d semaphores\n", obtains);
}
int main(int argc, char **argv)
{
    int i; lib = argv[1]; if (argc < 3 || !(mine = OpenLibrary(lib, 0))) { puts("NO LIBRARY"); return 20; }
    for (i = 2; i < argc; i++) { const char *c = argv[i];
        if (!strcmp(c, "threads")) threads(); else if (!strcmp(c, "lent")) lent(); else if (!strcmp(c, "nomem")) nomem(); else if (!strcmp(c, "grow")) grow(0); else if (!strcmp(c, "leave")) grow(1);
        else if (!strcmp(c, "shell")) shell(); else if (!strcmp(c, "held")) { held(); return bad; } else if (!strcmp(c, "time")) timed(); else if (!strcmp(c, "close")) closing(); else puts("  WHAT?"); fflush(stdout); }
    CloseLibrary(mine); printf("  onecrt %s: %d wrong\n", lib, bad); return bad ? 10 : 0;
}
