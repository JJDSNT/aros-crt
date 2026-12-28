/* Original project material, MIT licence. Step 5 of part 2, F91: who may hold what a library handed out? A model on the build machine, no AROS code.
 * Words: an owner (a run, a task) opens a memory (what one loaded library hands out). The memory has to stay until it is unloaded AND each owner that
 * opened it has ended, or until its last block is freed; and not a step longer (H1 to H3, H4 c and d, H8 strict).
 * It counts blocks and holders, no bytes: H4 a and b, H9 are not judged here.
 *   holders bound            how much has to be remembered: every two histories of m owners and n memories are told apart by what is right later
 *   holders rules SEED STEPS each way against an exact referee: lost, kept too long, never back, refused
 *   holders wrong SEED STEPS the way "younger" with faults put in: the referee has to find each
 *   holders race SECONDS [FAULT] "younger" with 8 threads (build with -fsanitize=thread too)
 *   holders cost             "younger": time and room
 * "younger": owner and memory each have a birth number and a place (the lowest that is free among its kind). Whether o opened m is one bit, and it lies
 * with the YOUNGER of the two, which got room for all older ones when it was made. So opening allocates nothing, and there is no highest number. */
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* ---- "younger": a lock, two lists sorted by place, no allocation when opening or ending ---- */
struct thing { struct thing *next, *prev; uint64_t birth; unsigned place, room; long count; unsigned char *map; void *user; };
struct table { struct thing owner, mem; uint64_t births; pthread_mutex_t lock; };
static int fault;                                       /* for "wrong" */
static unsigned most_locked;                            /* memories looked at in one hold of the lock */
#define BATCH 16
static void table_init(struct table *t) { memset(t, 0, sizeof *t); t->owner.next = t->owner.prev = &t->owner; t->mem.next = t->mem.prev = &t->mem; pthread_mutex_init(&t->lock, NULL); }
static unsigned highest(struct thing *head) { return head->prev == head ? 0 : head->prev->place + 1; }
/* First half, under the lock: number, place, and how much room. *here is on the caller's stack until the memory is there, so nobody has to try again */
static void reserve(struct table *t, struct thing *list, struct thing *others, struct thing *here)
{
    struct thing *n; unsigned p = 0;
    memset(here, 0, sizeof *here);
    pthread_mutex_lock(&t->lock);
    for (n = list->next; n != list && n->place == p; n = n->next) p++;
    here->birth = ++t->births; here->place = p; here->room = highest(others);
    here->next = n; here->prev = n->prev; n->prev->next = here; n->prev = here;
    pthread_mutex_unlock(&t->lock);
}
static void take_out(struct thing *x) { x->prev->next = x->next; x->next->prev = x->prev; }
static struct thing *born(struct table *t, struct thing *list, struct thing *others, void *user)
{
    struct thing here, *x; reserve(t, list, others, &here);
    x = calloc(1, sizeof *x + here.room / 8 + 1);
    pthread_mutex_lock(&t->lock);
    if (!x) take_out(&here); else { *x = here; x->map = (unsigned char *)(x + 1); x->user = user; x->count = 1; x->prev->next = x; x->next->prev = x; }
    pthread_mutex_unlock(&t->lock); return x;
}
static int bit(struct thing *c, unsigned p) { return p < c->room && (c->map[p / 8] >> (p % 8) & 1); }
static int holds(struct thing *o, struct thing *m)
{
    if (fault == 1) return bit(m, o->place) || bit(o, m->place);        /* does not ask who is younger */
    return m->birth > o->birth ? bit(m, o->place) : bit(o, m->place);
}
static int opens(struct table *t, struct thing *o, struct thing *m)     /* 0: no room, must not happen */
{
    struct thing *c, *x; int ok = 1;
    pthread_mutex_lock(&t->lock);
    if (!holds(o, m)) {
        c = m->birth > o->birth ? m : o; x = c == m ? o : m; if (fault == 2) c = m, x = o;      /* always with the memory */
        if (x->place >= c->room) ok = 0; else { c->map[x->place / 8] |= 1 << (x->place % 8); m->count++; } }
    pthread_mutex_unlock(&t->lock); return ok;
}
static void owner_ends(struct table *t, struct thing *o, void (*gone)(struct thing *))
{
    struct thing *m, *next, *dead = NULL; unsigned from = 0, steps, looked; int more = 1;
    if (fault == 3) { pthread_mutex_lock(&t->lock); take_out(o); pthread_mutex_unlock(&t->lock); }      /* the place is free before the bits were looked at */
    while (more) {
        pthread_mutex_lock(&t->lock); steps = looked = 0; more = 0;
        for (m = t->mem.next; m != &t->mem && m->place < from; m = m->next) steps++;
        for (; m != &t->mem; m = next) { next = m->next; if (looked++ == BATCH) { more = 1; break; } from = m->place + 1; steps++;
            if (m->map && holds(o, m) && !(fault == 4 && m->birth > o->birth) && !--m->count) { take_out(m); m->next = dead; dead = m; } }
        if (!more && fault != 3) take_out(o);
        if (steps > most_locked) most_locked = steps;
        pthread_mutex_unlock(&t->lock); }
    while (dead) { m = dead; dead = m->next; gone(m); }
    free(o);
}
static void mem_drop(struct table *t, struct thing *m, int all, void (*gone)(struct thing *))    /* unloaded; all: no block is left */
{ int last; pthread_mutex_lock(&t->lock); last = all || !--m->count; if (last) take_out(m); pthread_mutex_unlock(&t->lock); if (last) gone(m); }

