/* What a process gets from its parent through posixc.library: whose open files does it use? No C library of its own; it opens and closes posixc itself. MIT licence.
 *   pfiles keep     cases that are right today, and must stay
 *   pfiles stale    cases in which the parent's base is closed: today a freed base is used, it may crash */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <dos/dostags.h>
#include <fcntl.h>
#include <unistd.h>
#ifdef __mc68000
#include <aros/symbolsets.h>
THIS_PROGRAM_HANDLES_SYMBOLSET(PROGRAM_ENTRIES)      /* the C library names it; nothing of it runs here */
#define ENTRY_SYSBASE(a6) (*(struct ExecBase *volatile *)4)
#else
#define ENTRY_SYSBASE(a6) (a6)
#endif
AROS_UFP3(LONG, start, AROS_UFPA(char *, args, A0), AROS_UFPA(ULONG, length, D0), AROS_UFPA(struct ExecBase *, entry_a6, A6));
AROS_UFH3(__used LONG, entry, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, entry_a6, A6))
{ AROS_USERFUNC_INIT return AROS_UFC3(LONG, start, AROS_UFCA(char *, args, A0), AROS_UFCA(ULONG, length, D0), AROS_UFCA(struct ExecBase *, entry_a6, A6)); AROS_USERFUNC_EXIT }
#include <proto/exec.h>
#include <proto/dos.h>
struct ExecBase *SysBase; struct DosLibrary *DOSBase;
struct Library *PosixCBase;     /* what the stubs of the C library call: set by whoever calls next */
static int file, bad;
/* A process that does what it is told, one thing at a time */
struct who { struct Task *task, *boss; struct Library *base; int order, result; struct who *child; BOOL cli; };
static struct who *starting;
static void obey(void);
static void tell(struct who *w, int order) { w->boss = FindTask(NULL); w->order = order; Signal(w->task, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F); }
static BOOL begin(struct who *w)
{ w->boss = FindTask(NULL); starting = w; if (!CreateNewProcTags(NP_Entry, (IPTR)obey, NP_Name, (IPTR)"pfiles", NP_Cli, w->cli, NP_StackSize, 65536, TAG_DONE)) return FALSE; Wait(SIGBREAKF_CTRL_F); return TRUE; }
static void obey(void)
{
    struct who *w = starting; int order; w->task = FindTask(NULL); Signal(w->boss, SIGBREAKF_CTRL_F);
    do {
        Wait(SIGBREAKF_CTRL_E); order = w->order;
        if (order == 'o') w->base = OpenLibrary("posixc.library", 0);
        if (order == 'c') { CloseLibrary(w->base); w->base = NULL; }
        if (order == 'w') { PosixCBase = w->base; w->result = w->base ? write(file, "x", 1) : -2; }
        if (order == 'b') w->result = begin(w->child);
        if (order == 'q') Forbid();
        Signal(w->boss, SIGBREAKF_CTRL_F);
    } while (order != 'q');
}
static void say(CONST_STRPTR f, IPTR a, IPTR b, IPTR c) { IPTR v[3]; v[0] = a; v[1] = b; v[2] = c; VPrintf(f, (void *)v); Flush(Output()); }
/* expected 1: uses the parent's file; -1: it is not in the table that the process has */
static void check(CONST_STRPTR name, struct who *w, int expected) { tell(w, 'w'); bad += w->result != expected; say("%s %s: %id\n", (IPTR)(w->result == expected ? "ok" : "NOT"), (IPTR)name, w->result); }
AROS_UFH3(LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, entry_a6, A6))
{
    AROS_USERFUNC_INIT
    struct who a = { 0 }, b = { 0 }, g = { 0 }; struct Library *mine;
    SysBase = ENTRY_SYSBASE(entry_a6); if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0))) return 20;
    if (!(PosixCBase = mine = OpenLibrary("posixc.library", 0))) return 20;
    file = open("T:pfiles", O_CREAT | O_TRUNC | O_RDWR, 0666); if (file < 3 || !begin(&a)) return 20;
    if (args[0] == 'k') {
        tell(&a, 'o'); check("C1 a process uses its parent's open files", &a, 1);
        tell(&a, 'c'); tell(&a, 'o'); check("C2 also after it closed posixc and opened it again", &a, 1);
        b.cli = TRUE; begin(&b); tell(&b, 'o'); check("C3 a process with a CLI has its own", &b, -1); tell(&b, 'c'); tell(&b, 'q');
        a.child = &g; tell(&a, 'b'); tell(&g, 'o'); check("C6 the child of that process does so too", &g, 1); tell(&g, 'c'); tell(&g, 'q');
        tell(&a, 'c'); tell(&a, 'b'); tell(&g, 'o'); check("C7 the same, when that process has closed posixc again", &g, 1); tell(&g, 'c'); tell(&g, 'q'); tell(&a, 'q');
        begin(&a); tell(&a, 'b'); tell(&g, 'o'); check("C8 when that process never opened it: its own", &g, -1); tell(&g, 'c'); tell(&g, 'q'); tell(&a, 'q');
        begin(&a); PosixCBase = mine; close(file); CloseLibrary(mine); PosixCBase = mine = OpenLibrary("posixc.library", 0); file = open("T:pfiles", O_CREAT | O_TRUNC | O_RDWR, 0666);
        tell(&a, 'o'); check("C9 the parent closed and opened posixc: the new files", &a, 1); tell(&a, 'c'); tell(&a, 'q');
        PosixCBase = mine; close(file); CloseLibrary(mine); }
    else {
        begin(&b); PosixCBase = mine; tell(&b, 'o'); tell(&b, 'c');
        PosixCBase = mine; close(file); CloseLibrary(mine);
        tell(&a, 'o'); check("C4 the parent closed posixc before: its own files", &a, -1); tell(&a, 'c'); tell(&a, 'q');
        tell(&b, 'o'); check("C5 the parent closed it between two opens", &b, -1); tell(&b, 'c'); tell(&b, 'q'); }
    DeleteFile("T:pfiles"); say("%id wrong\n", bad, 0, 0); CloseLibrary((struct Library *)DOSBase); return bad ? 10 : 0;
    AROS_USERFUNC_EXIT
}
