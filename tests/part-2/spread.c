/* Original project material, MIT licence. usage: spread COMMAND...   runs it, and all processes that it starts, on all CPUs.
 * AROS gives a process the CPUs of who starts it, and the first shell has only the boot CPU: without this a test "on four CPUs" uses one. */
#include "probe.h"
#include <proto/task.h>
APTR TaskResBase;
static LONG run(char *args, ULONG length)
{
    LONG rc; TaskResBase = OpenResource("task.resource");
    if (!SetTaskAffinity(FindTask(NULL), (APTR)TASKAFFINITY_ANY)) { say(S("spread: NOT possible\n")); return 20; }
    if (length && args[length - 1] == '\n') args[length - 1] = 0; rc = SystemTags(args, NP_StackSize, 262144, TAG_DONE); return rc;
}
