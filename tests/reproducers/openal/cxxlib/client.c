/* client state        prints the state of both objects
 * client base         prints which C runtime base each side uses
 * client finalize     runs the library's registered destructors
 * client throw        makes the library throw and catch
 * client hold         keeps the library open until "client drop"
 * client drop
 * client early        closes and expunges the library, then exits */
#include <proto/dos.h>
#include <proto/exec.h>
#include <exec/memory.h>
#include <proto/cxxprobe.h>
#include <aros/debug.h>
#include <stdio.h>
#include <string.h>
struct Library *CxxProbeBase;
extern struct Library *StdCBase;
#define PORT "cxxprobe-holder"
int main(int argc, char **argv)
{
    static const char *names[] = { "not constructed", "alive", "DESTROYED" };
    if (!strcmp(argv[1], "drop")) {
        struct MsgPort *p;
        Forbid(); if ((p = FindPort(PORT))) Signal(p->mp_SigTask, SIGBREAKF_CTRL_C); Permit();
        while (FindPort(PORT)) Delay(2);
        return 0;
    }
    if (!(CxxProbeBase = OpenLibrary("cxxprobe.library", 0))) { printf("no library\n"); return 20; }
    if (!strcmp(argv[1], "state")) {
        int g = CxxGlobalState(), l = CxxLocalState();
        printf("global %s, local %s\n", names[g], names[l]);
    }
    if (!strcmp(argv[1], "base")) printf("client's stdc base %p, library's %p\n", StdCBase, CxxCrtBase());
    if (!strcmp(argv[1], "finalize")) printf("global %s\n", names[CxxFinalize()]);
    if (!strcmp(argv[1], "throw")) printf("caught %d\n", CxxThrow());
    if (!strcmp(argv[1], "hold")) {
        struct MsgPort *p = CreateMsgPort(); p->mp_Node.ln_Name = PORT; AddPort(p);
        Wait(SIGBREAKF_CTRL_C); RemPort(p); DeleteMsgPort(p);
    }
    if (!strcmp(argv[1], "early")) CxxLocalState();
    CloseLibrary(CxxProbeBase);
    if (!strcmp(argv[1], "early")) { FreeVec(AllocVec(~0UL >> 2, MEMF_ANY)); bug("[cxxprobe] library in memory: %d; the program exits\n", FindName(&SysBase->LibList, "cxxprobe.library") != NULL); }
    return 0;
}
