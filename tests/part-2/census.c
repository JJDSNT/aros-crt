/* Original project material, MIT licence. How many owners and how many libraries that hand out memory are there really? For a system with owners.
 * census    as it is      census a  every library in LIBS: is opened and kept, one after another, then counted      census t  as a, says each name first
 * The list of all owners is walked from our own; that is reading a private structure of our own task.resource, for this measurement only. */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
struct owner { struct MinNode node; UQUAD number; ULONG holders; UBYTE kind, state; };     /* begin of struct TaskOwner */
APTR TaskResBase;
/* camd.library crashes on m68k when it is opened (F94), gl.library waits for a display: on an unchanged system too */
static int is(const char *a, const char *b) { while (*b && *a == *b) a++, b++; return !*b; }
static void counted(const char *what)
{
    struct TaskContext *c = CurrentTaskContext(TRUE); struct MinNode *n; struct owner *o; int k[4] = { 0, 0, 0, 0 }, tasks = 1, libs = 0, crt = 0, i; UQUAD high = 0; struct Node *t; struct Library *l;
    if (!c) return; Forbid();
    for (n = c->tcx_Owner; n->mln_Pred; n = n->mln_Pred); for (n = n->mln_Succ; n->mln_Succ; n = n->mln_Succ) { o = (struct owner *)n; if (o->kind < 4) k[o->kind]++; if (o->number > high) high = o->number; }
    for (t = SysBase->TaskReady.lh_Head; t->ln_Succ; t = t->ln_Succ) tasks++; for (t = SysBase->TaskWait.lh_Head; t->ln_Succ; t = t->ln_Succ) tasks++; for (t = SysBase->LibList.lh_Head; t->ln_Succ; t = t->ln_Succ) libs++;
    l = (struct Library *)FindName(&SysBase->LibList, "stdc.library"); crt = l ? l->lib_OpenCnt : 0; Permit();
    say(S("%s: %id tasks, %id libraries; "), S(what), (IPTR)tasks, (IPTR)libs); say(S("owners: %id runs, %id modules, %id tasks, "), (IPTR)k[0], (IPTR)k[1], (IPTR)k[2]); say(S("%id held (libraries that hand out memory, and at most 1 of lddemon); stdc open %id times; owners made since the start %id\n"), (IPTR)k[3], (IPTR)crt, (IPTR)high);
}
static LONG run(char *args, ULONG length)
{
    static struct FileInfoBlock *f; static struct Library *kept[200]; int n = 0, i, no = 0; BPTR dir;
    if (!TASKRES_HASOWNERS(TaskResBase = OpenResource("task.resource"))) { say(S("no owners: only opening\n")); TaskResBase = NULL; } if (TaskResBase) counted("as it is"); if (args[0] != 'a' && args[0] != 't') return 0;
    if (!(f = AllocDosObject(DOS_FIB, NULL)) || !(dir = Lock("LIBS:", SHARED_LOCK))) return 20;
    if (Examine(dir, f)) while (n < 200 && ExNext(dir, f)) { for (i = 0; f->fib_FileName[i]; i++); if (f->fib_DirEntryType > 0 || i < 9 || f->fib_FileName[i - 8] != '.' || f->fib_FileName[i - 7] != 'l') continue; if (is(f->fib_FileName, "camd") || is(f->fib_FileName, "gl.")) { no++; continue; } if (args[0] == 't') say(S("%s\n"), S(f->fib_FileName)); if ((kept[n] = OpenLibrary(f->fib_FileName, 0))) n++; else no++; }
    UnLock(dir); say(S("%id opened, %id not\n"), (IPTR)n, (IPTR)no); if (TaskResBase) counted("all of LIBS: open"); while (n--) CloseLibrary(kept[n]); FreeDosObject(DOS_FIB, f); return 0;
}
