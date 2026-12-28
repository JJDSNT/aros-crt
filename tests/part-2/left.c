/* Original project material, MIT licence. F72 by categories: what programs leave behind, the FIRST one included. No program is told to clean up afterwards.
 *   left NAME ARGS...   runs C:NAME in this process 1, 2, 4, 8 and 16 times more, and says after each how many bytes are missing in all, and how many bases of stdc, stdcio and posixc are open
 *   left -p NAME ARGS...  each time as a process of its own, with a CLI.  left -w NAME: as from Workbench, without one.  left -s NAME ARGS...: by SystemTags(), a run inside another
 * The libraries are kept loaded, and one run that ends as it should goes before. The programs: cimp (ordinary C program: only its startup code opens), cexp (opens stdc and posixc itself as well) */
#include "probe.h"
#include <workbench/startup.h>
static struct Task *me; static int mode;
static void over(LONG rc, IPTR data) { Signal(me, SIGBREAKF_CTRL_F); }
static void quiet(void) { IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0; for (i = 0; i < 40 && same < 3; i++) { Delay(2); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; } }
static void one(BPTR seg, char *name, char *a, int wb)
{
    static char line[120]; static struct WBStartup msg; struct Process *p; int i, k; ULONG n; for (n = 0; a[n]; n++);
    if (mode == 0) { RunCommand(seg, 65536, a, n); return; }
    if (mode == 's') { for (i = 0; name[i]; i++) line[i] = name[i]; line[i++] = ' '; for (k = 0; a[k] && a[k] != '\n'; k++) line[i++] = a[k]; line[i] = 0; SystemTags(line, TAG_DONE); quiet(); return; }
    SetSignal(0, SIGBREAKF_CTRL_F);
    p = CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, FALSE, NP_StackSize, 65536, NP_Name, (IPTR)"left", NP_ExitCode, (IPTR)over, wb ? TAG_IGNORE : NP_Arguments, (IPTR)a, NP_Cli, !wb, TAG_DONE);
    if (!p) { say(S("no process\n")); return; }
    if (wb) { msg.sm_Message.mn_Length = sizeof msg; msg.sm_Process = &p->pr_MsgPort; msg.sm_Message.mn_ReplyPort = &((struct Process *)me)->pr_MsgPort; PutMsg(&p->pr_MsgPort, &msg.sm_Message); }
    if (a[0] != 'r') Wait(SIGBREAKF_CTRL_F);   /* 'r': removes itself, so no exit code is called */
    quiet(); if (wb) { struct Message *m; Forbid(); m = (struct Message *)((struct Process *)me)->pr_MsgPort.mp_MsgList.lh_Head; if (m == &msg.sm_Message) REMOVE(&m->mn_Node); Permit(); }
}
static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static int open_(const char *n) { struct Library *l; int c; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); c = l ? l->lib_OpenCnt : 0; Permit(); return c; }
static LONG run(char *args, ULONG length)
{
    static char name[40] = "C:"; static const char *const lib[3] = { "stdc.library", "stdcio.library", "posixc.library" }; char a[60]; int i, k, n, wb, done = 0, was[3]; struct Library *keep[3]; BPTR seg; IPTR m, l; LONG bad = 0;
    me = FindTask(NULL); if (args[0] == '-') { mode = args[1]; args += 3; } wb = mode == 'w';
    for (i = 0; args[i] > ' '; i++) name[2 + i] = args[i]; while (args[i] == ' ') i++; for (n = 0; args[i] && args[i] != '\n' && n < 58; i++) a[n++] = args[i]; a[n++] = '\n'; a[n] = 0;
    if (!(seg = LoadSeg(name))) return 20; for (i = 0; i < 3; i++) keep[i] = OpenLibrary(lib[i], 0);
    one(seg, name, "end\n", 0); one(seg, name, "end\n", 0); for (i = 0; i < 3; i++) was[i] = open_(lib[i]); m = AvailMem(MEMF_ANY);
    one(seg, name, "end\n", 0); l = m - AvailMem(MEMF_ANY); say(S("   one that ends as it should: %id bytes\n"), l); m = AvailMem(MEMF_ANY);
    for (n = 1; n <= 16; n *= 2) { for (; done < n; done++) one(seg, name, a, wb); l = m - AvailMem(MEMF_ANY);
        say(S("   %id programs: %id bytes, %id for each; bases: stdc %id stdcio %id posixc %id\n"), (IPTR)n, l, l / n, (IPTR)(open_(lib[0]) - was[0]), (IPTR)(open_(lib[1]) - was[1]), (IPTR)(open_(lib[2]) - was[2])); bad = l != 0 || open_(lib[0]) != was[0] || open_(lib[1]) != was[1] || open_(lib[2]) != was[2]; }
    say(S("%s %s\n"), S(bad ? "NOT zero:" : "ok  zero:"), S(name)); UnLoadSeg(seg); return bad ? 10 : 0;
}
