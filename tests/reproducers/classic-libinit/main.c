/* What may a library do while it is set up? The same binary for AmigaOS and AROS m68k (docs/f69-classic-contract.md).
 * MIT licence.   usage: libinit [CASES], as 0145; without: all */
#include "classic.h"
struct ExecBase *SysBase; struct DosLibrary *DOSBase;
static int run(void);
__attribute__((section(".aros.startup"))) int first(void) { return run(); }
static struct shared *sh;
static void say(const char *f, ...) { VPrintf((STRPTR)f, (APTR)(&f + 1)); Flush(Output()); }
static void gone(const char *n) { struct Library *l; Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, n))) RemLibrary(l); Permit(); }
static struct Library *listed(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
/* tells after 10 seconds how far it came, if the case has not ended */
static BPTR out; static volatile int ended;
static void watch(void)
{
    int i; for (i = 0; i < 500 && !ended; i++) Delay(1);
    if (!ended) { LONG v[] = { sh->inits, sh->init_done, sh->b_inits }; VFPrintf(out, "  STILL NOT BACK after 10 s: a set up %ld times (ended %ld), b %ld times\n", (APTR)v); Flush(out); }
}
static void one(int what)
{
    static const char *const t[] = { "plain", "init opens another library itself", "init waits for a process that opens another library from disk",
        "init waits for a process that opens a library that is in memory", "init waits for a process that opens this same library", "a circle: a opens b, b opens a",
        "a circle, and a has added itself to the list before it opens b", "a circle that ends: only the first b opens a", "another process asks for b while a is set up, then a opens b itself" };
    struct Library *l; int i; UBYTE *p = (UBYTE *)&sh->what;
    gone("f69a.library"); gone("f69b.library"); Delay(10);
    while (p < (UBYTE *)(sh + 1)) *p++ = 0;
    sh->what = what; copy(sh->program, FindTask(NULL)->tc_Node.ln_Name);
    say("case %ld: %s\n", what, t[what]);
    if (what >= C_CIRCLE) { struct TagItem w[] = { { NP_Entry, (IPTR)watch }, { NP_Name, (IPTR)"f69 watch" }, { TAG_DONE, 0 } }; out = Output(); CreateNewProc(w); }
    l = OpenLibrary("f69a.library", 0);
    say("  opened %ld, set up %ld times, by \"%s\"%s\n", l != NULL, sh->inits, sh->init_task, same_task(sh->init_task, sh->program) ? " (the caller)" : "");
    if (what == C_NEST || what >= C_CIRCLE) say("  the other one: opened %ld, set up %ld times, by \"%s\"\n", sh->nested != NULL, sh->b_inits, sh->b_task);
    if (what >= C_CIRCLE && what < C_CROSS) say("  b got a: %ld\n", sh->got != NULL);
    if (what == C_CROSS) { for (i = 0; i < 100 && sh->helper != 2; i++) Delay(1); say("  the other process got b: %ld\n", sh->got != NULL); }
    if (what == C_NEST || what >= C_CIRCLE) say("  the same process set up both: %ld; order: a begins %ld, b begins %ld, b ends %ld, a ends %ld\n", sh->a_by == sh->b_by, sh->a_start, sh->b_start, sh->b_end, sh->a_end);
    if (what >= C_OTHER && what <= C_SAME) {
        for (i = 0; i < 100 && sh->helper != 2; i++) Delay(1);
        say("  the init %s (%ld ticks); the process got its library: %ld, %s\n", sh->waited < 0 ? "GAVE UP" : "went on", sh->waited, sh->got != NULL, sh->helper != 2 ? "NEVER" : sh->helper_during ? "while the init ran" : "only after the init had ended");
        if (what == C_SAME) say("  the same base: %ld\n", sh->got == l); }
    if (l) CloseLibrary(l);
    if (what >= C_CIRCLE) { ended = 1; Delay(5); ended = 0; }
}
static int run(void)
{
    int i, only = 0; STRPTR a; SysBase = *(struct ExecBase **)4;
    if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 36))) return 20;
    if (!(sh = AllocMem(sizeof(*sh), MEMF_PUBLIC | MEMF_CLEAR))) return 20;
    sh->sem.ss_Link.ln_Name = SHARED; InitSemaphore(&sh->sem); AddSemaphore(&sh->sem);
    say("exec %ld.%ld, dos %ld.%ld, stack %ld\n", SysBase->LibNode.lib_Version, SysBase->LibNode.lib_Revision, DOSBase->dl_lib.lib_Version, DOSBase->dl_lib.lib_Revision, (LONG)((IPTR)FindTask(NULL)->tc_SPUpper - (IPTR)FindTask(NULL)->tc_SPLower));
    for (a = GetArgStr(); a && *a; a++) if (*a >= '0' && *a < '0' + CASES) { only = 1; one(*a - '0'); }
    for (i = 0; i < CASES && !only; i++) one(i);
    gone("f69a.library"); gone("f69b.library"); say("listed at the end: %ld %ld\nlibinit: ended\n", listed("f69a.library") != NULL, listed("f69b.library") != NULL);
    RemSemaphore(&sh->sem); return 0;      /* sh stays: a helper may still look */
}
