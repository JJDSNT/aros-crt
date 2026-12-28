/* Rules of owners and contexts (rom/task/owner_core.c) with real threads. MIT licence.
   usage: owner_test CASE [THREADS ROUNDS SEED]      CASE: rules h1 h2 h3 */
#include <stdio.h>
#include <string.h>
#include <stdatomic.h>
#include <sched.h>
#include <unistd.h>
#include "owner_place.h"

__thread int locked;
static atomic_int errors;
static struct OwnerPlace place = { .lock = PTHREAD_MUTEX_INITIALIZER }, *P = &place;

void bad(const char *what, int line)
{
    if (atomic_fetch_add(&errors, 1) < 10) printf("  WRONG line %d: %s\n", line, what);
}
#define CHECK(x) do { if (!(x)) bad(#x, __LINE__); } while (0)

/* A library: its code is there until it is unloaded */
struct lib { ULONG users; atomic_int unloaded; };
struct base { struct OwnerClient c; atomic_int ended, gone; int how; struct lib *lib; int leave, told, left; };
static atomic_long made, freed, ends, foreign;
static struct lib forever;
static int slow; static atomic_int order;

static void discard(struct base *b) { atomic_fetch_add(&freed, 1); free(b); }

static void function(struct OwnerClient *c, ULONG phase, ULONG how)
{
    struct base *b = (struct base *)c;
    struct lib *lib = b->lib;
    int leave = b->leave && phase == OCP_END;

    if (locked) bad("called with the lock", __LINE__);
    CHECK(!atomic_load(&lib->unloaded));
    if (phase == OCP_END)
    {
        CHECK(atomic_fetch_add(&b->ended, 1) == 0);
        CHECK(!atomic_load(&b->gone));
        atomic_fetch_add(&ends, 1);
        if (how == OCH_FOREIGN) atomic_fetch_add(&foreign, 1);
        b->how = how; b->told = atomic_fetch_add(&order, 1);
        if (c->oc_Flags & OCF_ENDONLY) discard(b);
    }
    else if (phase == OCP_GONE)
    {
        CHECK(atomic_load(&b->ended) == 1);
        CHECK(atomic_fetch_add(&b->gone, 1) == 0); b->left = atomic_fetch_add(&order, 1);
    }
    else
    {
        CHECK(atomic_load(&b->gone) == 1);
        discard(b);
    }
    if (slow) usleep(slow);
    CHECK(!atomic_load(&lib->unloaded));        /* the last instructions */
    if (leave) pthread_exit(NULL);              /* removed in the middle of an end */
}

static struct base *new(struct lib *lib, APTR key, int flags)
{
    struct base *b = calloc(1, sizeof(*b));
    b->lib = lib; b->c.oc_Function = function; b->c.oc_Key = key; b->c.oc_Flags = flags;
    b->c.oc_Users = &lib->users;
    atomic_fetch_add(&made, 1);
    return b;
}
static struct base *enter(struct TaskOwner *o, struct lib *lib, APTR key, int flags)
{
    struct base *b = new(lib, key, flags);
    if (owner_Enter(P, o, &b->c)) return b;
    discard(b); return NULL;
}
static void release(struct base *b)
{
    if (!owner_Release(P, &b->c)) return;
    CHECK(b->c.oc_State == OCS_LEFT ? atomic_load(&b->gone) == 1 : !atomic_load(&b->ended));
    discard(b);
}
#define OWNER(ctx) ((struct TaskOwner *)(ctx)->tcn_Public.tcx_Owner)
static atomic_uint ids = 1;
static struct Task *task(void) { struct Task *t = calloc(1, sizeof(*t)); t->id = atomic_fetch_add(&ids, 1); return t; }
static void nothing_left(void)
{ CHECK(PLACE_TABLE(P)->ot_Clients.mlh_TailPred == (struct MinNode *)&PLACE_TABLE(P)->ot_Clients);
    CHECK(place.table.ot_Owners.mlh_Head->mln_Succ == NULL);
    CHECK(place.table.ot_Contexts.mlh_Head->mln_Succ == NULL);
    CHECK(place.blocks == 0);
    CHECK(made == freed);
    CHECK(forever.users == 0);
}

