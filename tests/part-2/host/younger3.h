/* Original project material, MIT licence. A MODEL for step 5 of part 2 (F91), way J, THIRD form: who opens nothing pays nothing but a number and a link.
 * Not AROS code and no decision for it. As younger.h, but:
 * - An owner gets no place when it is born. A place is needed only to be found in the bits of a YOUNGER library. So loading gives a place to those who wait;
 *   an owner that comes and goes between two loadings never has one, and is linked and unlinked in one short hold each.
 * - An owner counts what it holds: with nothing, its end is over at once; else the walk stops at the last one.
 * - Its own link is the mark of the walk. So its place is free before the walk is over; y_closed, the number of its end, tells which bits can not be its own.
 * y_late: the owner gets not even a number when it is born. It stands in a list that is there anyway (a model of exec's lists of tasks) and has room.
 *   It is numbered when it first opens something, or by the next loading, whichever comes first. If neither came, no library was loaded in its time, so
 *   a number given now is as good as one given at birth, and the room still suffices. What stays at birth: to compare the room when it enters the list. */
#ifndef Y_BATCH
#define Y_BATCH 16
#endif
#define Y_NONE ((y_u32)-1)
enum { Y_MARK, Y_OWNER, Y_LOADED, Y_KEPT };
struct y { struct y *next, *prev; y_u64 birth, closed; y_u32 pos, place, room, count; unsigned char kind, step; struct y *dying; void *user; y_u32 map[1]; };
struct ytable { struct y owners, waiting, loaded, kept; y_u64 births; y_u32 wait; };
#define Y_SIZE(bits) (sizeof(struct y) + ((bits) / 32) * sizeof(y_u32))
#ifndef Y_BITS
#define Y_BITS(need) (((need) + 32) & ~31u)
#endif
static int y_fault, y_late; static unsigned y_most, y_steps;
#define Y_DONE() do { if (y_steps > y_most) y_most = y_steps; y_steps = 0; Y_UNLOCK(t); } while (0)
static void y_empty(struct y *h) { h->next = h->prev = h; h->kind = Y_MARK; }
static void y_table(struct ytable *t) { y_empty(&t->owners); y_empty(&t->waiting); y_empty(&t->loaded); y_empty(&t->kept); t->births = 0; t->wait = 0; }
static void y_put(struct y *before, struct y *x) { x->next = before; x->prev = before->prev; before->prev->next = x; before->prev = x; }
static void y_out(struct y *x) { x->next->prev = x->prev; x->prev->next = x->next; }
static y_u32 y_high(struct y *h) { return h->prev == h ? 0 : h->prev->pos + 1; }
static y_u32 y_need(struct ytable *t, int kind) { y_u32 n; Y_LOCK(t); n = kind == Y_OWNER ? y_high(&t->loaded) : y_high(&t->owners) + t->wait; Y_DONE(); return n; }
static int y_bit(struct y *c, y_u32 p) { return p < c->room && (c->map[p / 32] >> (p % 32) & 1); }
static struct y *y_carrier(struct y *o, struct y *m) { return m->birth > o->birth ? m : o; }
static int y_holds(struct y *o, struct y *m)
{
    if (y_fault != 2 && m->closed && o->birth > m->closed) return 0;    /* o came when m could not be opened any more */
    if (y_fault != 7 && o->closed && m->birth > o->closed) return 0;    /* m came when o was ending: a bit at that place is of another owner */
    if (y_fault == 1) return y_bit(o, m->place) || y_bit(m, o->place);
    return y_carrier(o, m) == m ? y_bit(m, o->place) : y_bit(o, m->place);
}
static void y_start(struct y *x, y_u32 room) { y_u32 i; x->kind = Y_MARK; x->pos = 0; x->place = Y_NONE; x->room = room; x->closed = 0; x->step = 0; x->dying = NULL; x->count = 0; for (i = 0; i <= room / 32; i++) x->map[i] = 0; }
static int y_owner(struct ytable *t, struct y *x, y_u32 room)
{
    int ok; y_start(x, room);
    Y_LOCK(t); ok = y_fault == 5 || y_fault == 9 || y_high(&t->loaded) <= room; if (ok) { x->birth = y_late ? 0 : ++t->births; x->kind = Y_OWNER; y_put(&t->waiting, x); t->wait++; } Y_DONE(); return ok;
}
static void y_place(struct ytable *t, struct y *before, y_u32 p) { struct y *o = t->waiting.next; y_out(o); t->wait--; o->place = o->pos = p; y_put(before, o); if (!o->birth) o->birth = ++t->births; }
/* 1: loaded. 0: more owners than there is room for; try again */
static int y_load(struct ytable *t, struct y *x, y_u32 room)
{
    struct y *n; int begun = 0, found;
    y_start(x, room); x->count = 1;
    for (;;) {                                      /* step 0: the waiting owners get places. step 1: x gets one */
        Y_LOCK(t);
        if (!begun) { n = t->owners.next; x->pos = 0; begun = 1; } else { n = x->next; y_out(x); }
        if (!x->step) {
            while (y_steps < Y_BATCH && t->wait) {
                y_steps++;
                if (n != &t->owners && (n->kind == Y_MARK || (y_fault == 6 ? n->pos == x->pos : n->pos <= x->pos))) { if (n->kind != Y_MARK && n->pos == x->pos) x->pos++; n = n->next; }
                else y_place(t, n, x->pos++); }
            if (t->wait) y_put(n, x); else { x->step = 1; x->pos = 0; y_put(t->loaded.next, x); }
        } else {
            for (found = 0; !found && y_steps < Y_BATCH; ) { if (n == &t->loaded || (n->kind != Y_MARK && (y_fault == 6 ? n->pos != x->pos : n->pos > x->pos))) found = 1; else { y_steps++; if (n->kind != Y_MARK && n->pos == x->pos) x->pos++; n = n->next; } }
            y_put(n, x);
            if (found && t->wait > Y_BATCH) { y_out(x); x->step = 0; begun = 0; }                   /* many came meanwhile: once more */
            else if (found) {
                while (t->wait && y_fault != 8) { y_steps++; y_place(t, &t->owners, y_high(&t->owners)); }      /* a few: behind the others */
                if (y_fault != 5 && y_high(&t->owners) > room) { y_out(x); Y_DONE(); return 0; }
                x->place = x->pos; x->birth = ++t->births; x->kind = Y_LOADED; Y_DONE(); return 1; } }
        Y_DONE(); Y_BETWEEN();
    }
}
/* The caller works in the name of o, and m can not be unloaded meanwhile. Allocates nothing; 0 must not happen */
static int y_open(struct ytable *t, struct y *o, struct y *m)
{
    struct y *c; y_u32 p; int ok = 1;
    Y_LOCK(t);
    if (!o->birth) o->birth = y_fault == 10 ? 1 : ++t->births;
    if (!y_holds(o, m)) { c = y_carrier(o, m); p = c == m ? o->place : m->place; if (p >= c->room) ok = 0; else { c->map[p / 32] |= (y_u32)1 << (p % 32); m->count++; o->count++; } }
    Y_DONE(); return ok;
}
/* Nobody works in the name of o any more. May be called again by somebody else, if the task that did it is gone. The caller frees o afterwards */
static void y_end(struct ytable *t, struct y *o, void (*gone)(struct y *))
{
    struct y *m, *h, *n, *c;
    for (;;) {
        if ((m = o->dying) && y_fault != 4) { o->dying = NULL; gone(m); }
        Y_LOCK(t);
        if (o->step == 3) { Y_DONE(); return; }
        if (!o->step) {
            if (o->place == Y_NONE) t->wait--; y_out(o); o->closed = ++t->births; o->kind = Y_MARK;
            if (!o->count) { o->step = 3; Y_DONE(); return; }
            o->step = 1; o->pos = 0; y_put(t->loaded.next, o); }
        h = o->step == 1 ? &t->loaded : &t->kept; n = o->step == 1 ? o->next : o->prev; y_out(o);
        for (m = NULL; n != h && y_steps < Y_BATCH && !m && o->count; n = o->step == 1 ? n->next : n->prev) {
            y_steps++; if (n->kind == Y_MARK) continue;
            if (o->step == 2 && n->closed < o->birth && y_fault != 2) { n = h; break; }
            o->pos = n->pos;
            if (y_holds(o, n)) { c = y_carrier(o, n); if (y_fault != 3) { y_u32 p = c == n ? o->place : n->place; c->map[p / 32] &= ~((y_u32)1 << (p % 32)); } o->count--; if (!--n->count) m = n; } }
        if (m) { y_out(m); o->dying = m; }
        if (!o->count || (n == h && o->step == 2)) o->step = 3;
        else if (n == h) { o->step = 2; o->pos = 0; y_put(&t->kept, o); }
        else y_put(o->step == 1 ? n : n->next, o);
        Y_DONE(); Y_BETWEEN();
        if (o->step == 3 && !o->dying) return;
    }
}
static void y_drop(struct ytable *t, struct y *m, int all, void (*gone)(struct y *))
{
    int last; Y_LOCK(t); y_out(m); if (m->kind == Y_LOADED) { m->kind = Y_KEPT; m->closed = ++t->births; m->count--; }
    last = all || !m->count; if (!last) y_put(&t->kept, m); Y_DONE(); if (last) gone(m);
}
