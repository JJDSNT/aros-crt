/* Original project material, MIT licence. Who calls OpenLibrary()? Stands in front of it while the commands given (one a line in the file named) run.
 * For each opening of a library that has a base for each client: whose code made the call, and in which process. */
#include "probe.h"
#include <libraries/debug.h>
#include <proto/debug.h>
#include <utility/tagitem.h>
struct Library *DebugBase; static APTR old; static struct Task *me; static int self; static APTR seen;
#define N 400
static struct { char lib[20], mod[32], task[24]; ULONG count; APTR pc; } e[N]; static int n; static struct SignalSemaphore sem;
static const char *const want[] = { "stdc.library", "stdcio.library", "posixc.library", "z1.library", "bz2.library", "lzma.library", "zstd.library", "png.library", "jfif.library", "tiff.library", "usergroup.library", "own.library" };
static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static void copy(char *d, const char *s, int m) { if (!s) s = "?"; while (--m && *s) *d++ = *s++; *d = 0; }
static void note(const char *lib, APTR pc)
{
    char *mod = NULL; int i; struct TagItem t[] = { { DL_ModuleName, (IPTR)&mod }, { TAG_DONE, 0 } }; char m[32]; const char *task = FindTask(NULL)->tc_Node.ln_Name; struct Process *p = (struct Process *)FindTask(NULL);
    if (!DecodeLocationA(pc, t)) mod = "(not known)"; copy(m, mod, 32);
    char tn[24]; copy(tn, task, 24);
    if (p->pr_Task.tc_Node.ln_Type == NT_PROCESS && p->pr_CLI) { UBYTE *b = BADDR(((struct CommandLineInterface *)BADDR(p->pr_CLI))->cli_CommandName); if (b) copy(tn, (char *)AROS_BSTR_ADDR(((struct CommandLineInterface *)BADDR(p->pr_CLI))->cli_CommandName), 24); }
    ObtainSemaphore(&sem);
    for (i = 0; i < n; i++) if (same(e[i].lib, lib) && same(e[i].mod, m) && same(e[i].task, tn)) break;
    if (i == n && n < N) { copy(e[n].lib, lib, 20); copy(e[n].mod, m, 32); copy(e[n].task, tn, 24); e[n].pc = pc; e[n++].count = 0; } if (i < N) e[i].count++;
    ReleaseSemaphore(&sem);
}
static AROS_LH2(struct Library *, opened, AROS_LHA(CONST_STRPTR, name, A1), AROS_LHA(ULONG, version, D0), struct ExecBase *, SysBase, 92, Exec)
{
    AROS_LIBFUNC_INIT
    APTR pc = __builtin_return_address(0); int i; if (self) { if (FindTask(NULL) == me && !seen) seen = pc; /* the first; stdc opens others inside */
    }
    for (i = 0; !self && name && i < sizeof want / sizeof *want; i++) if (same(want[i], (const char *)name)) { note((const char *)name, pc); break; }
    return AROS_CALL2(struct Library *, old, AROS_LCA(CONST_STRPTR, name, A1), AROS_LCA(ULONG, version, D0), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
static LONG run(char *args, ULONG length)
{
    if (args[0] == '=') {   /* whoopens =: without debug.library. Is the address found in the segments of this program, and only there? */
        struct Library *l; me = FindTask(NULL); BPTR s = Cli()->cli_Module; int in = 0; self = 1; old = SetFunction((struct Library *)SysBase, -92 * LIB_VECTSIZE, AROS_SLIB_ENTRY(opened, Exec, 92));
        l = OpenLibrary("stdc.library", 0); SetFunction((struct Library *)SysBase, -92 * LIB_VECTSIZE, old); if (l) CloseLibrary(l);
        for (; s; s = *(BPTR *)BADDR(s)) { IPTR b = (IPTR)BADDR(s), z = *(ULONG *)(b - sizeof(ULONG)); say(S("   segment %p size %ix\n"), b, z); if ((IPTR)seen >= b && (IPTR)seen < b + z) in = 1; }
        say(S("   this function lies at %p\n"), S(run)); say(S("%s the opening is seen to come from this program's segments; address %p\n"), S(in ? "ok " : "NOT"), S(seen)); return in ? 0 : 10; }
    char file[64], line[200]; int i; BPTR f, nil; for (i = 0; i < 63 && args[i] && args[i] != '\n'; i++) file[i] = args[i]; file[i] = 0; me = FindTask(NULL); InitSemaphore(&sem);
    if (!(DebugBase = OpenLibrary("debug.library", 0))) { say(S("no debug.library\n")); return 20; } if (!(f = Open(file, MODE_OLDFILE))) { say(S("no %s\n"), S(file)); return 20; }
    old = SetFunction((struct Library *)SysBase, -92 * LIB_VECTSIZE, AROS_SLIB_ENTRY(opened, Exec, 92));
    while (FGets(f, line, sizeof line)) { nil = Open("NIL:", MODE_NEWFILE); SystemTags(line, SYS_Input, BNULL, SYS_Output, nil, TAG_DONE); Close(nil); }
    Delay(25); SetFunction((struct Library *)SysBase, -92 * LIB_VECTSIZE, old); Delay(25); Close(f);
    say(S("library | code that called | process | times\n")); for (i = 0; i < n; i++) say(S("%s | %s | %s | %id\n"), S(e[i].lib), S(e[i].mod), S(e[i].task), e[i].count); return 0;
}
