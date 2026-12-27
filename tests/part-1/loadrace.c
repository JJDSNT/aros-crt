/* Two tasks open two libraries that need each other's: does lddemon wait for a task that waits for
 * lddemon? Needs no owners, so it runs on an unchanged system too. MIT licence.   usage: loadrace */
#include <dos/dostags.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <stdio.h>
#include "loadshared.h"
static struct load_shared sh; static struct Task *me; static volatile int opened;
/* l1 is being set up and is about to open l0: let the other task ask for l0 first */
static void during(int k) { if (k == OUTER) { Signal(me, SIGBREAKF_CTRL_E); Delay(50); } }
static void opens(const char *n) { struct Library *l = OpenLibrary(n, 0); if (l) CloseLibrary(l); Forbid(); opened++; }
static void first(void) { opens("l1.library"); }
static void second(void) { opens("l0.library"); }
int main(void)
{
    int i; me = FindTask(NULL); sh.sem.ss_Link.ln_Name = SHARED; InitSemaphore(&sh.sem); AddSemaphore(&sh.sem); sh.during = during;
    CreateNewProcTags(NP_Entry, (IPTR)first, NP_Name, (IPTR)"loadrace first", NP_StackSize, 65536, TAG_DONE); Wait(SIGBREAKF_CTRL_E);
    CreateNewProcTags(NP_Entry, (IPTR)second, NP_Name, (IPTR)"loadrace second", NP_StackSize, 65536, TAG_DONE);
    for (i = 0; i < 100 && opened < 2; i++) Delay(5);
    printf("%s both have their library: %d of 2 after %d ticks\n", opened == 2 ? "ok" : "NOT", opened, i * 5); fflush(stdout);
    if (opened < 2) { printf("   they wait for each other; the system cannot load a library any more\n"); fflush(stdout); Wait(0); }
    RemSemaphore(&sh.sem); return 0;
}
