/* Original project material, MIT licence. Without a C library: what does a library
 * cost that uses the C library, apart from its own code? In bytes, for each one:
 *   code      the file in memory, by LoadSeg() alone; taken off all that follows
 *   fixed     loaded and opened by one client      block     more, after a block of 1000 bytes
 *   client    more, for each further process that has it open (what a process costs
 *             that opens nothing is measured apart and taken off)
 *   gone      left of the clients when they have ended
 *   closed    beyond the code, when nobody has it open   left   after it was unloaded
 *   base      functions and data of one base of posixc, stdc, stdcio
 * mfix x      WRONG CASE: 5000 bytes for each library and each client are lost: seen in all
 *             but code, and in left */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <dos/dostags.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
#define N 8
struct Library *MOwnBase;
int MKeep(const char *);
static struct ExecBase *Sys; static struct Task *parent; static volatile int ready, go, opens, lose;
static void child(void);
#define FREE() ({ Delay(10); (LONG)AvailMem(MEMF_ANY); })
static LONG clients(struct ExecBase *SysBase, struct DosLibrary *DOSBase, int with, LONG *left);
/* the start has to be the first function in the file */
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, SysBase, A6))
{
    AROS_USERFUNC_INIT
    static const char *const names[3] = { "posixc.library", "stdc.library", "stdcio.library" };
    struct DosLibrary *DOSBase; struct Library *l[N]; char name[] = "mow0.library", file[] = "LIBS:mow0.library"; int i, k; LONG m, r[8], nothing, x; BPTR s;
    Sys = SysBase; lose = args[0] == 'x';
    if (!(DOSBase = (struct DosLibrary *)OpenLibrary((CONST_STRPTR)"dos.library", 0))) return 20;
    /* the C libraries themselves, and what dos keeps for a file, are there before */
    if (!(l[0] = OpenLibrary((CONST_STRPTR)name, 0))) return 20;
    MOwnBase = l[0]; MKeep("warm");
    nothing = clients(SysBase, DOSBase, 0, &x); nothing = clients(SysBase, DOSBase, 0, &x);
    clients(SysBase, DOSBase, 1, &x); r[3] = clients(SysBase, DOSBase, 1, &r[4]) - nothing;
    CloseLibrary(l[0]);
    file[8] = '1'; UnLoadSeg(LoadSeg((CONST_STRPTR)file));
    m = FREE(); s = LoadSeg((CONST_STRPTR)file); r[0] = m - FREE(); UnLoadSeg(s);
    m = FREE();
    for (i = 0; i < N; i++) { name[3] = '1' + i; if (!(l[i] = OpenLibrary((CONST_STRPTR)name, 0))) return 20; if (lose) AllocMem(5000, MEMF_ANY); }
    r[1] = (m - FREE()) / N - r[0];
    for (i = 0; i < N; i++) { MOwnBase = l[i]; MKeep("first"); }
    r[2] = (m - FREE()) / N - r[0] - r[1];
    for (i = 0; i < N; i++) CloseLibrary(l[i]);
    r[5] = (m - FREE()) / N - r[0];
    for (i = k = 0; i < N; i++) {
        name[3] = '1' + i; Forbid(); if ((l[0] = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)name))) RemLibrary(l[0]);
        if (!FindName(&SysBase->LibList, (CONST_STRPTR)name)) k++; Permit();
    }
    Delay(50); r[6] = (m - FREE()) / N; r[7] = k;
    VPrintf((CONST_STRPTR)"code %ld fixed %ld block %ld client %ld gone %ld closed %ld left %ld unloaded %ld\n", (RAWARG)r);
    for (i = 0; i < 3; i++) {
        struct Library *c; Forbid(); c = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)names[i]);
        r[0] = c ? c->lib_NegSize : 0; r[1] = c ? c->lib_PosSize : 0; Permit();
        VPrintf((CONST_STRPTR)"base %ld + %ld\n", (RAWARG)r);
    }
    CloseLibrary((struct Library *)DOSBase);
    return 0;
    AROS_USERFUNC_EXIT
}
static void child(void)
{
    struct ExecBase *SysBase = Sys; struct Library *l = NULL;
    if (opens) l = OpenLibrary((CONST_STRPTR)"mow0.library", 0);
    if (opens && lose) AllocMem(5000, MEMF_ANY);
    Forbid(); ready++; Permit();
    Wait(SIGBREAKF_CTRL_F);
    if (l) CloseLibrary(l);
    Forbid(); ready--;
}
static LONG clients(struct ExecBase *SysBase, struct DosLibrary *DOSBase, int with, LONG *left)
{
    struct Process *p[N]; LONG before = FREE(), used; int i;
    opens = with;
    for (i = 0; i < N; i++) p[i] = CreateNewProcTags(NP_Entry, (IPTR)child, NP_Name, (IPTR)"mfix client", NP_StackSize, 40000, TAG_DONE);
    while (ready < N) Delay(2);
    used = (before - FREE()) / N;
    for (i = 0; i < N; i++) Signal(&p[i]->pr_Task, SIGBREAKF_CTRL_F);
    while (ready) Delay(2);
    Delay(25); *left = (before - FREE()) / N;
    return used;
}
