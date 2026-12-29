/* Original project material, MIT licence. Opens and closes each file of LIBS: and has it unloaded. What a library has not given back of its malloc() when its own closing is through, stdc says on the debug output in a build with -DCENSUS. usage: residue */
#include "probe.h"
static LONG run(char *args, ULONG length)
{
    static struct FileInfoBlock fib; char n[110]; BPTR d = Lock("LIBS:", SHARED_LOCK); int i, k, seen = 0, went = 0; struct Library *l;
    ((struct Process *)FindTask(NULL))->pr_WindowPtr = (APTR)-1; if (!d || !Examine(d, &fib)) return 20;
    while (ExNext(d, &fib)) {
        for (i = 0; (n[i] = fib.fib_FileName[i]); i++); if (i < 9 || n[i - 1] != 'y' || n[i - 8] != '.') continue; { int g = 0; for (k = 0; n[k]; k++) g |= n[k] == 'g' && n[k + 1] == 'l'; if (g) continue; }      /* asks for a driver */
        Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); if (l) { say(S("%s: was there\n"), S(n)); continue; }
        say(S("%s "), S(n)); if (!(l = OpenLibrary(n, 0))) { say(S("does not open\n")); continue; } seen++; CloseLibrary(l);
        for (k = 0; k < 10; k++) { Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); if (l && !l->lib_OpenCnt) RemLibrary(l); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); if (!l) break; Delay(1); }
        went += !l; say(S("%s\n"), S(l ? "stays" : "has gone")); }
    UnLock(d); say(S("opened %id, unloaded %id\n"), (IPTR)seen, (IPTR)went); return 0;
}
