/* see life.h. The lock is short; nobody's function is called while it is held. */
#include <stddef.h>
#include "owner_place.h"
#include "life.h"
#include "list.h"

void life_Begin(struct OwnerPlace *op, struct Life *l, BOOL loose)
{
    list_New(&l->lf_Waits); list_New(&l->lf_Told);
    l->lf_State = LS_OPEN; l->lf_Loose = loose; l->lf_Holds = 1;
    place_Lock(op); l->lf_Number = ++PLACE_NUMBER(op); place_Unlock(op);
}
static void code_Left(struct OwnerPlace *op, ULONG *code) { if (code) { place_Lock(op); --*code; place_Unlock(op); } }

/* Each is moved before it is called: if this task is removed meanwhile, whoever removes it goes on with the others. again: he does; those that asked for it are called again */
static void life_Tell(struct OwnerPlace *op, struct Life *l, ULONG how, BOOL again)
{
    for (;;)
    {
        struct Ear *e = NULL; struct MinNode *n; EarFunc f; ULONG *code; BOOL once;
        place_Lock(op);
        if (again)
            for (n = FIRST(&l->lf_Told); IS_NODE(n) && !e; n = n->mln_Succ)
                if (((struct Ear *)n)->e_State == ES_IN && ((struct Ear *)n)->e_Flags & EF_RESUME) e = (struct Ear *)n;
        if (!e)
        {
            e = (struct Ear *)l->lf_Waits.mlh_TailPred;
            if (!e->e_Node.mln_Pred) { place_Unlock(op); return; }
            list_Remove(&e->e_Node);
            if (e->e_Flags & EF_ONCE) { e->e_State = ES_OUT; e->e_Life = NULL; }
            else { e->e_State = ES_IN; list_AddTail(&l->lf_Told, &e->e_Node); }
        }
        f = e->e_Function; code = e->e_Code; once = e->e_Flags & EF_ONCE;
        place_Unlock(op);
        f(e, LM_ENDS, how);
        if (once) code_Left(op, code);
        else { place_Lock(op); e->e_State = ES_TOLD; place_Unlock(op); }
    }
}
void life_End(struct OwnerPlace *op, struct Life *l, ULONG how)
{
    BOOL first;
    place_Lock(op); first = l->lf_State == LS_OPEN; l->lf_State = LS_ENDING; place_Unlock(op);
    if (first) life_Tell(op, l, how, FALSE);
}
void life_Hold(struct OwnerPlace *op, struct Life *l) { place_Lock(op); l->lf_Holds++; place_Unlock(op); }
void life_Drop(struct OwnerPlace *op, struct Life *l)
{
    BOOL last;
    place_Lock(op);
    if (l->lf_Loose && l->lf_Holds == 1 && l->lf_State == LS_OPEN)
    {
        l->lf_State = LS_ENDING; place_Unlock(op);
        life_Tell(op, l, HOW_OWN, FALSE);               /* our hold keeps it meanwhile */
        place_Lock(op);
    }
    last = --l->lf_Holds == 0;
    place_Unlock(op);
    if (!last) return;
    for (;;)
    {
        struct Ear *e; EarFunc f; ULONG *code;
        place_Lock(op);
        e = (struct Ear *)FIRST(&l->lf_Told);
        if (!IS_NODE(&e->e_Node)) { place_Unlock(op); break; }
        list_Remove(&e->e_Node); e->e_State = ES_OUT; e->e_Life = NULL; f = e->e_Function; code = e->e_Code;
        place_Unlock(op);
        f(e, LM_GONE, 0);
        code_Left(op, code);
    }
    for (;;)
    {
        struct Ear *e; EarFunc f; ULONG *code;
        place_Lock(op);
        e = (struct Ear *)FIRST(&l->lf_Waits);
        if (!IS_NODE(&e->e_Node)) { place_Unlock(op); break; }
        list_Remove(&e->e_Node); e->e_State = ES_OUT; e->e_Life = NULL; f = e->e_Function; code = e->e_Code;
        place_Unlock(op);
        f(e, LM_LOST, 0);
        code_Left(op, code);
    }
    if (l->lf_Room) l->lf_Room(op, l);
}
BOOL life_Listen(struct OwnerPlace *op, struct Life *l, struct Ear *e)
{
    BOOL ok;
    place_Lock(op);
    if ((ok = l->lf_State == LS_OPEN))
    {
        e->e_Life = l; e->e_State = ES_WAITS; if (e->e_Code) ++*e->e_Code;
        if (e->e_Flags & EF_LAST) list_AddHead(&l->lf_Waits, &e->e_Node); else list_AddTail(&l->lf_Waits, &e->e_Node);
    }
    place_Unlock(op);
    return ok;
}
BOOL life_DeafLocked(struct Ear *e)
{
    if (e->e_State != ES_WAITS) return FALSE;
    list_Remove(&e->e_Node); e->e_State = ES_OUT; e->e_Life = NULL; if (e->e_Code) --*e->e_Code;
    return TRUE;
}
BOOL life_Deaf(struct OwnerPlace *op, struct Ear *e) { BOOL ok; place_Lock(op); ok = life_DeafLocked(e); place_Unlock(op); return ok; }

