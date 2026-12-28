/* A: the account is one ear. It takes no lock of life.c while it has its own, and looks into nothing of it */
#include "owner_place.h"
#include "list.h"
static pthread_mutex_t lock_ = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() pthread_mutex_lock(&lock_)
#define UNLOCK() pthread_mutex_unlock(&lock_)
#define OWN(c) ((struct TaskOwner *)(c)->oc_Owner)
static struct OwnerPlace *place_;
typedef void (*ClientFunc)(struct OwnerClient *, ULONG, ULONG);
static void users(struct OwnerPlace *op, ULONG *u, int n) { if (u) { place_Lock(op); *u += n; place_Unlock(op); } }
static void account_Hears(struct Ear *e, ULONG moment, ULONG how)
{
    struct Account *a = (struct Account *)e; struct OwnerClient *c; ClientFunc f; ULONG *u; BOOL unused;
    LOCK(); a->ac_Closed = 1; UNLOCK();
    if (moment == LM_ENDS) for (;;)
    {
        LOCK(); c = (struct OwnerClient *)a->ac_Clients.mlh_TailPred;
        if (!c->oc_Node.mln_Pred) { UNLOCK(); return; }
        list_Remove(&c->oc_Node); f = c->oc_Function;
        if (c->oc_Flags & OCF_ENDONLY) { c->oc_State = OCS_OUT; c->oc_Owner = NULL; } else { c->oc_State = OCS_ENDED; list_AddTail(&a->ac_Ended, &c->oc_Node); }
        UNLOCK(); f(c, OCP_END, how);
    }
    for (;;)
    {
        LOCK(); c = (struct OwnerClient *)FIRST(&a->ac_Ended);
        if (!IS_NODE(&c->oc_Node)) { UNLOCK(); return; }
        list_Remove(&c->oc_Node); c->oc_State = OCS_GOING; f = c->oc_Function; u = c->oc_Users; UNLOCK();
        f(c, OCP_GONE, 0);
        LOCK(); c->oc_Owner = NULL; c->oc_State = OCS_LEFT; if ((unused = c->oc_Uses == 0)) list_Remove(&c->oc_All); UNLOCK();
        if (unused) f(c, OCP_FREE, 0);
        users(place_, u, -1);
    }
}
static void account_New(struct OwnerPlace *op, struct TaskOwner *o)
{
    struct Account *a = &o->to_Account; list_New(&a->ac_Clients); list_New(&a->ac_Ended);
    a->ac_Ear.e_Function = account_Hears; a->ac_Ear.e_Flags = RESUME_FLAG; life_Listen(op, &o->to_Life, &a->ac_Ear);
}
static BOOL account_Used(struct OwnerPlace *op, struct TaskOwner *o) { BOOL u; LOCK(); u = IS_NODE(FIRST(&o->to_Account.ac_Clients)); UNLOCK(); return u; }
#include "core_common.c"
BOOL owner_MayWait(struct OwnerPlace *op, struct TaskOwner *o)
{ struct MinNode *n; BOOL w = FALSE; LOCK(); for (n = FIRST(&o->to_Account.ac_Clients); IS_NODE(n); n = n->mln_Succ) w |= (((struct OwnerClient *)n)->oc_Flags & OCF_MAYWAIT) != 0; UNLOCK(); return w; }
BOOL owner_Enter(struct OwnerPlace *op, struct TaskOwner *o, struct OwnerClient *c)
{
    struct Account *a = &o->to_Account; BOOL ok; if (c->oc_Flags & OCF_ENDONLY) c->oc_Users = NULL;
    if (o->to_Kind == TOK_HELD && c->oc_Flags & OCF_MAYWAIT) return FALSE;
    users(op, c->oc_Users, 1); LOCK();
    if ((ok = !a->ac_Closed))
    {
        c->oc_Owner = o; c->oc_State = OCS_ENTERED; c->oc_Uses = 1; if (!(c->oc_Flags & OCF_ENDONLY)) list_AddHead(&PLACE_TABLE(op)->ot_Clients, &c->oc_All);
        if (c->oc_Flags & OCF_LAST) list_AddHead(&a->ac_Clients, &c->oc_Node); else list_AddTail(&a->ac_Clients, &c->oc_Node);
    }
    UNLOCK(); if (!ok) users(op, c->oc_Users, -1); return ok;
}
struct OwnerClient *owner_Find(struct OwnerPlace *op, struct TaskOwner *o, APTR k, APTR k2)
{
    struct MinNode *n; struct OwnerClient *r = NULL; LOCK();
    for (n = FIRST(&o->to_Account.ac_Clients); IS_NODE(n) && !r; n = n->mln_Succ) if (((struct OwnerClient *)n)->oc_Key == k && ((struct OwnerClient *)n)->oc_Key2 == k2) (r = (struct OwnerClient *)n)->oc_Uses++;
    UNLOCK(); return r;
}
BOOL owner_Release(struct OwnerPlace *op, struct OwnerClient *c)
{
    BOOL mine = FALSE; ULONG *u = NULL; LOCK();
    if (--c->oc_Uses == 0)
    {
        if (c->oc_State == OCS_ENTERED) { list_Remove(&c->oc_Node); c->oc_State = OCS_OUT; c->oc_Owner = NULL; u = c->oc_Users; mine = TRUE; } else if (c->oc_State == OCS_LEFT) mine = TRUE;
        if (mine && !(c->oc_Flags & OCF_ENDONLY)) list_Remove(&c->oc_All);
    }
    UNLOCK(); users(op, u, -1); return mine;
}
APTR owner_Check(struct OwnerPlace *op, struct OwnerClient *c, APTR key)
{ struct MinNode *n; APTR r = NULL; LOCK(); for (n = FIRST(&PLACE_TABLE(op)->ot_Clients); IS_NODE(n); n = n->mln_Succ) if (n == &c->oc_All) { if (c->oc_Key == key) r = c->oc_Key2; break; } UNLOCK(); return r; }