/* ---- the referee and the other ways ---- */
#define MO 300
#define MM 60
enum { RECORD, REFUSE, MARK, ALL, PLACES, SHARED, YOUNGER, WAYS };
static const char *const way_name[WAYS] = { "record, else nobody ends it (step 4)", "A refuse the opening", "D mark in the owner", "G all that live at the unloading", "H 64 places, else refuse", "I 64 places, others share", "J the younger carries the bit" };
static struct { int alive, marked, place; struct thing *t; } own[MO];
static struct { int there, loaded, unknown; char real[MO], set[MO]; struct thing *t; } mem[MM];
static struct table T; static int released[MM];
static void model_gone(struct thing *m) { released[(intptr_t)m->user] = 1; free(m); }
static int rnd(int n) { return rand() % n; }
static int real_holders(int m) { int o; for (o = 0; o < MO; o++) if (own[o].alive && mem[m].real[o]) return 1; return 0; }
static int way_holders(int w, int m) { int o; if (w == RECORD && mem[m].unknown) return 1; for (o = 0; o < MO; o++) if (own[o].alive && (mem[m].set[o] || (w == MARK && mem[m].unknown && own[o].marked))) return 1; return 0; }
struct result { long opened, refused, lost, held, held_steps, left, badplace; };
static void unload(int w, int m)
{ int o; mem[m].loaded = 0; if (w == YOUNGER) mem_drop(&T, mem[m].t, 0, model_gone); if (w == ALL || (w == SHARED && mem[m].unknown)) for (o = 0; o < MO; o++) if (own[o].alive && (w == ALL || own[o].place < 0)) mem[m].set[o] = 1; }
static struct result play(int w, unsigned seed, int steps, int owners, int nomem, int longlived)
{
    struct result r; int s, o, m, i, kept[MM]; memset(&r, 0, sizeof r); memset(own, 0, sizeof own); memset(mem, 0, sizeof mem); memset(kept, 0, sizeof kept); srand(seed); table_init(&T);
    for (s = 0; s <= steps; s++) {
        if (s == steps) {                                /* all is unloaded, all end */
            for (m = 0; m < MM; m++) if (mem[m].there && mem[m].loaded) unload(w, m);
            for (o = 0; o < MO; o++) if (own[o].alive) { if (w == YOUNGER) owner_ends(&T, own[o].t, model_gone); own[o].alive = 0; } }
        else switch (rnd(8)) {
        case 0: case 1: o = rnd(owners); if (own[o].alive) break;                                                   /* an owner is born */
            memset(&own[o], 0, sizeof own[o]); for (m = 0; m < MM; m++) mem[m].real[o] = mem[m].set[o] = 0; own[o].place = -1;
            if (w == YOUNGER) own[o].t = born(&T, &T.owner, &T.mem, NULL);
            if (w == PLACES || w == SHARED) { int p, k; for (p = 0; p < 64; p++) { for (k = 0; k < MO && !(own[k].alive && own[k].place == p); k++); if (k == MO) { own[o].place = p; break; } } }
            own[o].alive = 1; break;
        case 2: o = rnd(owners); if (!own[o].alive || (longlived && o < 3)) break; if (w == YOUNGER) owner_ends(&T, own[o].t, model_gone); own[o].alive = 0; break;
        case 3: m = rnd(MM); if (mem[m].there) break; memset(&mem[m], 0, sizeof mem[m]); mem[m].there = mem[m].loaded = 1; kept[m] = released[m] = 0; if (w == YOUNGER) mem[m].t = born(&T, &T.mem, &T.owner, (void *)(intptr_t)m); break;
        case 4: m = rnd(MM); if (mem[m].there && mem[m].loaded) unload(w, m); break;
        case 5: if (rnd(4)) break; m = rnd(MM); if (!mem[m].there || mem[m].loaded) break; if (w == YOUNGER) mem_drop(&T, mem[m].t, 1, model_gone); mem[m].there = 0; break;     /* its last block is freed */
        default: o = rnd(owners); m = rnd(MM); if (longlived && !rnd(20)) o = rnd(3); if (!own[o].alive || !mem[m].there || !mem[m].loaded) break;
            i = rnd(100) < nomem;                       /* no memory at this opening */
            if ((w == REFUSE && i && !mem[m].set[o]) || (w == PLACES && own[o].place < 0)) { r.refused++; break; }
            r.opened++; mem[m].real[o] = 1;
            if (w == YOUNGER) { if (!opens(&T, own[o].t, mem[m].t)) r.badplace++; }
            else if (w == RECORD || w == MARK) { if (i && !mem[m].set[o]) { mem[m].unknown = 1; own[o].marked = 1; } else mem[m].set[o] = 1; }
            else if (w == SHARED && own[o].place < 0) mem[m].unknown = 1; else if (w != ALL) mem[m].set[o] = 1; }
        for (m = 0; m < MM; m++) if (mem[m].there) {
            int real = mem[m].loaded || real_holders(m), there = w == YOUNGER ? !released[m] : mem[m].loaded || way_holders(w, m);
            if (real && !there) { r.lost++; mem[m].there = 0; }
            else if (!there) mem[m].there = 0;
            else if (!real) { if (!kept[m]) { kept[m] = 1; r.held++; } r.held_steps++; if (s == steps) r.left++; } } }
    return r;
}
static void show(const char *n, struct result r) { printf("   %-40s opened %6ld refused %5ld | LOST %5ld | kept too long %5ld, never back %4ld | no room %ld\n", n, r.opened, r.refused, r.lost, r.held, r.left, r.badplace); }
static void add(struct result *a, struct result b) { long *x = (long *)a, *y = (long *)&b; int i; for (i = 0; i < (int)(sizeof *a / sizeof(long)); i++) x[i] += y[i]; }
/* What has to be there if all memories are unloaded and all owners but one have ended: one bit for each memory */
static int outcome(int history, int n, int survivor) { int l, there = 0; for (l = 0; l < n; l++) if (history >> (survivor * n + l) & 1) there |= 1 << l; return there; }
static int bound(void)
{
    int m, n, a, b, o; for (m = 1; m <= 4; m++) for (n = 1; n <= 3; n++) { int all = 1 << (m * n); long same = 0; for (a = 0; a < all; a++) for (b = a + 1; b < all; b++) { for (o = 0; o < m && outcome(a, n, o) == outcome(b, n, o); o++); same += o == m; }
        printf("   %d owners, %d memories: %4d histories, %ld pairs for which the same is right in every future: %d bits needed\n", m, n, all, same, m * n); } return 0;
}
/* ---- race ---- */
#define CELLS 4000000
struct cell { atomic_int alive; }; static struct cell *cells; static atomic_int stop, early, twice, noroom, ncell; static atomic_long gones, bornm, opensn, ended;
static struct { pthread_mutex_t l; struct thing *m; int c; } shelf[40];
static void race_gone(struct thing *m) { if (!atomic_exchange(&((struct cell *)m->user)->alive, 0)) twice++; gones++; free(m); }
static void *racer(void *arg)
{
    unsigned s = (unsigned)(uintptr_t)arg; int i, k, n, long_one = s <= 2;
    while (!stop) { struct thing *o = born(&T, &T.owner, &T.mem, NULL); struct cell *mine[64]; n = 0;
        for (i = 0; i < (long_one ? 400 : 1 + (int)(rand_r(&s) % 12)); i++) { k = rand_r(&s) % 40; pthread_mutex_lock(&shelf[k].l);      /* stands for lddemon's semaphore: opening and unloading exclude each other */
            if (!shelf[k].m) { int c = ncell++; if (c >= CELLS) { stop = 1; pthread_mutex_unlock(&shelf[k].l); break; } cells[c].alive = 1; shelf[k].c = c; shelf[k].m = born(&T, &T.mem, &T.owner, &cells[c]); bornm++; }
            else if (rand_r(&s) % 3 == 0) { struct thing *m = shelf[k].m; shelf[k].m = NULL; mem_drop(&T, m, 0, race_gone); }
            else if (n < 64) { if (!opens(&T, o, shelf[k].m)) noroom++; mine[n++] = &cells[shelf[k].c]; opensn++; }
            pthread_mutex_unlock(&shelf[k].l); }
        for (i = 0; i < n; i++) if (!mine[i]->alive) early++;
        owner_ends(&T, o, race_gone); ended++; }
    return NULL;
}
static int race(int seconds)
{
    pthread_t th[8]; int i; long left = 0; cells = calloc(CELLS, sizeof *cells); table_init(&T); for (i = 0; i < 40; i++) pthread_mutex_init(&shelf[i].l, NULL);
    for (i = 0; i < 8; i++) pthread_create(&th[i], NULL, racer, (void *)(uintptr_t)(i + 1)); sleep(seconds); stop = 1; for (i = 0; i < 8; i++) pthread_join(th[i], NULL);
    for (i = 0; i < 40; i++) if (shelf[i].m) mem_drop(&T, shelf[i].m, 0, race_gone); for (i = 0; i < CELLS; i++) left += cells[i].alive;
    printf("   %ld owners, %ld memories, %ld openings: gone too early %d, twice %d, no room %d, never back %ld; lists %s; at most %u memories in one hold of the lock\n", (long)ended, (long)bornm, (long)opensn, early, twice, noroom, left, T.mem.next == &T.mem && T.owner.next == &T.owner ? "empty" : "NOT EMPTY", most_locked);
    return early || twice || noroom || left;
}
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
static void cost_gone(struct thing *m) { free(m); }
static int cost(void)
{
    static const int nm[] = { 0, 1, 10, 50, 200 }; int k, i, j, w;
    for (k = 0; k < 5; k++) { struct thing *m[200], *o; double a, b, best = 1e18, bo = 1e18; table_init(&T); for (i = 0; i < 40; i++) born(&T, &T.owner, &T.mem, NULL); for (i = 0; i < nm[k]; i++) m[i] = born(&T, &T.mem, &T.owner, NULL);
        for (w = 0; w < 200; w++) { a = now(); for (j = 0; j < 200; j++) owner_ends(&T, born(&T, &T.owner, &T.mem, NULL), cost_gone); b = (now() - a) / 200; if (b < best) best = b;
            if (nm[k]) { o = born(&T, &T.owner, &T.mem, NULL); a = now(); for (j = 0; j < nm[k]; j++) opens(&T, o, m[j]); b = (now() - a) / nm[k]; if (b < bo) bo = b; owner_ends(&T, o, cost_gone); } }
        printf("   40 owners, %3d memories: an owner made and ended %5.0f ns, an opening %3.0f ns; bits: %2d bytes in the new owner, 6 in a new memory\n", nm[k], best, nm[k] ? bo : 0, nm[k] / 8 + 1); } return 0;
}
int main(int c, char **v)
{
    int w, i, k, bad = 0, steps = c > 3 ? atoi(v[3]) : 4000; unsigned seed = c > 2 ? atoi(v[2]) : 1; struct result r; if (c < 2) return 2;
    if (!strcmp(v[1], "bound")) return bound();
    if (!strcmp(v[1], "race")) { if (c > 3) fault = atoi(v[3]); return race(c > 2 ? atoi(v[2]) : 5); }
    if (!strcmp(v[1], "cost")) return cost();
    if (!strcmp(v[1], "rules")) { static const struct { const char *n; int owners, nomem, ll; } sc[] = { { "memory is there", 40, 0, 0 }, { "one opening in ten without", 40, 10, 0 }, { "none has any", 40, 100, 0 }, { "one in ten, three owners live to the end", 40, 10, 1 }, { "more owners than 64 places", 300, 10, 0 } };
        for (i = 0; i < 5; i++) { printf("%s\n", sc[i].n); for (w = 0; w < WAYS; w++) { memset(&r, 0, sizeof r); for (k = 0; k < 10; k++) add(&r, play(w, seed + k, steps, sc[i].owners, sc[i].nomem, sc[i].ll)); show(way_name[w], r); if (w == YOUNGER) bad += r.lost || r.held || r.refused || r.badplace; } }
        printf("J: %s\n", bad ? "NOT exact" : "exact in all"); return bad; }
    if (!strcmp(v[1], "wrong")) { static const char *const fn[] = { "none", "1 not asked who is younger", "2 always with the memory", "3 place given back too early", "4 bits of younger memories forgotten" };
        for (fault = 0; fault < 5; fault++) { memset(&r, 0, sizeof r); for (k = 0; k < 10; k++) add(&r, play(YOUNGER, seed + k, steps, 60, 0, 1)); show(fn[fault], r); } return 0; }
    return 2;
}
