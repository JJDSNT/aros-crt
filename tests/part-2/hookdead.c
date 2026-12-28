/* Original project material, MIT licence. The notification hooks of task.resource, unchanged AROS: a task is removed while it is inside a hook, which it calls with their semaphore held. hookdead [c|d]   c: control, the hook does not wait
 * d: the hook takes another hook out, as the unloading of a library that has one would do */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
APTR TaskResBase; static struct Task *me, *volatile victim; static volatile int inside, waits, taken; static struct Hook h, other;
static AROS_UFH3(IPTR, hears, AROS_UFHA(struct Hook *, hook, A0), AROS_UFHA(struct Task *, task, A2), AROS_UFHA(struct TaskNotifyMsg *, msg, A1))
{ AROS_USERFUNC_INIT if (msg->tnm_Action == TNA_REMOVED && task == victim && FindTask(NULL) == victim) { inside = 1; Signal(me, SIGBREAKF_CTRL_E); if (waits == 2) { RemTaskNotifyHook(&other); taken = 1; } else if (waits) Wait(0); } return 0; AROS_USERFUNC_EXIT }
static void dies(void) { victim = FindTask(NULL); }
static void takes(void) { RemTaskNotifyHook(&other); taken = 1; Signal(me, SIGBREAKF_CTRL_F); Wait(0); }
static struct Task *task(void (*f)(void)) { struct TagItem t[] = { { TASKTAG_NAME, (IPTR)"hookdead" }, { TASKTAG_PC, (IPTR)f }, { TASKTAG_STACKSIZE, 32768 }, { TAG_DONE, 0 } }; return NewCreateTaskA(t); }
static LONG run(char *args, ULONG length)
{
    me = FindTask(NULL); TaskResBase = OpenResource("task.resource"); waits = args[0] == 'c' ? 0 : args[0] == 'd' ? 2 : 1; h.h_Entry = other.h_Entry = (HOOKFUNC)hears; AddTaskNotifyHook(&h); AddTaskNotifyHook(&other); SetSignal(0, SIGBREAKF_CTRL_E | SIGBREAKF_CTRL_F);
    task(dies); Wait(SIGBREAKF_CTRL_E); Delay(50); if (waits == 2) { say(S("a hook takes another one out: %s\n"), S(taken ? "it could" : "IT WAITS FOR EVER, for itself")); return 0; } if (waits) RemTask(victim); say(S("a task ended inside the hook%s\n"), S(waits ? ", removed by another" : " and came out of it"));
    say(S("a task can still be made: %s\n"), S(task(takes) ? "yes" : "no")); Delay(50);
    say(S("a hook can still be taken out (that task tries): %s\n"), S(taken ? "yes" : "NO, it waits for ever"));
    say(S("now a task is made ...\n")); task(dies); say(S("... it is\n")); if (taken) RemTaskNotifyHook(&h); return 0;
}
