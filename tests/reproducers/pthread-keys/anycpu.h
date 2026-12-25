/* On SMP a program and its threads stay on one CPU unless asked. Children
 * inherit this. Uses only task.resource's public call, which fails without
 * harm on one CPU; "keystress mix" prints the CPUs it saw. */
#include <aros/config.h>
#include <exec/tasks.h>
#include <proto/exec.h>
#include <proto/task.h>
static inline void run_on_any_cpu(void)
{
#ifdef __AROSPLATFORM_SMP__
    APTR TaskResBase = OpenResource("task.resource");
    if (TaskResBase) SetTaskAffinity(NULL, (APTR)TASKAFFINITY_ANY);
#endif
}
