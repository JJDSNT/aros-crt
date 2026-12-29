/* Original project material, MIT licence. Memory is short while something else runs in a task. Are the task's own words (task storage slots) still there after it? Each allocation of the task fails in turn.
 * words r   a program is run by RunCommand()     words l   giveone.library is opened and loaded     words u   the same library is unloaded */
#include "probe.h"
#include <proto/task.h>
#define ONE "giveone.library"
APTR TaskResBase; static struct Task *me; static APTR old; static volatile int on, left, hit;
static AROS_LH2(APTR, poor, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT if (on && FindTask(NULL) == me && left > 0 && !--left) { hit = 1; return NULL; } return AROS_CALL2(APTR, old, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, ONE); Permit(); return l; }
static void unload(void) { int i; struct Library *l; for (i = 0; i < 50 && there(); i++) { Forbid(); l = there(); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there()) Delay(1); } }
static LONG run(char *args, ULONG length)
{
    struct Library *std, *l; BPTR seg = Cli()->cli_Module; LONG slot; int n, lost, tried, from = 1;
    if (args[0] == 'C') return 0;
    me = FindTask(NULL); TaskResBase = OpenResource("task.resource"); std = OpenLibrary("stdc.library", 0); slot = AllocTaskStorageSlot(); SetTaskStorageSlot(slot, 4711);
    Forbid(); old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33)); Permit();
    for (n = from, lost = tried = 0; n < 200; n++) {
        struct DosLibrary *d = DOSBase; if (args[0] == 'l') unload(); if (args[0] == 'u' && (l = OpenLibrary(ONE, 0))) CloseLibrary(l);
        hit = 0; left = n; on = 1;
        if (args[0] == 'r') { RunCommand(seg, 65536, "C\n", 2); on = 0; DOSBase = d; } else if (args[0] == 'l') { l = OpenLibrary(ONE, 0); on = 0; if (l) CloseLibrary(l); } else { Forbid(); if ((l = there())) RemLibrary(l); Permit(); on = 0; }
        left = 0; if (!hit) break; tried++; if (GetTaskStorageSlot(slot) != 4711) { lost++; SetTaskStorageSlot(slot, 4711); } }
    Forbid(); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); Permit();
    say(S("%s words %s: %id allocations failed in turn, the caller's words lost %id times\n"), S(lost ? "NOT" : "ok "), S(args[0] == 'r' ? "run" : args[0] == 'l' ? "load" : "unload"), (IPTR)tried, (IPTR)lost);
    FreeTaskStorageSlot(slot); if (std) CloseLibrary(std); return 0;
}