static void rules(void)
{
    struct Task *me = task(), *other = task();
    struct TaskContextNode *a, *b, *c;
    struct TaskOwner *o;
    struct base *x, *y;
    int i;

    /* O1 */
    a = owner_Begin(P, me, NULL, TOK_RUN); a->tcn_Public.tcx_CData[0] = 77;
    b = owner_Begin(P, me, NULL, TOK_RUN);
    CHECK(OWNER(a)->to_Number && OWNER(a)->to_Number != OWNER(b)->to_Number);
    CHECK(b->tcn_Public.tcx_CData[0] == 0 && b->tcn_Public.tcx_CData[1] == 0);
    owner_Leave(P, me, b, FALSE);
    CHECK(me->context == a && a->tcn_Public.tcx_CData[0] == 77);
    b = owner_Begin(P, me, NULL, TOK_RUN); c = owner_Begin(P, me, OWNER(b), 0);     /* left behind */
    x = enter(OWNER(c), &forever, &forever, 0);
    owner_Leave(P, me, a, FALSE);
    CHECK(me->context == NULL); release(x); nothing_left();
    CHECK(ends == 1);

    /* O2: removes itself; is removed */
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, NULL, 0); ends = foreign = 0;
    owner_LeaveAll(P, me); CHECK(ends == 1 && foreign == 0); release(x); nothing_left();
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, NULL, 0); ends = foreign = 0;
    b = owner_Begin(P, other, NULL, TOK_RUN); y = enter(OWNER(b), &forever, NULL, 0);
    owner_TaskGone(P, me, me->id + 1000); CHECK(ends == 0);       /* another task at that address */
    owner_TaskGone(P, me, me->id); me->context = NULL; CHECK(ends == 1 && foreign == 1);
    owner_LeaveAll(P, other); CHECK(ends == 2 && foreign == 1); release(x); release(y); nothing_left();

    /* O3, O4 */
    a = owner_Begin(P, me, NULL, TOK_RUN); o = OWNER(a); x = enter(o, &forever, NULL, 0);
    b = owner_Begin(P, other, o, 0); CHECK(b && OWNER(b) == o);
    owner_Leave(P, me, a, FALSE);
    CHECK(atomic_load(&x->ended) == 1 && !atomic_load(&x->gone));
    CHECK(enter(o, &forever, NULL, 0) == NULL);
    c = owner_Begin(P, me, o, 0); CHECK(c == NULL); if (c) owner_Leave(P, me, c, FALSE);
    i = freed; release(x); CHECK(freed == i);              /* closed before the last holder has gone */
    owner_Leave(P, other, b, FALSE); CHECK(freed == i + 1); nothing_left();

    /* O5: still open after the end; found and counted */
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, me, 0);
    y = (struct base *)owner_Find(P, OWNER(a), me, NULL); CHECK(x == y);
    CHECK(owner_Find(P, OWNER(a), me, me) == NULL && x->c.oc_Uses == 2);
    release(y); CHECK(atomic_load(&x->ended) == 0 && forever.users == 1);
    i = freed; owner_Leave(P, me, a, FALSE);
    CHECK(freed == i && atomic_load(&x->gone) == 1 && x->c.oc_Owner == NULL && forever.users == 0);
    CHECK(owner_Check(P, &x->c, me) == NULL);               /* there, but its second key is none */
    release(x); CHECK(freed == i + 1); nothing_left();
    /* F73: an address counts as long as the client is there, also after its owner; under its own key only */
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, me, 0); x->c.oc_Key2 = other;
    CHECK(owner_Check(P, &x->c, me) == other && owner_Check(P, &x->c, other) == NULL && owner_Check(P, NULL, me) == NULL);
    owner_Leave(P, me, a, FALSE); CHECK(owner_Check(P, &x->c, me) == other);
    y = x; release(x); CHECK(owner_Check(P, &y->c, me) == NULL);
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, me, 0); y = x; release(x);
    CHECK(owner_Check(P, &y->c, me) == NULL); owner_Leave(P, me, a, FALSE);
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, me, 0); b = owner_Begin(P, other, OWNER(a), 0); y = x;
    owner_Leave(P, me, a, FALSE); release(x); owner_Leave(P, other, b, FALSE); CHECK(owner_Check(P, &y->c, me) == NULL); nothing_left();
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, me, 0);
    ends = 0; release(x); owner_Leave(P, me, a, FALSE); CHECK(ends == 0); nothing_left();

    /* kept: nobody knows it, somebody does */
    a = owner_Begin(P, me, NULL, TOK_MODULE); CHECK(owner_Leave(P, me, a, TRUE) == NULL); nothing_left();
    a = owner_Begin(P, me, NULL, TOK_MODULE); x = enter(OWNER(a), &forever, NULL, 0); ends = 0;
    o = owner_Leave(P, me, a, TRUE); CHECK(o && ends == 0 && me->context == NULL);
    owner_End(P, o, OCH_OWN); owner_End(P, o, OCH_OWN); CHECK(ends == 1); owner_Drop(P, o); release(x); nothing_left();

    /* last entered, first told; a function that lasts as long as its program */
    a = owner_Begin(P, me, NULL, TOK_RUN); ends = 0;
    enter(OWNER(a), &forever, NULL, OCF_ENDONLY); x = enter(OWNER(a), &forever, NULL, 0);
    CHECK(forever.users == 1); owner_Leave(P, me, a, FALSE); CHECK(ends == 2); release(x); nothing_left();

    /* told and released last, whenever it was entered; may an end wait? */
    a = owner_Begin(P, me, NULL, TOK_RUN); x = enter(OWNER(a), &forever, NULL, OCF_LAST); y = enter(OWNER(a), &forever, NULL, 0); order = 0;
    CHECK(!owner_MayWait(P, OWNER(a))); release(enter(OWNER(a), &forever, NULL, 0));
    { struct base *z = enter(OWNER(a), &forever, NULL, OCF_MAYWAIT); CHECK(owner_MayWait(P, OWNER(a))); release(z); CHECK(!owner_MayWait(P, OWNER(a))); }
    owner_Leave(P, me, a, FALSE); CHECK(y->told < x->told && x->told < y->left && y->left < x->left); release(x); release(y); nothing_left();

    /* O6, O7 */
    for (i = 0; i < 10000; i++) { a = owner_Begin(P, me, NULL, TOK_RUN); owner_Leave(P, me, a, FALSE); }
    nothing_left();
    for (i = 1; i <= 2; i++) { place.fail = i; CHECK(owner_Begin(P, me, NULL, TOK_RUN) == NULL); place.fail = 0; CHECK(!me->context); nothing_left(); }
    free(me); free(other);
}

