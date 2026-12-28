/* Does OpenLibrary() need memory? The same binary on AmigaOS 2.0 or later and on AROS m68k. Original project material, MIT licence.
 * AllocMem() of exec is replaced: what this task asks for is counted, and refused if wanted. Only this task: a loader process is not seen.
 * Each library is opened without a fault first and stays open, so it is loaded. Then: how many allocations has a second opening, and does it succeed if all fail? */
#include <aros/libcall.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#include <dos/dosextens.h>
#include <proto/exec.h>
#include <proto/dos.h>
struct ExecBase *SysBase; struct DosLibrary *DOSBase; static int run(void);
__attribute__((section(".aros.startup"))) int first(void) { return run(); }
static struct Task *me; static volatile int refuse, count; static APTR old;
static void say(const char *f, ...) { VPrintf((STRPTR)f, (APTR)(&f + 1)); Flush(Output()); }
static AROS_LH2(APTR, poor, AROS_LHA(ULONG, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, sys, 33, Exec)
{ AROS_LIBFUNC_INIT if (sys->ThisTask == me) { count++; if (refuse) return NULL; } return AROS_CALL2(APTR, old, AROS_LCA(ULONG, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, sys); AROS_LIBFUNC_EXIT }
static int run(void)
{
    static const char *const names[] = { "dos.library", "utility.library", "intuition.library", "mathtrans.library", "asl.library", "iffparse.library", "commodities.library" };
    struct Library *a, *b, *c; int i, n, m; SysBase = *(struct ExecBase **)4; me = FindTask(NULL); if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 36))) return 20;
    say("exec %ld.%ld\n", SysBase->LibNode.lib_Version, SysBase->LibNode.lib_Revision); old = SetFunction((struct Library *)SysBase, -33 * 6, AROS_SLIB_ENTRY(poor, Exec, 33));
    for (i = 0; i < 7; i++) {
        if (!(a = OpenLibrary(names[i], 0))) { say("%s: not on this system\n", names[i]); continue; }
        count = 0; b = OpenLibrary(names[i], 0); n = count; if (b) CloseLibrary(b);
        count = 0; refuse = 1; c = OpenLibrary(names[i], 0); refuse = 0; m = count; if (c) CloseLibrary(c);
        say("%s: loaded; opened again: %s, %ld allocations; all refused: %s, %ld asked for\n", names[i], b ? "yes" : "NO", n, c ? "opened" : "NOT OPENED", m); CloseLibrary(a); }
    SetFunction((struct Library *)SysBase, -33 * 6, old); say("open68: ended\n"); return 0;
}
