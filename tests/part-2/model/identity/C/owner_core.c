/* C: see owner_core.h. The order of the locks is: that of the account, then that of life.c, which calls nobody while it has its own. So there is no window between
 * "has it users" and "is it still waiting", and neither side looks into the other. */
#include "owner_place.h"
#include "list.h"
#include "account_place.h"      /* acc_Lock(), acc_Unlock(), place_: whom to ask when an ear is called */
#define CLIENT(n) ((struct OwnerClient *)((UBYTE *)(n) - offsetof(struct OwnerClient, oc_Entered)))
/* oc_Entered: in the list of its owner, as long as it can be found there. oc_All: as in part 1, only for owner_Check(). One index for the whole system was tried first: then a client that
 * somebody forgets, in memory that goes, brings down every search of everybody */
static void room_Owner(struct OwnerPlace *op, struct Life *l) { place_Free(op, l, sizeof(struct TaskOwner)); }
static void room_Part(struct OwnerPlace *op, struct Life *l) { struct TaskContextNode *c = CTX((struct Part *)l); place_Free(op, c, sizeof *c); }

static void client_Hears(struct Ear *e, ULONG moment, ULONG how)
{
    struct OwnerClient *c = (struct OwnerClient *)e; void (*f)(struct OwnerClient *, ULONG, ULONG); BOOL unused;
    acc_Lock(place_);
    f = c->oc_Function;
    if (moment == LM_ENDS)
    {
        if (c->oc_State == OCS_ENTERED) list_Remove(&c->oc_Entered);
        if (c->oc_Flags & OCF_ENDONLY) { c->oc_State = OCS_OUT; c->oc_Owner = NULL; } else c->oc_State = OCS_ENDED;
        acc_Unlock(place_); f(c, OCP_END, how); return;
    }
    if (c->oc_State == OCS_ENTERED) list_Remove(&c->oc_Entered);    /* LM_LOST, or its LM_ENDS did not come so far: the task was removed */
    if (moment == LM_LOST) { c->oc_Owner = NULL; c->oc_State = c->oc_Flags & OCF_ENDONLY ? OCS_OUT : OCS_LEFT; acc_Unlock(place_); return; }
    c->oc_State = OCS_GOING; acc_Unlock(place_);
    f(c, OCP_GONE, 0);
    acc_Lock(place_); c->oc_Owner = NULL; c->oc_State = OCS_LEFT; if ((unused = c->oc_Uses == 0)) list_Remove(&c->oc_All); acc_Unlock(place_);
    if (unused) f(c, OCP_FREE, 0);
}
void owner_Init(struct OwnerTable *ot) { list_New(&ot->ot_Owners); list_New(&ot->ot_Contexts); list_New(&ot->ot_Clients); ot->ot_Number = 0; }
struct TaskContextNode *owner_Begin(struct OwnerPlace *op, struct Task *me, struct TaskOwner *join, ULONG kind)
{
    struct TaskContextNode *ctx = place_Alloc(op, sizeof *ctx); struct TaskOwner *o = join;
    if (!ctx) return NULL;
    if (!join)
    {
        if (!(o = place_Alloc(op, sizeof *o))) { place_Free(op, ctx, sizeof *ctx); return NULL; }
        o->to_Kind = kind; list_New(&o->to_Entered); life_Begin(op, &o->to_Life, kind == TOK_HELD); o->to_Life.lf_Room = room_Owner;
    }
    ctx->tcn_Public.tcx_Owner = o; ctx->tcn_Public.tcx_Kind = o->to_Kind; ctx->tcn_Part.p_Life.lf_Room = room_Part;
#ifdef TCP_ENDED
    if (join || kind != TOK_RUN) ctx->tcn_Public.tcx_Program = TCP_ENDED;
#endif
    if (!part_Begin(op, me, &ctx->tcn_Part, &o->to_Life, join != NULL)) { place_Free(op, ctx, sizeof *ctx); return NULL; }
    return ctx;
}
struct TaskOwner *owner_Leave(struct OwnerPlace *op, struct Task *me, struct TaskContextNode *ctx, BOOL keep) { return (struct TaskOwner *)part_Leave(op, me, &ctx->tcn_Part, keep); }
void owner_LeaveAll(struct OwnerPlace *op, struct Task *me) { struct Part *p; while ((p = PLACE_PART(op, me))) part_Leave(op, me, p, FALSE); }
void owner_TaskGone(struct OwnerPlace *op, struct Task *task, ULONG id) { part_TaskGone(op, task, id); }
void owner_End(struct OwnerPlace *op, struct TaskOwner *o, ULONG how) { life_End(op, &o->to_Life, how); }
void owner_Hold(struct OwnerPlace *op, struct TaskOwner *o) { life_Hold(op, &o->to_Life); }
void owner_Drop(struct OwnerPlace *op, struct TaskOwner *o) { life_Drop(op, &o->to_Life); }

