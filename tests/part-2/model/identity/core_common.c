/* What the maker of a run or a library does: he gives the room, and the account enters as an ear */
static void room_Owner(struct OwnerPlace *op, struct Life *l) { place_Free(op, l, sizeof(struct TaskOwner)); }
static void room_Part(struct OwnerPlace *op, struct Life *l) { struct TaskContextNode *c = CTX((struct Part *)l); place_Free(op, c, sizeof *c); }
void owner_Init(struct OwnerTable *ot) { place_ = (struct OwnerPlace *)ot; /* it lies first there */ list_New(&ot->ot_Owners); list_New(&ot->ot_Contexts); list_New(&ot->ot_Clients); ot->ot_Number = 0; }
struct TaskContextNode *owner_Begin(struct OwnerPlace *op, struct Task *me, struct TaskOwner *join, ULONG kind)
{
    struct TaskContextNode *ctx = place_Alloc(op, sizeof *ctx); struct TaskOwner *o = join;
    if (!ctx) return NULL;
    if (!join)
    {
        if (!(o = place_Alloc(op, sizeof *o))) { place_Free(op, ctx, sizeof *ctx); return NULL; }
        o->to_Kind = kind; life_Begin(op, &o->to_Life, kind == TOK_HELD); o->to_Life.lf_Room = room_Owner; account_New(op, o);
    }
    ctx->tcn_Public.tcx_Owner = o; ctx->tcn_Public.tcx_Kind = o->to_Kind; ctx->tcn_Part.p_Life.lf_Room = room_Part;
    if (!part_Begin(op, me, &ctx->tcn_Part, &o->to_Life, join != NULL)) { place_Free(op, ctx, sizeof *ctx); return NULL; }
    return ctx;
}
struct TaskOwner *owner_Leave(struct OwnerPlace *op, struct Task *me, struct TaskContextNode *ctx, BOOL keep)
{   /* nobody has entered and nobody else holds it, so nobody knows it: not kept */
    if (keep) { struct TaskOwner *o = ctx->tcn_Public.tcx_Owner; BOOL others; place_Lock(op); others = o->to_Life.lf_Holds > 1; place_Unlock(op); keep = others || account_Used(op, o); }
    return (struct TaskOwner *)part_Leave(op, me, &ctx->tcn_Part, keep);
}
void owner_LeaveAll(struct OwnerPlace *op, struct Task *me) { struct Part *p; while ((p = PLACE_PART(op, me))) part_Leave(op, me, p, FALSE); }
void owner_TaskGone(struct OwnerPlace *op, struct Task *task, ULONG id) { part_TaskGone(op, task, id); }
void owner_End(struct OwnerPlace *op, struct TaskOwner *o, ULONG how) { life_End(op, &o->to_Life, how); }
void owner_Hold(struct OwnerPlace *op, struct TaskOwner *o) { life_Hold(op, &o->to_Life); }
void owner_Drop(struct OwnerPlace *op, struct TaskOwner *o) { life_Drop(op, &o->to_Life); }