BOOL part_Begin(struct OwnerPlace *op, struct Task *me, struct Part *p, struct Life *in, BOOL join)
{
    life_Begin(op, &p->p_Life, FALSE);
    p->p_In = in; p->p_Below = PLACE_PART(op, me); p->p_Task = me; p->p_TaskID = PLACE_TASKID(me); p->p_Responsible = !join;
    place_Lock(op);
    if (join && (in->lf_State != LS_OPEN || in->lf_Loose)) { place_Unlock(op); return FALSE; }
    if (join) in->lf_Holds++;                           /* else the first hold is that of the participation */
    list_AddHead(PLACE_PARTS(op), &p->p_Node);
    place_Unlock(op);
    PLACE_SETPART(op, me, p);
    return TRUE;
}
static struct Life *part_Pop(struct OwnerPlace *op, struct Task *me, struct Part *p, BOOL keep)
{
    struct Life *in = p->p_In;
    if (keep) { place_Lock(op); keep = in->lf_Holds > 1 || IS_NODE(FIRST(&in->lf_Waits)); place_Unlock(op); }
    life_End(op, &p->p_Life, HOW_OWN);
    if (p->p_Responsible && !keep) life_End(op, in, HOW_OWN);
    while (PLACE_PART(op, me) != p) part_Pop(op, me, PLACE_PART(op, me), FALSE);      /* an ear began one and left it */
    PLACE_SETPART(op, me, p->p_Below);
    place_Lock(op); list_Remove(&p->p_Node); place_Unlock(op);
    life_Drop(op, &p->p_Life);
    if (keep) return in;
    life_Drop(op, in);
    return NULL;
}
struct Life *part_Leave(struct OwnerPlace *op, struct Task *me, struct Part *p, BOOL keep)
{
    struct Part *q;
    for (q = PLACE_PART(op, me); q && q != p; q = q->p_Below) ;
    if (!q) return NULL;
    while (PLACE_PART(op, me) != p) part_Pop(op, me, PLACE_PART(op, me), FALSE);
    return part_Pop(op, me, p, keep && p->p_Responsible);
}
/* That task was stopped and will not run again. An end that it had begun is carried on */
void part_TaskGone(struct OwnerPlace *op, struct Task *task, ULONG id)
{
    for (;;)
    {
        struct Part *p = NULL; struct MinNode *n; struct Life *in; BOOL own;
        place_Lock(op);
        for (n = FIRST(PLACE_PARTS(op)); IS_NODE(n) && !p; n = n->mln_Succ)
            if (PART(n)->p_Task == task && PART(n)->p_TaskID == id) p = PART(n);
        if (p)
        {
            list_Remove(&p->p_Node); p->p_Life.lf_State = LS_ENDING;
            if (p->p_Responsible) p->p_In->lf_State = LS_ENDING;
        }
        place_Unlock(op);
        if (!p) return;
        in = p->p_In; own = p->p_Responsible;
        life_Tell(op, &p->p_Life, HOW_FOREIGN, TRUE);
        if (own) life_Tell(op, in, HOW_FOREIGN, TRUE);
        life_Drop(op, &p->p_Life);
        life_Drop(op, in);
    }
}
