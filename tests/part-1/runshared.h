/* What runtest and the programs it starts share. MIT licence. */
#include <resources/task.h>
#include <exec/tasks.h>
struct seen { struct OwnerClient c; int end, gone; ULONG how; struct Task *by; BOOL entered; APTR owner; };
struct shared { struct seen one, two; void (*hear)(struct OwnerClient *, ULONG, ULONG); BPTR inner; LONG inner_rc; };
static inline void enter(struct seen *s, struct shared *sh, struct Library *TaskResBase)
{
    struct TaskContext *c = CurrentTaskContext(TRUE);
    s->owner = c->tcx_Owner; s->c.oc_Function = sh->hear; s->c.oc_Flags = 0; s->entered = AddOwnerClient(c->tcx_Owner, &s->c);
}