/* TOK_HELD: ends with its last hold, and only it does */
static struct TaskOwner *again; static int calls;
static void takes_again(struct OwnerClient *c, ULONG phase, ULONG how)
{   /* holds and lets go in the middle of its own end: twice, and that must not begin it again */
    int i; static struct OwnerClient late;
    calls++; CHECK(!locked);
    if (phase != OCP_END) return;
    CHECK(!owner_Enter(P, again, &late));       /* nobody new: he would not be told */
    for (i = 0; i < 2; i++) { owner_Hold(P, again); owner_End(P, again, OCH_OWN); owner_Drop(P, again); }
    owner_Release(P, c);
}
static void heard(struct OwnerClient *c, ULONG phase, ULONG how) { calls++; }
static void held_kind(void)
{
    struct Task *me = task(), *other = task(); struct TaskContextNode *a; struct TaskOwner *o; struct base *x; ULONG k;
    struct OwnerClient waits = { .oc_Function = heard, .oc_Flags = OCF_MAYWAIT }, r = { .oc_Function = takes_again }, e = { .oc_Function = heard, .oc_Flags = OCF_ENDONLY };

    /* holds keep it open; the last one ends it, once, in order; the client is told and released */
    a = owner_Begin(P, me, NULL, TOK_HELD); o = OWNER(a); x = enter(o, &forever, me, 0); ends = 0; CHECK(owner_Leave(P, me, a, TRUE) == o && !me->context);
    owner_Hold(P, o); owner_Hold(P, o); owner_Drop(P, o); owner_Drop(P, o); CHECK(ends == 0 && o->to_State == TOS_OPEN);
    CHECK(owner_Begin(P, other, o, 0) == NULL && !other->context);                  /* cannot be joined */
    CHECK(!owner_Enter(P, o, &waits) && !waits.oc_Owner && !owner_MayWait(P, o));   /* nobody that may wait */
    owner_Release(P, owner_Find(P, o, me, NULL)); owner_Drop(P, o); CHECK(ends == 1 && atomic_load(&x->gone) == 1); release(x); nothing_left();

    /* ended before its last hold goes: not again */
    a = owner_Begin(P, me, NULL, TOK_HELD); o = OWNER(a); x = enter(o, &forever, NULL, 0); ends = 0; owner_Leave(P, me, a, TRUE); owner_Hold(P, o);
    owner_End(P, o, OCH_OWN); CHECK(ends == 1); owner_Drop(P, o); CHECK(!atomic_load(&x->gone)); owner_Drop(P, o); CHECK(ends == 1 && atomic_load(&x->gone) == 1); release(x); nothing_left();

    /* its end holds it and lets go of it */
    a = owner_Begin(P, me, NULL, TOK_HELD); o = again = OWNER(a); CHECK(owner_Enter(P, o, &r)); owner_Leave(P, me, a, TRUE); calls = 0; owner_Drop(P, o); CHECK(calls == 3); nothing_left();

    /* the others: the last count tells nobody, whatever they are; they can be joined, and entered by who may wait */
    for (k = TOK_RUN; k <= TOK_TASK; k++) {
        a = owner_Begin(P, me, NULL, k); o = OWNER(a); CHECK(owner_Enter(P, o, &waits)); CHECK(owner_Release(P, &waits)); CHECK(owner_Enter(P, o, &e)); CHECK(owner_Leave(P, me, a, TRUE) == o);
        { struct TaskContextNode *j = owner_Begin(P, other, o, 0); CHECK(j != NULL); owner_Leave(P, other, j, FALSE); }
        owner_Hold(P, o); owner_Drop(P, o); CHECK(o->to_State == TOS_OPEN); calls = 0; owner_Drop(P, o); CHECK(calls == 0); nothing_left();
    }
    free(me); free(other);
}

