/* B: see owner_core.h. It shares the lock of life.c and walks its list: "is it still waiting" and "has it users" must be one question */
#include "owner_place.h"
#include "list.h"
#define EAR(c) ((struct Ear *)&(c)->oc_Node)
static struct OwnerPlace *place_;
static void client_Hears(struct Ear *e, ULONG moment, ULONG how)
{
    struct OwnerClient *c = (struct OwnerClient *)e; void (*f)(struct OwnerClient *, ULONG, ULONG) = c->oc_Function; BOOL unused;
    if (moment == LM_ENDS) { f(c, OCP_END, how); return; }
    if (moment == LM_LOST) return;
    f(c, OCP_GONE, 0);
    place_Lock(place_); c->oc_State = OCS_LEFT; if ((unused = c->oc_Uses == 0)) list_Remove(&c->oc_All); place_Unlock(place_);
    if (unused) f(c, OCP_FREE, 0);
}
static void account_New(struct OwnerPlace *op, struct TaskOwner *o) { }
static BOOL account_Used(struct OwnerPlace *op, struct TaskOwner *o) { BOOL u; place_Lock(op); u = IS_NODE(FIRST(&o->to_Life.lf_Waits)); place_Unlock(op); return u; }
#include "core_common.c"
BOOL owner_MayWait(struct OwnerPlace *op, struct TaskOwner *o)
{ struct MinNode *n; BOOL w = FALSE; place_Lock(op); for (n = FIRST(&o->to_Life.lf_Waits); IS_NODE(n); n = n->mln_Succ) w |= (((struct OwnerClient *)n)->oc_Flags & OCF_MAYWAIT) != 0; place_Unlock(op); return w; }
BOOL owner_Enter(struct OwnerPlace *op, struct TaskOwner *o, struct OwnerClient *c)
{
    if (o->to_Kind == TOK_HELD && c->oc_Flags & OCF_MAYWAIT) return FALSE;
    if (c->oc_Flags & OCF_ENDONLY) c->oc_Users = NULL;
    c->oc_Hears = client_Hears; c->oc_EarFlags = (c->oc_Flags & OCF_ENDONLY ? EF_ONCE : 0) | (c->oc_Flags & OCF_LAST ? EF_LAST : 0);
    place_Lock(op); c->oc_Uses = 1; c->oc_State = OCS_ENTERED; if (!(c->oc_Flags & OCF_ENDONLY)) list_AddHead(&PLACE_TABLE(op)->ot_Clients, &c->oc_All); place_Unlock(op);
    if (life_Listen(op, &o->to_Life, EAR(c))) return TRUE;
    place_Lock(op); if (!(c->oc_Flags & OCF_ENDONLY)) list_Remove(&c->oc_All); place_Unlock(op); return FALSE;
}
struct OwnerClient *owner_Find(struct OwnerPlace *op, struct TaskOwner *o, APTR k, APTR k2)
{
    struct MinNode *n; struct OwnerClient *r = NULL; place_Lock(op);
    for (n = FIRST(&o->to_Life.lf_Waits); IS_NODE(n) && !r; n = n->mln_Succ) if (((struct OwnerClient *)n)->oc_Hears == client_Hears && ((struct OwnerClient *)n)->oc_Key == k && ((struct OwnerClient *)n)->oc_Key2 == k2) (r = (struct OwnerClient *)n)->oc_Uses++;
    place_Unlock(op); return r;
}
BOOL owner_Release(struct OwnerPlace *op, struct OwnerClient *c)
{
    BOOL mine = FALSE; place_Lock(op);
    if (--c->oc_Uses == 0) { mine = life_DeafLocked(EAR(c)); if (mine) c->oc_State = OCS_OUT; else mine = c->oc_State == OCS_LEFT; if (mine && !(c->oc_Flags & OCF_ENDONLY)) list_Remove(&c->oc_All); }
    place_Unlock(op); return mine;
}
APTR owner_Check(struct OwnerPlace *op, struct OwnerClient *c, APTR key)
{ struct MinNode *n; APTR r = NULL; place_Lock(op); for (n = FIRST(&PLACE_TABLE(op)->ot_Clients); IS_NODE(n); n = n->mln_Succ) if (n == &c->oc_All) { if (c->oc_Key == key) r = c->oc_Key2; break; } place_Unlock(op); return r; }
