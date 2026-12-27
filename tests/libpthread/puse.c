/* Original project material, MIT licence. Without a C library: clients of ptl.library.
 *   puse thread     a thread of the library starts, uses setjmp(), reads a new key, ends
 *   puse self       A loads the library, stores a value, ends. B gets the address of A's task:
 *                   is it taken for A? does it read A's value?
 *   puse worker     the same, but a thread of the library gets A's address
 *   puse key        a key is deleted, a new one with its number is read (ISSUE-0006, on record)
 *   puse ... keep   WRONG CASE: A does not end, so nobody can get its address: "address 0"
 * Each fact is one line "name value"; what is right: README.md. */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <dos/dostags.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
struct Library *PtlBase;
int PSelf(void); int PSet(void *); void *PGet(void); int PStart(int); void *PTask(void); int PSeen(int); int PStop(void); int PNewKey(void);
static struct ExecBase *Sys; static volatile int kind, done, keep; static void *volatile loader, *volatile me; static volatile LONG self, got;
static void client(void);
static struct Task *placed;
static int hold(struct ExecBase *, struct DosLibrary *);
static void run(struct ExecBase *, struct DosLibrary *, int);
static void say(struct DosLibrary *, const char *, LONG);
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, SysBase, A6))
{
    AROS_USERFUNC_INIT
    struct DosLibrary *DOSBase; struct Library *l; LONG i, same = 0, ok = 1, t; char c = args[0]; const char *p;
    Sys = SysBase;
    if (!(DOSBase = (struct DosLibrary *)OpenLibrary((CONST_STRPTR)"dos.library", 0))) return 20;
    for (p = args; *p && *p != '\n'; p++) if (*p == ' ' && p[1] == 'k') keep = 1;
    run(SysBase, DOSBase, 1);                                   /* A */
    say(DOSBase, "loader-self", self); say(DOSBase, "loader-got-own", got == 0x55);
    if (c == 's') {
        for (i = 0; i < 30 && !same; i++) { run(SysBase, DOSBase, 2); same = me == loader; }
        say(DOSBase, "address", same); say(DOSBase, "is-loader", self == 0); say(DOSBase, "reads-foreign-value", got != 0);
    /* A's place is kept by a process that does nothing, while the library is opened here:
       what that allocates would fall into it. Given back just before the thread starts. */
    } else if (hold(SysBase, DOSBase) && (PtlBase = OpenLibrary((CONST_STRPTR)"ptl.library", 0))) {
        if (c == 'k') Signal(placed, SIGBREAKF_CTRL_F);
        if (c == 'k') say(DOSBase, "new-key-reads-old", (PSet((void *)0x66), PNewKey()));
        else for (i = 0; i < 30 && !same; i++) {
            if (!i) { Signal(placed, SIGBREAKF_CTRL_F); Delay(5); }
            ok = PStart(c == 'w'); same = c == 't' || PTask() == loader;
            if (same) { say(DOSBase, "address", PTask() == loader); say(DOSBase, "ready", ok); say(DOSBase, "own-self", PSeen(0)); say(DOSBase, "reads-foreign-value", PSeen(1)); say(DOSBase, "jump", PSeen(2)); }
            if (c == 'w' && same) say(DOSBase, "stopping", 1);  /* the last line of a run that hangs */
            t = PStop();
            if (same) { if (c == 'w') say(DOSBase, "stopped", t == 0); say(DOSBase, "destroyed", PSeen(3)); say(DOSBase, "destroyed-foreign", PSeen(4)); }
        }
        if (!same) say(DOSBase, "address", 0);
        CloseLibrary(PtlBase);
    }
    Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)"ptl.library"))) RemLibrary(l); l = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)"ptl.library"); Permit();
    say(DOSBase, "unloaded", l == NULL);
    CloseLibrary((struct Library *)DOSBase);
    return 0;
    AROS_USERFUNC_EXIT
}
static void say(struct DosLibrary *DOSBase, const char *name, LONG value) { LONG v = value; VPrintf((CONST_STRPTR)name, NULL); VPrintf((CONST_STRPTR)" %ld\n", (RAWARG)&v); Flush(Output()); }
static void run(struct ExecBase *SysBase, struct DosLibrary *DOSBase, int k)
{
    kind = k; done = 0;
    CreateNewProcTags(NP_Entry, (IPTR)client, NP_Name, (IPTR)"puse client", TAG_DONE);
    while (!done) Delay(1);
    Delay(3);
}
static int hold(struct ExecBase *SysBase, struct DosLibrary *DOSBase)
{
    int i;
    for (i = 0; i < 10; i++) {
        kind = 3; done = 0;
        placed = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)client, NP_Name, (IPTR)"puse client", TAG_DONE);
        while (!done) Delay(1);
        if (placed == loader || keep) return 1;
        Signal(placed, SIGBREAKF_CTRL_F); Delay(5);
    }
    return 1;
}
static void client(void)
{
    struct ExecBase *SysBase = Sys; struct Library *l;
    me = FindTask(NULL);
    if (kind == 3) { done = 1; Wait(SIGBREAKF_CTRL_F); Forbid(); return; }
    if ((l = PtlBase = OpenLibrary((CONST_STRPTR)"ptl.library", 0))) {
        self = PSelf();
        if (kind == 1) { loader = me; PSet((void *)0x55); got = (LONG)(IPTR)PGet(); }
        else got = PGet() != NULL;
        CloseLibrary(l);
    }
    done = 1;
    if (keep && kind == 1) Wait(0);
    Forbid();
}
