/* Original project material, MIT licence. A MODEL, not AROS code and no decision for it: part 1 looked at again (docs/part-1-revisited.md).
 * One rule in place of allocations: WHO BEGINS GIVES THE ROOM. The core never allocates, frees or fails for memory.
 * - lean_Leave() and lean_Drop() say TRUE to one caller: nobody else has the owner, its room is yours. If somebody still has it, the last one calls lo_Room().
 * - A context is unlinked before its owner is let go, so both may lie in one block.
 * - No list of all owners and no number: nobody reads them.   - No OCF_LAST: lo_Room() comes after every client.
 * - An owner without a context (TOK_HELD) is made as such.
 * Included after owner_place.h: the same lock, table, word in the task and struct OwnerClient as the core that it is compared with. */
struct LeanOwner { ULONG lo_Holders; UBYTE lo_Kind, lo_State; struct MinList lo_Clients, lo_Ended; void (*lo_Room)(struct LeanOwner *, ULONG self); };
struct LeanContext { struct TaskContext lc_Public; struct MinNode lc_Node; struct LeanContext *lc_Previous; struct Task *lc_Task; ULONG lc_TaskID; UBYTE lc_Responsible; };
#define LCX(n) ((struct LeanContext *)((UBYTE *)(n) - offsetof(struct LeanContext, lc_Node)))
#define LEAN_TOP(op, me) (*(struct LeanContext **)&PLACE_CONTEXT(op, me))
#define LFIRST(l) ((struct MinNode *)(l)->mlh_Head)
#define LNODE(n) ((n)->mln_Succ != NULL)
static int lean_fault;
static inline void ll_new(struct MinList *l) { l->mlh_Head = (struct MinNode *)&l->mlh_Tail; l->mlh_Tail = NULL; l->mlh_TailPred = (struct MinNode *)&l->mlh_Head; }
static inline void ll_head(struct MinList *l, struct MinNode *n) { n->mln_Succ = l->mlh_Head; n->mln_Pred = (struct MinNode *)&l->mlh_Head; l->mlh_Head->mln_Pred = n; l->mlh_Head = n; }
static inline void ll_tail(struct MinList *l, struct MinNode *n) { n->mln_Succ = (struct MinNode *)&l->mlh_Tail; n->mln_Pred = l->mlh_TailPred; l->mlh_TailPred->mln_Succ = n; l->mlh_TailPred = n; }
static inline void ll_out(struct MinNode *n) { n->mln_Pred->mln_Succ = n->mln_Succ; n->mln_Succ->mln_Pred = n->mln_Pred; }

/* The maker has the first hold */
static void lean_Make(struct LeanOwner *o, ULONG kind, void (*room)(struct LeanOwner *, ULONG))
{ o->lo_Holders = 1; o->lo_Kind = kind; o->lo_State = TOS_OPEN; ll_new(&o->lo_Clients); ll_new(&o->lo_Ended); o->lo_Room = room; }

/* c: room, all 0. own: the caller made o, and gives his hold to the context, which is responsible for the end. Else FALSE if o is ending or a TOK_HELD */
static BOOL lean_Begin(struct OwnerPlace *op, struct Task *me, struct LeanContext *c, struct LeanOwner *o, BOOL own)
{
    BOOL ok;
    c->lc_Public.tcx_Owner = o; c->lc_Public.tcx_Kind = o->lo_Kind; if (!own || o->lo_Kind != TOK_RUN) c->lc_Public.tcx_Program = TCP_ENDED;
    c->lc_Previous = LEAN_TOP(op, me); c->lc_Task = me; c->lc_TaskID = PLACE_TASKID(me); c->lc_Responsible = own;
    place_Lock(op); ok = own || (o->lo_State == TOS_OPEN && o->lo_Kind != TOK_HELD);
    if (ok) { if (!own) o->lo_Holders++; ll_head(&PLACE_TABLE(op)->ot_Contexts, &c->lc_Node); }
    place_Unlock(op); if (ok) LEAN_TOP(op, me) = c;
    return ok;
}
static void lean_Tell(struct OwnerPlace *op, struct LeanOwner *o, ULONG how)
{
    for (;;) {
        struct OwnerClient *c; void (*f)(struct OwnerClient *, ULONG, ULONG);
        place_Lock(op); c = (struct OwnerClient *)o->lo_Clients.mlh_TailPred; if (!c->oc_Node.mln_Pred) { place_Unlock(op); return; }
        ll_out(&c->oc_Node); f = c->oc_Function;
        if (c->oc_Flags & OCF_ENDONLY) { c->oc_State = OCS_OUT; c->oc_Owner = NULL; } else { c->oc_State = OCS_ENDED; ll_tail(&o->lo_Ended, &c->oc_Node); }
        place_Unlock(op); f(c, OCP_END, how);
    }
}
static void lean_End(struct OwnerPlace *op, struct LeanOwner *o, ULONG how)
{ BOOL first; place_Lock(op); first = o->lo_State == TOS_OPEN; o->lo_State = TOS_CLOSING; place_Unlock(op); if (first) lean_Tell(op, o, how); }
static void lean_Hold(struct OwnerPlace *op, struct LeanOwner *o) { place_Lock(op); o->lo_Holders++; place_Unlock(op); }
/* TRUE: that was the last hold, every client has been released, and nobody else will touch o */
static BOOL lean_Out(struct OwnerPlace *op, struct LeanOwner *o)
{
    BOOL last;
    place_Lock(op);
    if (o->lo_Kind == TOK_HELD && o->lo_Holders == 1 && o->lo_State == TOS_OPEN)
    { o->lo_State = TOS_CLOSING; place_Unlock(op); lean_Tell(op, o, OCH_OWN); place_Lock(op); }
    last = --o->lo_Holders == 0; place_Unlock(op);
    if (lean_fault == 1) return TRUE;                                       /* says "yours" though others have it */
    if (!last) return FALSE;
    for (;;) {
        struct OwnerClient *c; void (*f)(struct OwnerClient *, ULONG, ULONG); ULONG *users; BOOL unused;
        place_Lock(op); c = (struct OwnerClient *)LFIRST(&o->lo_Ended); if (!LNODE(&c->oc_Node)) { place_Unlock(op); break; }
        ll_out(&c->oc_Node); c->oc_State = OCS_GOING; f = c->oc_Function; users = c->oc_Users; place_Unlock(op);
        f(c, OCP_GONE, 0);
        place_Lock(op); c->oc_Owner = NULL; c->oc_State = OCS_LEFT; unused = c->oc_Uses == 0; if (unused) ll_out(&c->oc_All); place_Unlock(op);
        if (unused) f(c, OCP_FREE, 0);
        if (users) { place_Lock(op); (*users)--; place_Unlock(op); }
    }
    return TRUE;
}
/* For all but the maker. self: the calling task is going away, and may still stand on the room */
static void lean_Drop(struct OwnerPlace *op, struct LeanOwner *o, ULONG self)
{ void (*room)(struct LeanOwner *, ULONG) = o->lo_Room; if (lean_fault == 2) { lean_Out(op, o); return; } if (lean_Out(op, o) && room) room(o, lean_fault == 3 ? 0 : self); }

