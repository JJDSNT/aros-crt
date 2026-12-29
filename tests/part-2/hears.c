/* Original project material, MIT licence. A library with a notification hook of its own, for hookload.c: it takes the hook out when it is unloaded.
 * What(0, n): how often the hook was called; What(1, ticks): each call waits so long inside (a semaphore or a slow disk would do the same); What(2, 1): the end of a run closes this library once, in the hook; What(3): calls that are in the hook now */
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
#include <utility/hooks.h>
#define TASK (SysBase->lb_TaskResBase)
static struct Hook hook; static volatile int calls, inside, wait_, closes; static struct Library *self; static struct Task *opener;
AROS_UFH3(static IPTR, hears, AROS_UFHA(struct Hook *, h, A0), AROS_UFHA(struct Task *, task, A2), AROS_UFHA(struct TaskNotifyMsg *, msg, A1))
{
    AROS_USERFUNC_INIT
    Forbid(); inside++; calls++; Permit();
    if (wait_ && FindTask(NULL)->tc_Node.ln_Type == NT_PROCESS) Delay(wait_);
#ifdef TNA_RUNENDS
    if (msg->tnm_Action == TNA_RUNENDS && closes && task == opener) { closes = 0; CloseLibrary(self); }        /* the last one: this very library may be unloaded in here */
#endif
    Forbid(); inside--; Permit();
    return 0;
    AROS_USERFUNC_EXIT
}
static int Init(struct Library *base) { APTR TaskResBase = TASK; self = base; hook.h_Entry = (HOOKFUNC)hears; return AddTaskNotifyHook(&hook); }
/* Where RemTaskNotifyHook() tells nothing (upstream), it only comes back when it is safe */
static int Leaves(struct Library *base) { APTR TaskResBase = TASK; static int out;
#ifdef TNA_RUNENDS
    if (!out) { out = 1; if (!RemTaskNotifyHook(&hook)) return 0; } return 1;       /* 0: my own code is still running below: not now */
#else
    RemTaskNotifyHook(&hook); return 1;
#endif
}
ADD2INITLIB(Init, 0);
ADD2EXPUNGELIB(Leaves, 0);
int What(int which, int value) { switch (which) { case 0: return calls; case 1: wait_ = value; return 0; case 2: opener = FindTask(NULL); closes = value; return 0; } return inside; }
