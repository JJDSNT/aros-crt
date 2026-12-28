/* Original project material, MIT licence. A MODEL for step 5 of part 2 (F91), way J, second form. Not AROS code and no decision for it.
 * An owner opens a memory (what one loaded library hands out). Whether it did is one bit, with the YOUNGER of the two, who got room for all older ones.
 * - y_enter(): the caller brings the structure, with room for y_need() bits; nothing here allocates. 0: others came meanwhile and it is too small, try again.
 * - Properties used: only a LOADED library can be opened, so its place is free again when it is unloaded, and an owner needs no room for what is only
 *   kept (y_closed tells who came later). A bit is only ever set, and cleared once, at the owner's end.
 * - The kept ones are in the order in which they were unloaded, so an owner that ends looks only at those unloaded in its time.
 * - No hold of the lock looks at more than Y_BATCH entries. Whoever goes on later marks his position with an entry of his own, in his own structure
 *   and never on a stack: the task may be removed between two holds, and another one finishes the end by calling y_end() again.
 * To be defined before: Y_LOCK(t), Y_UNLOCK(t), Y_BETWEEN() (a test can break off here), y_u32, y_u64 */
#ifndef Y_BATCH
#define Y_BATCH 16
#endif
enum { Y_MARK, Y_OWNER, Y_LOADED, Y_KEPT };
struct y { struct y *next, *prev; y_u64 birth, closed; y_u32 place, room, count; unsigned char kind, step; struct y *dying; void *user; y_u32 map[1]; };
struct ytable { struct y owners, loaded, kept; y_u64 births; };
#define Y_SIZE(bits) (sizeof(struct y) + ((bits) / 32) * sizeof(y_u32))
#define Y_BITS(need) (((need) + 32) & ~31u)
static int y_fault; static unsigned y_most, y_steps;
#define Y_DONE() do { if (y_steps > y_most) y_most = y_steps; y_steps = 0; Y_UNLOCK(t); } while (0)
static void y_empty(struct y *h) { h->next = h->prev = h; h->kind = Y_MARK; }
static void y_table(struct ytable *t) { y_empty(&t->owners); y_empty(&t->loaded); y_empty(&t->kept); t->births = 0; }
static void y_put(struct y *before, struct y *x) { x->next = before; x->prev = before->prev; before->prev->next = x; before->prev = x; }
static void y_out(struct y *x) { x->next->prev = x->prev; x->prev->next = x->next; }
/* Highest place + 1. A mark carries the place it has reached, never more than what lies before it plus one, so it does no harm to count it */
static y_u32 y_high(struct y *h) { return h->prev == h ? 0 : h->prev->place + 1; }
static y_u32 y_need(struct ytable *t, int kind) { y_u32 n; Y_LOCK(t); n = y_high(kind == Y_OWNER ? &t->loaded : &t->owners); Y_DONE(); return n; }
static int y_bit(struct y *c, y_u32 p) { return p < c->room && (c->map[p / 32] >> (p % 32) & 1); }
static struct y *y_carrier(struct y *o, struct y *m) { return m->birth > o->birth ? m : o; }
static int y_holds(struct y *o, struct y *m)
{
    if (y_fault != 2 && m->closed && o->birth > m->closed) return 0;    /* came when it could not be opened any more */
    if (y_fault == 1) return y_bit(o, m->place) || y_bit(m, o->place);
    return y_carrier(o, m) == m ? y_bit(m, o->place) : y_bit(o, m->place);
}
/* A LOWER place behind the mark is one that somebody took while the search was interrupted: go past it. Fault 6 took it for the end of a gap */
static int y_gap(struct y *x, struct y *n) { return y_fault == 6 ? n->place != x->place : n->place > x->place; }
static int y_enter(struct ytable *t, struct y *x, int kind, y_u32 room)
{
    struct y *h = kind == Y_OWNER ? &t->owners : &t->loaded, *n; int first = 1, i;
    x->kind = Y_MARK; x->place = 0; x->room = room; x->count = 1; x->closed = 0; x->step = 0; x->dying = NULL; for (i = 0; i <= (int)(room / 32); i++) x->map[i] = 0;
    for (;;) {
        Y_LOCK(t);
        if (first) n = h->next; else { n = x->next; y_out(x); }
        for (first = 0; n != h && y_steps < Y_BATCH; n = n->next) { y_steps++; if (n->kind != Y_MARK) { if (y_gap(x, n)) break; if (n->place == x->place) x->place++; } }
        y_put(n, x);
        if (n == h || (n->kind != Y_MARK && y_gap(x, n))) break;
        Y_DONE(); Y_BETWEEN();
    }
    if (y_fault != 5 && y_high(kind == Y_OWNER ? &t->loaded : &t->owners) > room) { y_out(x); Y_DONE(); return 0; }
    x->birth = ++t->births; x->kind = kind; Y_DONE(); return 1;
}
/* The caller works in the name of o, and m can not be unloaded meanwhile */
static int y_open(struct ytable *t, struct y *o, struct y *m)
{
    struct y *c; y_u32 p; int ok = 1;
    Y_LOCK(t);
    if (!y_holds(o, m)) { c = y_carrier(o, m); p = c == m ? o->place : m->place; if (p >= c->room) ok = 0; else { c->map[p / 32] |= (y_u32)1 << (p % 32); m->count++; } }
    Y_DONE(); return ok;
}
/* Nobody works in the name of o any more. May be called again by somebody else, if the task that did it is gone. The caller frees o afterwards */
static void y_end(struct ytable *t, struct y *o, void (*gone)(struct y *), struct y *mark)
{
    struct y *m, *h, *n, *c;
    for (;;) {
        if ((m = o->dying) && y_fault != 4) { o->dying = NULL; gone(m); }
        Y_LOCK(t);
        if (o->step == 3) { Y_DONE(); return; }
        if (!o->step) { o->step = 1; mark->kind = Y_MARK; mark->place = 0; y_put(t->loaded.next, mark); }
        h = o->step == 1 ? &t->loaded : &t->kept; n = o->step == 1 ? mark->next : mark->prev; y_out(mark);
        for (m = NULL; n != h && y_steps < Y_BATCH && !m; n = o->step == 1 ? n->next : n->prev) {
            y_steps++; if (n->kind == Y_MARK) continue;
            if (o->step == 2 && n->closed < o->birth && y_fault != 2) { n = h; break; }     /* this one, and all before it, were unloaded before o was there */
            mark->place = n->place;
            if (y_holds(o, n)) { c = y_carrier(o, n); if (y_fault != 3) { y_u32 p = c == n ? o->place : n->place; c->map[p / 32] &= ~((y_u32)1 << (p % 32)); } if (!--n->count) m = n; } }
        if (m) { y_out(m); o->dying = m; }              /* n is the next one to look at */
        if (n == h && o->step == 1) { o->step = 2; mark->place = 0; y_put(&t->kept, mark); }     /* from the last one unloaded backwards. What is unloaded from now on was looked at in step 1 */
        else if (n == h) { o->step = 3; y_out(o); }
        else y_put(o->step == 1 ? n : n->next, mark);
        Y_DONE(); Y_BETWEEN();
        if (o->step == 3 && !o->dying) return;
    }
}
/* all 0: the library is unloaded. all 1: no block is left */
static void y_drop(struct ytable *t, struct y *m, int all, void (*gone)(struct y *))
{
    int last; Y_LOCK(t); y_out(m); if (m->kind == Y_LOADED) { m->kind = Y_KEPT; m->closed = ++t->births; m->count--; }
    last = all || !m->count; if (!last) y_put(&t->kept, m); Y_DONE(); if (last) gone(m);
}