/* H1: owners are published; other threads join them while their maker ends them */
static pthread_mutex_t shelf_lock = PTHREAD_MUTEX_INITIALIZER;
static struct TaskOwner *shelf[4];
static int rounds;
static struct TaskOwner *swap(int i, struct TaskOwner *o)
{
    struct TaskOwner *old;
    pthread_mutex_lock(&shelf_lock); old = shelf[i]; shelf[i] = o; pthread_mutex_unlock(&shelf_lock);
    return old;                                                 /* with its hold */
}
static void work(struct TaskOwner *o, unsigned *seed)
{
    struct base *mine[4] = { 0 }, *b;
    int i;
    for (i = 0; i < 4; i++)
    {
        APTR key = &shelf[rand_r(seed) % 4];
        b = (struct base *)owner_Find(P, o, key, NULL);
        if (!b) b = enter(o, &forever, key, 0);
        if (b) CHECK(!atomic_load(&b->gone));                   /* its contents, while we work for o */
        mine[i] = b;
        if (rand_r(seed) % 4 == 0) enter(o, &forever, NULL, OCF_ENDONLY);
        if (rand_r(seed) % 8 == 0) sched_yield();
    }
    for (i = 0; i < 4; i++)
        if (mine[i]) { CHECK(!atomic_load(&mine[i]->gone)); release(mine[i]); }
}
static void *h1_thread(void *arg)
{
    unsigned seed = (uintptr_t)arg;
    struct Task *me = task();
    int i;
    for (i = 0; i < rounds; i++)
    {
        if (rand_r(&seed) % 2)
        {
            struct TaskContextNode *ctx = owner_Begin(P, me, NULL, TOK_RUN);
            struct TaskOwner *o = OWNER(ctx), *old;
            struct base *late = rand_r(&seed) % 4 ? NULL : enter(o, &forever, NULL, 0);
            owner_Hold(P, o);
            if ((old = swap(rand_r(&seed) % 4, o))) owner_Drop(P, old);
            work(o, &seed);
            owner_Leave(P, me, ctx, FALSE);
            if (late) release(late);                            /* open beyond the end */
        }
        else
        {
            struct TaskOwner *o = swap(rand_r(&seed) % 4, NULL);
            struct TaskContextNode *ctx;
            if (!o) continue;
            if ((ctx = owner_Begin(P, me, o, 0))) { work(o, &seed); owner_Leave(P, me, ctx, FALSE); }
            if (rand_r(&seed) % 8 == 0) owner_End(P, o, OCH_OWN);
            owner_Drop(P, o);
        }
    }
    free(me); return NULL;
}
static void all(int n, void *(*f)(void *), unsigned seed)
{
    pthread_t t[64]; int i;
    for (i = 0; i < n; i++) pthread_create(&t[i], NULL, f, (void *)(uintptr_t)(seed + i));
    for (i = 0; i < n; i++) pthread_join(t[i], NULL);
}

