/* Original project material, MIT licence. usage: after NAME ARG    Runs C:NAME, keeps its code, and looks after it for 5 s: what goes on in its code must be right although the program has left.
 *   Memory that becomes free is overwritten meanwhile. Then T:thread.txt, if the thread came to its end, and how many bases are open more than before *   after =NAME ARG, after /NAME ARG: as a process of its own whose code dos.library unloads; = as from Workbench, / with a CLI
 *   after !NAME ARG: unloads the code as soon as RunCommand() has come back, as any caller may
 *   after -: runs nothing. For a program that the Shell ran just before, whose code the Shell gives back: how many bases are open, how much memory is free
 */
#include "probe.h"
#include <workbench/startup.h>
static const char *const lib[3] = { "stdc.library", "stdcio.library", "posixc.library" };
static int open_(const char *n) { struct Library *l; int c; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); c = l ? l->lib_OpenCnt : 0; Permit(); return c; }
static void churn(void) { static APTR a[300]; int i, k; for (i = 0; i < 300; i++) if ((a[i] = AllocMem(200 + i * 48, MEMF_ANY))) for (k = 0; k < 200 + i * 48; k++) ((UBYTE *)a[i])[k] = 0xEE; for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], 200 + i * 48); }
static struct Task *me; static void over(LONG rc, IPTR data) { Signal(me, SIGBREAKF_CTRL_F); }
static void process(BPTR seg, char *a, int wb)
{
    static struct WBStartup msg; struct Process *p; me = FindTask(NULL); SetSignal(0, SIGBREAKF_CTRL_F);
    p = CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, TRUE, NP_StackSize, 65536, NP_Name, (IPTR)"after", NP_ExitCode, (IPTR)over, wb ? TAG_IGNORE : NP_Arguments, (IPTR)a, NP_Cli, !wb, TAG_DONE);
    if (!p) { say(S("no process\n")); return; }
    if (wb) { msg.sm_Message.mn_Length = sizeof msg; msg.sm_Process = &p->pr_MsgPort; msg.sm_Message.mn_ReplyPort = &((struct Process *)me)->pr_MsgPort; PutMsg(&p->pr_MsgPort, &msg.sm_Message); }
    Wait(SIGBREAKF_CTRL_F);
}
static LONG run(char *args, ULONG length)
{
    char name[40] = "C:", b[80]; int i, n, was[3]; BPTR seg, f; LONG got = 0; struct Library *keep[3]; char *a;
    if (args[0] == '-') { for (i = 0; i < 140; i++) { churn(); Delay(2); } }
    for (i = 0; args[i] > ' '; i++) name[2 + i] = args[i]; name[2 + i] = 0; while (args[i] == ' ') i++; a = args + i; for (n = 0; a[n]; n++);
    if (args[0] == '-') { for (i = 0; i < 3; i++) was[i] = 0; name[0] = 0; seg = 0; goto look; }
    int kind = args[0]; if (kind == '=' || kind == '/' || kind == '!') for (i = 2; (name[i] = name[i + 1]); i++);
    DeleteFile("T:thread.txt"); if (!(seg = LoadSeg(name))) return 20; for (i = 0; i < 3; i++) keep[i] = OpenLibrary(lib[i], 0); for (i = 0; i < 3; i++) was[i] = open_(lib[i]);
    if (kind == '=' || kind == '/') process(seg, a, kind == '='); else RunCommand(seg, 65536, a, n); if (kind == '!') UnLoadSeg(seg); for (i = 0; i < 125; i++) { churn(); Delay(2); }
look:
    if ((f = Open("T:thread.txt", MODE_OLDFILE))) { got = Read(f, b, 79); Close(f); } b[got > 0 ? got : 0] = 0;
    say(S("%s%s; bases stay: stdc %id stdcio %id posixc %id\n"), S(name), S(got > 0 ? " " : " NOT the thread did not come to its end"), (IPTR)(open_(lib[0]) - was[0]), (IPTR)(open_(lib[1]) - was[1]), (IPTR)(open_(lib[2]) - was[2])); if (got > 0) say(S("%s"), S(b));
    if (!seg) say(S("free %id\n"), (IPTR)AvailMem(MEMF_ANY)); DeleteFile("T:thread.txt");
    return 0;       /* the code is not given back: a thread may still be in it */
}
