/* Original project material, MIT licence. A MODEL for step 5 of part 2 (F91): the rule of way J, "the younger of the two brings the room", with plain entries
 * in lists. No bits, no places, no search for a place, no walk through all libraries, no list of owners or of libraries. Not AROS code and no decision for it.
 * Why the room suffices: a pair is entered once. Of the libraries older than an owner only those can be opened that were loaded when it was born; of the
 * owners older than a library only those can open it that were alive when it was loaded. So each brings as many entries as there are of the other kind. */
#ifndef Y_BATCH
#define Y_BATCH 16
#endif
enum { Y_MARK, Y_OWNER, Y_LOADED, Y_KEPT };
struct plink { struct plink *next, *prev; };
struct pair { struct plink ofowner, oflib; struct y *lib; };
struct y { struct plink pairs; y_u64 birth; y_u32 room, used, count; unsigned char kind, step; struct y *dying; void *user; struct pair at[]; };
struct ytable { y_u64 births; y_u32 owners, loaded; };
#define Y_SIZE(n) (sizeof(struct y) + (n) * sizeof(struct pair))
#ifndef Y_BITS
#define Y_BITS(need) (need)
#endif
static int y_fault; static unsigned y_most, y_steps;
#define Y_DONE() do { if (y_steps > y_most) y_most = y_steps; y_steps = 0; Y_UNLOCK(t); } while (0)
static void p_empty(struct plink *l) { l->next = l->prev = l; }
static void p_put(struct plink *l, struct plink *n) { n->next = l->next; n->prev = l; l->next->prev = n; l->next = n; }
static void p_out(struct plink *n) { n->next->prev = n->prev; n->prev->next = n->next; }
static void y_table(struct ytable *t) { t->births = 0; t->owners = t->loaded = 0; }
static y_u32 y_need(struct ytable *t, int kind) { y_u32 n; Y_LOCK(t); n = kind == Y_OWNER ? t->loaded : t->owners; Y_DONE(); return n; }
/* 0: more of the other kind than there is room for; try again */
static int y_enter(struct ytable *t, struct y *x, int kind, y_u32 room)
{
    int ok; p_empty(&x->pairs); x->room = room; x->used = 0; x->count = kind == Y_LOADED; x->step = 0; x->dying = NULL; x->kind = kind;
    Y_LOCK(t); ok = y_fault == 5 || (kind == Y_OWNER ? t->loaded : t->owners) <= room;
    if (ok) { x->birth = ++t->births; if (kind == Y_OWNER) t->owners++; else t->loaded++; }
    Y_DONE(); return ok;
}
/* The caller works in the name of o, and m can not be unloaded meanwhile. Allocates nothing; 0 must not happen */
static int y_open(struct ytable *t, struct y *o, struct y *m)
{
    struct plink *n; struct y *c = y_fault != 1 && m->birth > o->birth ? m : o; struct pair *p; int ok = 1;
    Y_LOCK(t);
    for (n = o->pairs.next; n != &o->pairs && y_fault != 2; n = n->next) { y_steps++; if (((struct pair *)n)->lib == m) break; }
    if (n == &o->pairs || y_fault == 2) { if (c->used == c->room) ok = 0; else { p = &c->at[c->used++]; p->lib = m; p_put(&o->pairs, &p->ofowner); p_put(&m->pairs, &p->oflib); m->count++; } }
    Y_DONE(); return ok;
}
/* Nobody works in the name of o any more. May be called again by somebody else, if the task that did it is gone. The caller frees o afterwards */
static void y_end(struct ytable *t, struct y *o, void (*gone)(struct y *))
{
    struct y *m; int more;
    for (;;) {
        if ((m = o->dying) && y_fault != 4) { o->dying = NULL; gone(m); }
        Y_LOCK(t); if (!o->step) { o->step = 1; t->owners--; }
        for (m = NULL; !m && o->pairs.next != &o->pairs && y_steps < Y_BATCH; ) { struct pair *p = (struct pair *)o->pairs.next; y_steps++; p_out(&p->ofowner); p_out(&p->oflib); if (!--p->lib->count && y_fault != 3) m = p->lib; }
        o->dying = m; more = o->pairs.next != &o->pairs; Y_DONE(); Y_BETWEEN();
        if (!more && !o->dying) return;
    }
}
/* m is unloaded; or, with all, its last block was freed */
static void y_drop(struct ytable *t, struct y *m, int all, void (*gone)(struct y *))
{
    int last; Y_LOCK(t); if (m->kind == Y_LOADED) { m->kind = Y_KEPT; t->loaded--; m->count--; }
    last = all || !m->count; if (all) m->count++;               /* mine: no end may take it now */
    while (all && m->pairs.next != &m->pairs) {
        struct pair *p = (struct pair *)((char *)m->pairs.next - offsetof(struct pair, oflib)); p_out(&p->oflib); if (y_fault != 6) p_out(&p->ofowner); m->count--;
        if (++y_steps >= Y_BATCH) { Y_DONE(); Y_LOCK(t); } }
    Y_DONE(); if (last) gone(m);
}