/* H2: two ends at once; the ending thread goes away inside a client's function */
static struct TaskOwner *common;
static pthread_barrier_t barrier;
static void *h2_end(void *arg) { pthread_barrier_wait(&barrier); owner_End(P, common, OCH_OWN); owner_Drop(P, common); return NULL; }
static struct Task *victim;
static void h2(unsigned seed)
{
    int i, k; pthread_t t[2];
    for (i = 0; i < rounds; i++)
    {
        struct Task *me = task(); struct TaskContextNode *ctx = owner_Begin(P, me, NULL, TOK_RUN);
        common = OWNER(ctx); ends = 0;
        for (k = 0; k < 5; k++) enter(common, &forever, NULL, OCF_ENDONLY);
        owner_Hold(P, common); owner_Hold(P, common); pthread_barrier_init(&barrier, NULL, 2);
        for (k = 0; k < 2; k++) pthread_create(&t[k], NULL, h2_end, NULL);
        for (k = 0; k < 2; k++) pthread_join(t[k], NULL);
        CHECK(ends == 5); owner_Leave(P, me, ctx, FALSE); CHECK(ends == 5); free(me);
    }
    nothing_left();
}
/* the clients stay open, so that they are there at the end */
static void *h2_leaver(void *arg)
{
    struct TaskContextNode *ctx = owner_Begin(P, victim, NULL, TOK_RUN);
    struct base *b; int i, at = (uintptr_t)arg % 5;
    struct base **out = calloc(5, sizeof(*out));
    for (i = 0; i < 5; i++) { b = new(&forever, NULL, 0); b->leave = i == at; out[i] = b; owner_Enter(P, OWNER(ctx), &b->c); }
    common = (struct TaskOwner *)out;
    owner_Leave(P, victim, ctx, FALSE);
    bad("the end was not left", __LINE__); return NULL;
}
static void h2_removed(void)
{
    int i, k;
    for (i = 0; i < rounds; i++)
    {
        pthread_t t; struct base **b;
        victim = task(); ends = foreign = 0;
        pthread_create(&t, NULL, h2_leaver, (void *)(uintptr_t)i); pthread_join(t, NULL);
        owner_TaskGone(P, victim, victim->id);
        CHECK(ends == 5 && foreign == i % 5);           /* those before it in the order of calls: own */
        b = (struct base **)common;
        for (k = 0; k < 5; k++) { CHECK(atomic_load(&b[k]->ended) == 1 && atomic_load(&b[k]->gone) == 1); release(b[k]); }
        free(b); free(victim); nothing_left();
    }
}

