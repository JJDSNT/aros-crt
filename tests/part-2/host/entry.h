/* Original project material, MIT licence. A MODEL for step 5 of part 2, to show what the premise "an opening brings no memory of its own" costs.
 * Here it does: one entry for each opening, kept while it is the only one of its pair. If it can not be had, the opening is REFUSED (y_open gives 0).
 * So this does not satisfy H5 on a system where a loaded library opens without an allocation. Not AROS code, no proposal.
 * Owners and libraries have records of one fixed size; nothing is reserved for anybody. */
#ifndef Y_BATCH
#define Y_BATCH 16
#endif
enum { Y_MARK, Y_OWNER, Y_LOADED, Y_KEPT };
struct plink { struct plink *next, *prev; };
struct pair { struct plink ofowner, oflib; struct y *lib; };
struct y { struct plink pairs; y_u32 count; unsigned char kind; struct y *dying; void *user; };
struct ytable { y_u32 owners, loaded; };
#define Y_SIZE(n) sizeof(struct y)
#define Y_BITS(need) 0
static int y_fault, y_poor; static unsigned y_most, y_steps;
#ifndef Y_GET
#define Y_GET() (y_poor && rand() % 100 < y_poor ? NULL : malloc(sizeof(struct pair)))
#endif
#define Y_DONE() do { if (y_steps > y_most) y_most = y_steps; y_steps = 0; Y_UNLOCK(t); } while (0)
static void p_empty(struct plink *l) { l->next = l->prev = l; }
static void p_put(struct plink *l, struct plink *n) { n->next = l->next; n->prev = l; l->next->prev = n; l->next = n; }
static void p_out(struct plink *n) { n->next->prev = n->prev; n->prev->next = n->next; }
static void y_table(struct ytable *t) { t->owners = t->loaded = 0; }
static y_u32 y_need(struct ytable *t, int kind) { return 0; }
static int y_enter(struct ytable *t, struct y *x, int kind, y_u32 room) { p_empty(&x->pairs); x->count = kind == Y_LOADED; x->dying = NULL; x->kind = kind; return 1; }
static int y_open(struct ytable *t, struct y *o, struct y *m)
{
    struct plink *n; struct pair *e = Y_GET(); if (!e) return 0;
    Y_LOCK(t);
    for (n = o->pairs.next; n != &o->pairs && y_fault != 2; n = n->next) { y_steps++; if (((struct pair *)n)->lib == m) break; }
    if (n == &o->pairs || y_fault == 2) { e->lib = m; p_put(&o->pairs, &e->ofowner); p_put(&m->pairs, &e->oflib); m->count++; e = NULL; }
    Y_DONE(); free(e); return 1;
}
static void y_end(struct ytable *t, struct y *o, void (*gone)(struct y *))
{
    struct y *m; struct pair *p; int more;
    for (;;) {
        if ((m = o->dying) && y_fault != 4) { o->dying = NULL; gone(m); }
        Y_LOCK(t); p = NULL; m = NULL;
        if (o->pairs.next != &o->pairs) { p = (struct pair *)o->pairs.next; y_steps++; p_out(&p->ofowner); p_out(&p->oflib); if (!--p->lib->count && y_fault != 3) m = p->lib; }
        o->dying = m; more = o->pairs.next != &o->pairs; Y_DONE(); free(p); Y_BETWEEN();
        if (!more && !o->dying) return;
    }
}
static void y_drop(struct ytable *t, struct y *m, int all, void (*gone)(struct y *))
{
    int last; struct pair *p; Y_LOCK(t); if (m->kind == Y_LOADED) { m->kind = Y_KEPT; m->count--; }
    last = all || !m->count; if (all) m->count++;
    while (all && m->pairs.next != &m->pairs) { p = (struct pair *)((char *)m->pairs.next - offsetof(struct pair, oflib)); p_out(&p->oflib); if (y_fault != 6) p_out(&p->ofowner); m->count--; Y_DONE(); free(p); Y_LOCK(t); }
    Y_DONE(); if (last) gone(m);
}
