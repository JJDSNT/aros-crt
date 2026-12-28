/* The interface of rom/task/owner_core.h of part 1, over life.h. Names that the referee (tests/part-1/host/owner_test.c) looks at are kept. */
#ifndef OWNER_CORE_H
#define OWNER_CORE_H
#include <stddef.h>
#include <exec/lists.h>
#include <exec/nodes.h>
#include <resources/task.h>
#include "life.h"
#define to_Number to_Life.lf_Number
#define to_State to_Life.lf_State
#define TOS_OPEN LS_OPEN
#define TOS_CLOSING LS_ENDING
struct TaskContextNode { struct TaskContext tcn_Public; struct Part tcn_Part; };
#define CTX(p) ((struct TaskContextNode *)((UBYTE *)(p) - offsetof(struct TaskContextNode, tcn_Part)))
#define PLACE_NUMBER(op) (PLACE_TABLE(op)->ot_Number)
#define PLACE_PARTS(op) (&PLACE_TABLE(op)->ot_Contexts)
#define PLACE_PART(op, me) (PLACE_CONTEXT(op, me) ? &PLACE_CONTEXT(op, me)->tcn_Part : NULL)
#define PLACE_SETPART(op, me, p) (PLACE_CONTEXT(op, me) = (p) ? CTX(p) : NULL)
struct OwnerTable { struct MinList ot_Owners /* nobody needs it: always empty */, ot_Contexts, ot_Clients; UQUAD ot_Number; };
#define OCS_OUT 0
#define OCS_ENTERED 1
#define OCS_ENDED 2
#define OCS_GOING 3
#define OCS_LEFT 4
void owner_Init(struct OwnerTable *ot);
struct TaskContextNode *owner_Begin(struct OwnerPlace *op, struct Task *me, struct TaskOwner *join, ULONG kind);
struct TaskOwner *owner_Leave(struct OwnerPlace *op, struct Task *me, struct TaskContextNode *ctx, BOOL keep);
void owner_LeaveAll(struct OwnerPlace *op, struct Task *me);
void owner_TaskGone(struct OwnerPlace *op, struct Task *task, ULONG id);
void owner_End(struct OwnerPlace *op, struct TaskOwner *owner, ULONG how);
BOOL owner_MayWait(struct OwnerPlace *op, struct TaskOwner *owner);
void owner_Hold(struct OwnerPlace *op, struct TaskOwner *owner);
void owner_Drop(struct OwnerPlace *op, struct TaskOwner *owner);
BOOL owner_Enter(struct OwnerPlace *op, struct TaskOwner *owner, struct OwnerClient *client);
struct OwnerClient *owner_Find(struct OwnerPlace *op, struct TaskOwner *owner, APTR key, APTR key2);
BOOL owner_Release(struct OwnerPlace *op, struct OwnerClient *client);
APTR owner_Check(struct OwnerPlace *op, struct OwnerClient *client, APTR key);
#endif