/* H3: unloaded as soon as nobody needs its code */
static struct lib *loaded;
static void *h3_unload(void *arg)
{
    struct lib *lib = loaded; ULONG users;
    do { place_Lock(P); users = lib->users; if (!users) atomic_store(&lib->unloaded, 1); place_Unlock(P); } while (users);
    return NULL;
}
static void h3(void)
{
    int i; struct Task *me = task(); slow = 50;
    for (i = 0; i < rounds; i++)
    {
        pthread_t t; struct TaskContextNode *ctx = owner_Begin(P, me, NULL, TOK_RUN);
        struct base *b; loaded = calloc(1, sizeof(*loaded));
        b = enter(OWNER(ctx), loaded, NULL, 0); 
        pthread_create(&t, NULL, h3_unload, NULL);
        /* closed while the end runs: the owner releases it */
        if (i % 2) { owner_Hold(P, OWNER(ctx)); common = OWNER(ctx); owner_Leave(P, me, ctx, FALSE); release(b); owner_Drop(P, common); }
        else { owner_Leave(P, me, ctx, FALSE); pthread_join(t, NULL); release(b); }
        if (i % 2) pthread_join(t, NULL);
        free(loaded);
    }
    slow = 0; free(me); nothing_left();
}

/* h4: step 4 of part 2. Each opener holds what a library handed out; it ends when the last one goes (end 0),
   or before, because no block is left (end 1). The records are those of rom/lddemon/lddemon.c. */
struct note; struct holder { struct OwnerClient c; struct TaskOwner *handed; struct note *note; int has_let_go; };
struct note { struct OwnerClient c; struct holder *holder; };
static atomic_int told, held, notes;
/* Each of the two is released once: the holder by the end of what was handed out, or by itself if it has taken the
   note out; the note by the holder, whichever way that goes. The note lasts as long as the holder's count. */