BOOL owner_MayWait(struct OwnerPlace *op, struct TaskOwner *o)
{
    struct MinNode *n; BOOL w = FALSE;
    acc_Lock(op);
    for (n = FIRST(&o->to_Entered); IS_NODE(n); n = n->mln_Succ) w |= (CLIENT(n)->oc_Flags & OCF_MAYWAIT) != 0;
    acc_Unlock(op); return w;
}
BOOL owner_Enter(struct OwnerPlace *op, struct TaskOwner *o, struct OwnerClient *c)
{
    BOOL ok;
    if (o->to_Kind == TOK_HELD && c->oc_Flags & OCF_MAYWAIT) return FALSE;
    if (c->oc_Flags & OCF_ENDONLY) c->oc_Users = NULL;
    c->oc_Ear.e_Function = client_Hears; c->oc_Ear.e_Code = c->oc_Users; c->oc_Ear.e_Flags = (c->oc_Flags & OCF_ENDONLY ? EF_ONCE : 0) | (c->oc_Flags & OCF_LAST ? EF_LAST : 0);
    acc_Lock(op);
    if ((ok = life_Listen(op, &o->to_Life, &c->oc_Ear))) { c->oc_Owner = o; c->oc_Uses = 1; c->oc_State = OCS_ENTERED; list_AddTail(&o->to_Entered, &c->oc_Entered); if (!(c->oc_Flags & OCF_ENDONLY)) list_AddHead(&PLACE_TABLE(op)->ot_Clients, &c->oc_All); }
    acc_Unlock(op); return ok;
}
struct OwnerClient *owner_Find(struct OwnerPlace *op, struct TaskOwner *o, APTR k, APTR k2)
{
    struct MinNode *n; struct OwnerClient *r = NULL;
    acc_Lock(op);
    for (n = FIRST(&o->to_Entered); IS_NODE(n) && !r; n = n->mln_Succ)
        if (CLIENT(n)->oc_Key == k && CLIENT(n)->oc_Key2 == k2) (r = CLIENT(n))->oc_Uses++;
    acc_Unlock(op); return r;
}
BOOL owner_Release(struct OwnerPlace *op, struct OwnerClient *c)
{
    BOOL mine = FALSE;
    acc_Lock(op);
    if (--c->oc_Uses == 0)
    {
        /* Out of the owner's list first: once the ear is deaf, nothing keeps the owner, and that list is in it */
        if (c->oc_State == OCS_ENTERED) { list_Remove(&c->oc_Entered); c->oc_State = OCS_ENDED; if (life_Deaf(op, &c->oc_Ear)) { c->oc_State = OCS_OUT; c->oc_Owner = NULL; mine = TRUE; } }   /* else its end is on the way */
        else mine = c->oc_State == OCS_LEFT;
        if (mine && !(c->oc_Flags & OCF_ENDONLY)) list_Remove(&c->oc_All);
    }
    acc_Unlock(op); return mine;
}
APTR owner_Check(struct OwnerPlace *op, struct OwnerClient *c, APTR key)
{
    struct MinNode *n; APTR r = NULL;
    acc_Lock(op);
    for (n = FIRST(&PLACE_TABLE(op)->ot_Clients); IS_NODE(n); n = n->mln_Succ)
        if (n == &c->oc_All) { if (c->oc_Key == key) r = c->oc_Key2; break; }
    acc_Unlock(op); return r;
}
