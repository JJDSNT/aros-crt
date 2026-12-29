/* Original project material, MIT licence. Does a new process read the name that it has just said, and does an opening in between leave it alone? usage: nameof */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
APTR TaskResBase; static struct Task *boss; static IPTR name; static volatile IPTR seen[6]; static volatile int done;
static void other(void)
{
    struct Library *l; seen[0] = BeginTaskRun(name); seen[1] = CurrentTaskRun(); l = OpenLibrary("tlibo.library", 0); seen[2] = CurrentTaskRun(); if (l) CloseLibrary(l); seen[3] = CurrentTaskRun(); Delay(5); seen[4] = CurrentTaskRun();
    BeginTaskRun(seen[0]); Forbid(); done = 1; Signal(boss, SIGBREAKF_CTRL_F);
}
static LONG run(char *args, ULONG length)
{
    TaskResBase = OpenResource("task.resource"); boss = FindTask(NULL); if (!TASKRES_HASRUNS(TaskResBase)) { say(S("    no names\n")); return 0; }
    name = CurrentTaskRun(); say(S("    program %ix, again %ix, vectors %id\n"), name, CurrentTaskRun(), (IPTR)((struct Library *)TaskResBase)->lib_NegSize / LIB_VECTSIZE);
    CreateNewProcTags(NP_Entry, (IPTR)other, NP_StackSize, 65536, TAG_DONE); while (!done) Wait(SIGBREAKF_CTRL_F);
    say(S("    new process: before %ix, after saying it %ix, library open %ix, "), seen[0], seen[1], seen[2]); say(S("closed %ix, later %ix\n"), seen[3], seen[4]); return 0;
}