static void let_go(struct holder *h)
{
    struct TaskOwner *handed = h->handed; struct note *n = h->note;
    h->has_let_go = 1;
    if (n && owner_Release(P, &n->c)) { atomic_fetch_sub(&notes, 1); free(n); owner_Release(P, &h->c); }
    owner_Drop(P, handed);
}
static void holder_out(struct holder *h) { if (!h->has_let_go) let_go(h); atomic_fetch_sub(&held, 1); free(h); }
static void holder_ends(struct OwnerClient *c, ULONG phase, ULONG how)
{ struct holder *h = (struct holder *)c; if (phase == OCP_GONE) let_go(h); else if (phase == OCP_FREE) { atomic_fetch_sub(&held, 1); free(h); } }
static void note_ends(struct OwnerClient *c, ULONG phase, ULONG how)
{ struct note *n = (struct note *)c; if (phase == OCP_END) { if (owner_Release(P, &n->holder->c)) holder_out(n->holder); } else if (phase == OCP_FREE) { atomic_fetch_sub(&notes, 1); free(n); } }
static void sign(struct OwnerClient *c, ULONG phase, ULONG how) { if (phase == OCP_END) { atomic_fetch_add(&told, 1); owner_Release(P, c); } else if (phase == OCP_FREE) free(c); }
static void *h4_opener(void *arg)
{
    struct TaskOwner *handed = arg; struct Task *me = task(); struct TaskContextNode *ctx = owner_Begin(P, me, NULL, TOK_RUN); int i;
    for (i = 0; i < 2; i++) {                                       /* opens it twice */
        struct OwnerClient *known = owner_Find(P, OWNER(ctx), handed, &held);
        if (known) { if (owner_Release(P, known)) holder_out((struct holder *)known); continue; }
        struct holder *h = calloc(1, sizeof(*h)); struct note *n = calloc(1, sizeof(*n));
        h->c.oc_Key = h->handed = handed; h->c.oc_Key2 = &held; h->c.oc_Function = holder_ends; n->c.oc_Function = note_ends; n->holder = h; h->note = n;
        owner_Hold(P, handed); atomic_fetch_add(&held, 1); atomic_fetch_add(&notes, 1); CHECK(owner_Enter(P, OWNER(ctx), &h->c));
        if (!owner_Enter(P, handed, &n->c)) { h->note = NULL; atomic_fetch_sub(&notes, 1); free(n); if (owner_Release(P, &h->c)) holder_out(h); }
    }
    pthread_barrier_wait(&barrier);
    owner_Leave(P, me, ctx, FALSE); owner_Drop(P, handed); free(me); return NULL;     /* the drop: the library was open until here */
}
static void h4(void)
{
    int i, k; struct Task *me = task();
    for (i = 0; i < rounds; i++) {
        pthread_t t[4]; struct TaskContextNode *ctx = owner_Begin(P, me, NULL, TOK_HELD); struct TaskOwner *handed = OWNER(ctx); struct OwnerClient *c = calloc(1, sizeof(*c));
        c->oc_Function = sign; atomic_store(&told, 0); CHECK(owner_Enter(P, handed, c)); CHECK(owner_Leave(P, me, ctx, TRUE) == handed);
        for (k = 0; k < 4; k++) owner_Hold(P, handed);
        pthread_barrier_init(&barrier, NULL, 5);
        for (k = 0; k < 4; k++) pthread_create(&t[k], NULL, h4_opener, handed);
        if (i % 4 == 3) { owner_End(P, handed, OCH_OWN); CHECK(told == 1); }          /* while they are opening it */
        pthread_barrier_wait(&barrier);
        if (i % 4 == 1) { owner_End(P, handed, OCH_OWN); CHECK(told == 1); }          /* while they are ending */
        if (i % 4 != 2) owner_Drop(P, handed);
        for (k = 0; k < 4; k++) pthread_join(t[k], NULL);
        if (i % 4 == 2) { CHECK(told == 0); CHECK(held == 0); CHECK(notes == 0); owner_Drop(P, handed); }     /* the library stays, and nothing of them */
        pthread_barrier_destroy(&barrier); CHECK(told == 1); CHECK(held == 0); CHECK(notes == 0);
    }
    free(me); nothing_left();
}

int main(int argc, char **argv)
{
    int n = argc > 2 ? atoi(argv[2]) : 8, i; unsigned seed = argc > 4 ? atoi(argv[4]) : 1;
    rounds = argc > 3 ? atoi(argv[3]) : 1000;
    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc < 2) return 2;
    owner_Init(&place.table);
    if (!strcmp(argv[1], "rules")) rules();
    else if (!strcmp(argv[1], "h1"))
    {
        all(n, h1_thread, seed);
        for (i = 0; i < 4; i++) if (shelf[i]) owner_Drop(P, shelf[i]);
        nothing_left();
        printf("  %ld clients, %ld ends told\n", (long)made, (long)ends);
    }
    else if (!strcmp(argv[1], "h2")) { h2(seed); h2_removed(); }
    else if (!strcmp(argv[1], "h3")) h3();
    else if (!strcmp(argv[1], "held")) held_kind();
    else if (!strcmp(argv[1], "h4")) h4();
    else return 2;
    printf("%s: %s\n", argv[1], errors ? "WRONG" : "right");
    return errors != 0;
}