static BOOL lean_Pop(struct OwnerPlace *op, struct Task *me, struct LeanContext *c, BOOL keep, BOOL maker, ULONG self);
static void lean_Above(struct OwnerPlace *op, struct Task *me, struct LeanContext *c) { while (LEAN_TOP(op, me) != c) lean_Pop(op, me, LEAN_TOP(op, me), FALSE, FALSE, 0); }
/* maker: the caller gave the room of the owner. TRUE: he has it back */
static BOOL lean_Pop(struct OwnerPlace *op, struct Task *me, struct LeanContext *c, BOOL keep, BOOL maker, ULONG self)
{
    struct LeanOwner *o = c->lc_Public.tcx_Owner; BOOL own = c->lc_Responsible;
    if (own && !keep) { lean_End(op, o, OCH_OWN); lean_Above(op, me, c); }
    LEAN_TOP(op, me) = c->lc_Previous;
    if (lean_fault != 4) { place_Lock(op); ll_out(&c->lc_Node); place_Unlock(op); }    /* 4: still in the list when the room goes */
    if (keep) return FALSE;
    if (own && maker) return lean_Out(op, o);
    lean_Drop(op, o, self); return FALSE;
}
/* TRUE: the room of the owner that this context made is the caller's again. FALSE: not yet, lo_Room() will come; or it was only joined.
   The room of the context itself is always the caller's. keep: the context goes, the owner stays, with the hold of its maker */
static BOOL lean_Leave(struct OwnerPlace *op, struct Task *me, struct LeanContext *c, BOOL keep) { lean_Above(op, me, c); return lean_Pop(op, me, c, keep && c->lc_Responsible, TRUE, 0); }
/* Does anybody know an owner whose context has just been left with keep? */
static BOOL lean_Known(struct OwnerPlace *op, struct LeanOwner *o) { BOOL k; place_Lock(op); k = o->lo_Holders > 1 || LNODE(LFIRST(&o->lo_Clients)); place_Unlock(op); return k; }
static void lean_LeaveAll(struct OwnerPlace *op, struct Task *me) { while (LEAN_TOP(op, me)) lean_Pop(op, me, LEAN_TOP(op, me), FALSE, FALSE, 1); }
static void lean_TaskGone(struct OwnerPlace *op, struct Task *task, ULONG id)
{
    for (;;) {
        struct LeanContext *c = NULL; struct MinNode *n; struct LeanOwner *o; BOOL own;
        place_Lock(op);
        for (n = LFIRST(&PLACE_TABLE(op)->ot_Contexts); LNODE(n); n = n->mln_Succ)
            if (LCX(n)->lc_Task == task && LCX(n)->lc_TaskID == id) { c = LCX(n); ll_out(n); if (c->lc_Responsible) ((struct LeanOwner *)c->lc_Public.tcx_Owner)->lo_State = TOS_CLOSING; break; }
        place_Unlock(op); if (!c) return;
        o = c->lc_Public.tcx_Owner; own = c->lc_Responsible; if (own) lean_Tell(op, o, OCH_FOREIGN);
        lean_Drop(op, o, 0);
    }
}
static BOOL lean_Enter(struct OwnerPlace *op, struct LeanOwner *o, struct OwnerClient *c)
{
    BOOL ok; place_Lock(op); ok = o->lo_State == TOS_OPEN && !(o->lo_Kind == TOK_HELD && (c->oc_Flags & OCF_MAYWAIT));
    if (ok) {
        c->oc_Owner = o; c->oc_State = OCS_ENTERED; c->oc_Uses = 1;
        if (c->oc_Flags & OCF_ENDONLY) c->oc_Users = NULL; else ll_head(&PLACE_TABLE(op)->ot_Clients, &c->oc_All);
        if (c->oc_Users) (*c->oc_Users)++;
        ll_tail(&o->lo_Clients, &c->oc_Node);
    }
    place_Unlock(op); return ok;
}
