/* In whose name a library is loaded, and what is told when it goes (docs/design-part-1.md, step 3).
 * MIT licence.   usage: loadtest;  loadtest o NAME: opens and closes NAME, as a program that then ends */
#include <exec/memory.h>
#include <dos/dostags.h>
#include <utility/hooks.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <stdio.h>
#include <string.h>
#include "loadshared.h"
APTR TaskResBase; static struct load_shared sh; static int bad, all;
static int check(const char *name, int ok) { all++; bad += !ok; printf("%s %s\n", ok ? "ok" : "NOT", name); fflush(stdout); return ok; }
static void fresh(void) { memset(sh.lib, 0, sizeof(sh.lib)); sh.count = 0; }
static struct Library *there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
static void unload(const char *n) { struct Library *l; Forbid(); if ((l = there(n))) RemLibrary(l); Permit(); }
static ULONG avail(void) { Delay(10); return AvailMem(MEMF_ANY); }
#define L (sh.lib)
int main(int argc, char **argv)
{
    struct Library *l; struct TaskContext *mine; APTR me; ULONG m; int i;
    if (argc > 2) { l = OpenLibrary(argv[2], 0); if (l) CloseLibrary(l); return l ? 0 : 10; }
    TaskResBase = OpenResource("task.resource"); mine = CurrentTaskContext(FALSE);
    if (!TASKRES_HASOWNERS(TaskResBase) || !mine) { printf("NOT there: owners, or dos\nloadtest: 0 of 1\n"); return 20; }
    me = mine->tcx_Owner; sh.sem.ss_Link.ln_Name = SHARED; InitSemaphore(&sh.sem); AddSemaphore(&sh.sem);
    /* loaded by a program that ends */
    fresh(); i = SystemTags("loadtest o l0.library", TAG_DONE); Delay(10);
    check("P7 the library is there after the program that loaded it", !i && there("l0.library") && L[PLAIN].entered);
    check("P7 the end of that program is not its own", !L[PLAIN].end);
    unload("l0.library");
    check("P7 told once, by its unloading, and its code is still there", !there("l0.library") && L[PLAIN].end == 1 && L[PLAIN].expunged_at == 1 && L[PLAIN].end_at == 2 && !L[PLAIN].broken);
    /* one that loads another, by this program */
    fresh(); l = OpenLibrary("l1.library", 0);
    check("P7 three owners: program, library, library inside it", l && L[OUTER].owner && L[PLAIN].owner && L[OUTER].owner != me && L[PLAIN].owner != me && L[PLAIN].owner != L[OUTER].owner && !L[OUTER].broken);
    check("P7 the program's context is as before", CurrentTaskContext(FALSE) == mine && mine->tcx_Owner == me);
    if (l) CloseLibrary(l); unload("l1.library"); check("P7 the outer one goes, the inner one stays", L[OUTER].end == 1 && !L[PLAIN].end && there("l0.library"));
    unload("l0.library"); check("P7 the inner one goes", L[PLAIN].end == 1);
    /* one that refuses */
    fresh(); l = OpenLibrary("l2.library", 0); check("P7 one that refuses is told, while its code is there", !l && L[FAILS].entered && L[FAILS].end == 1 && !L[FAILS].broken);
    check("P7 and the program's context is as before", CurrentTaskContext(FALSE) == mine && mine->tcx_Owner == me);
    /* nothing left */
    fresh(); for (i = 0; i < 3; i++) { if ((l = OpenLibrary("l3.library", 0))) CloseLibrary(l); unload("l3.library"); if ((l = OpenLibrary("l1.library", 0))) CloseLibrary(l); unload("l1.library"); unload("l0.library"); OpenLibrary("l2.library", 0); if (!i) m = avail(); }
    for (i = 0; i < 50; i++) { if ((l = OpenLibrary("l3.library", 0))) CloseLibrary(l); unload("l3.library"); if ((l = OpenLibrary("l1.library", 0))) CloseLibrary(l); unload("l1.library"); unload("l0.library"); OpenLibrary("l2.library", 0); }
    m -= avail(); printf("   %d bytes missing after 50 rounds\n", (int)m); check("P7 nothing is left of any of them", !m);
    Forbid(); RemSemaphore(&sh.sem); Permit(); printf("loadtest: %d of %d\n", all - bad, all); return bad ? 10 : 0;
}
