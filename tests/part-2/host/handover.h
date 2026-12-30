/* Original project material, MIT licence. A MODEL, not AROS code. The record of a name is handed on: the way J in its third form (younger3.h, unchanged)
 * for names in which several tasks work, one after the other or together. docs/handing-on-the-record.md
 * - Each task that works in a name has a place of its own in it (struct hand), made together with the task, with room for the record of the name.
 * - The places of one name form a ring. One of them has the record (rec). Who makes a thread links it into his own ring before it runs.
 * - Who leaves and has the record gives it to the next in the ring. If he is alone, this was the last use of the name: only then it ends.
 *   So nothing is counted, and nobody is asked about tasks of other names.
 * - The record is moved, not made anew: number of birth, place, bits, count and its position in the list. Nobody else sees a difference. */
struct hand { struct hand *next, *prev; int rec; y_u32 cap; struct y y; };      /* y last: its bits follow */
#define H_SIZE(bits) (sizeof(struct hand) + ((bits) / 32) * sizeof(y_u32))
static unsigned h_most, h_words; static long h_moves, h_short;
static struct hand *h_holder(struct hand *h) { struct hand *n = h; unsigned k = 1; while (!n->rec) { n = n->next; k++; if (n == h) return NULL; } if (k > h_most) h_most = k; return n; }
/* The first task of a new name. 0: too little room meanwhile, once more */
static int h_first(struct ytable *t, struct hand *h, y_u32 room) { h->next = h->prev = h; h->rec = 1; h->cap = room; return y_owner(t, &h->y, room); }
/* How much room a thread needs that is made for the name of by: what the record had at its birth. That never changes, so there is no second try */
static y_u32 h_need(struct ytable *t, struct hand *by) { y_u32 n; Y_LOCK(t); n = y_fault == 11 ? y_high(&t->loaded) : h_holder(by)->y.room; Y_UNLOCK(t); return n; }
/* by works in the name and goes on meanwhile. The new task does not run yet */
static void h_join(struct ytable *t, struct hand *by, struct hand *h, y_u32 room)
{
    y_start(&h->y, room); h->rec = 0; h->cap = room;
    Y_LOCK(t); h->next = by->next; h->prev = by; by->next->prev = h; by->next = h; Y_UNLOCK(t);
}
static void h_move(struct ytable *t, struct y *o, struct y *x, y_u32 cap)
{
    y_u32 i, words = o->room / 32 + 1, have = cap / 32 + 1;
    for (i = 0; i < words; i++) if (i < have) x->map[i] = y_fault == 13 ? 0 : o->map[i]; else if (o->map[i]) h_short++;
    if (cap < o->room) for (i = cap; i < (cap / 32 + 1) * 32 && i < o->room; i++) if (y_bit(o, i)) { h_short++; x->map[i / 32] &= ~((y_u32)1 << (i % 32)); }
    x->room = cap < o->room ? cap : o->room;
    x->birth = y_fault == 12 ? ++t->births : o->birth; x->closed = o->closed; x->pos = o->pos; x->place = y_fault == 15 && o->place != Y_NONE ? o->place + 1 : o->place;
    x->count = y_fault == 14 ? 0 : o->count; x->kind = o->kind; x->step = o->step; x->dying = o->dying; x->user = o->user;
    x->next = o->next; x->prev = o->prev; o->next->prev = x; o->prev->next = x;
    if (words > h_words) h_words = words;
    h_moves++;
}
static int h_open(struct ytable *t, struct hand *h, struct y *m)
{
    struct hand *r; int ok;
    if (y_fault == 17) { r = h_holder(h); if (r) { Y_BETWEEN(); return y_open(t, &r->y, m); } }    /* whose record it was a moment ago */
    Y_LOCK(t); r = h_holder(h); ok = r ? y_open(t, &r->y, m) : 0; Y_UNLOCK(t); return ok;
}
/* A task leaves the name, or somebody removes it. 1: it was the last; the libraries that nobody holds any more are given back. The caller frees h afterwards */
#ifndef H_LAST
#define H_LAST(h) do { } while (0)      /* for a referee: seen under the lock */
#define H_LEFT(h) do { } while (0)
#endif
static int h_leave(struct ytable *t, struct hand *h, void (*gone)(struct y *))
{
    struct hand *n;
    Y_LOCK(t);
    if (h->next == h) { H_LAST(h); Y_UNLOCK(t); y_end(t, &h->y, gone); return 1; }
    if (h->rec) { n = h->next; h_move(t, &h->y, &n->y, n->cap); n->rec = 1; h->rec = 0; }
    if (y_fault == 16) { Y_UNLOCK(t); Y_BETWEEN(); Y_LOCK(t); }     /* handed on, but still in the ring */
    h->next->prev = h->prev; h->prev->next = h->next; H_LEFT(h); Y_UNLOCK(t); return 0;
}
