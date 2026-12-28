/* Original project material, MIT licence. Step 5 of part 2: the way J in its second form, younger.h, or with -DTHIRD in its third,
 * younger3.h, against an exact referee. No AROS.
 *   younger rules SEED STEPS   random lives; every end is broken off at random between two holds of the lock and finished by "somebody else"
 *   younger wrong SEED STEPS   faults put in, the referee has to find each       younger race SECONDS [FAULT]   8 threads
 *   younger space              bits set aside against pairs that can still be opened: random, and the worst cases
 * -DPLAIN: the same rule with plain entries, plain.h; "space" shows nothing there
 * -DENTRY: entry.h, where an opening brings its own entry or is refused; POOR=n in the environment: n of 100 are
 *   younger cost               time on this machine */
#include <pthread.h>
#include <setjmp.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
typedef uint32_t y_u32; typedef uint64_t y_u64;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; static jmp_buf broken; static int may_break; static long breaks;
#define Y_LOCK(t) pthread_mutex_lock(&lock)
#define Y_UNLOCK(t) pthread_mutex_unlock(&lock)
#define Y_BETWEEN() do { if (may_break && rand() % 100 < may_break) { breaks++; longjmp(broken, 1); } } while (0)
#ifdef ENTRY
#define PLAIN
#include "entry.h"
#define y_end(t, o, gone, mark) y_end(t, o, gone)
#elif defined PLAIN
#include "plain.h"
#define y_end(t, o, gone, mark) y_end(t, o, gone)
#elif defined THIRD
#include "younger3.h"
#define y_enter(t, x, kind, room) ((kind) == Y_OWNER ? y_owner(t, x, room) : y_load(t, x, room))
#define y_end(t, o, gone, mark) y_end(t, o, gone)
#else
#include "younger.h"
#endif
#ifdef ENTRY
#define REFUSES 1     /* an opening that is refused makes nobody a holder */
#else
#define REFUSES 0
#endif
static atomic_long again;
#ifdef PLAIN
#define y_extra(b) ((b) * sizeof(struct pair))
struct own { char mark; struct y y; };
#else
#define y_extra(b) ((b) / 8)
struct own { struct y mark; struct y y; };
#endif
      /* the mark of its end lies beside it, not on a stack */
static struct own *owner_born(struct ytable *t) { struct own *o; for (;;) { y_u32 b = Y_BITS(y_need(t, Y_OWNER)); o = malloc(sizeof *o + y_extra(b)); if (y_enter(t, &o->y, Y_OWNER, b)) return o; free(o); again++; } }
static struct y *mem_born(struct ytable *t, void *user) { struct y *m; for (;;) { y_u32 b = Y_BITS(y_need(t, Y_LOADED)); m = malloc(Y_SIZE(b)); m->user = user; if (y_enter(t, m, Y_LOADED, b)) return m; free(m); again++; } }
static void owner_end(struct ytable *t, struct own *o, void (*gone)(struct y *)) { setjmp(broken); y_end(t, &o->y, gone, &o->mark); free(o); }

#define MO 300
#define MM 200
static struct { struct own *o; } own[MO]; static struct { struct y *y; int there, loaded; char real[MO]; } mem[MM]; static int released[MM]; static struct ytable T;
static void model_gone(struct y *m) { released[(intptr_t)m->user]++; free(m); }
static int rnd(int n) { return rand() % n; }
static int wanted(int m) { int o; if (mem[m].loaded) return 1; for (o = 0; o < MO; o++) if (own[o].o && mem[m].real[o]) return 1; return 0; }
struct result { long opened, lost, kept, left, noroom, twice; };
static struct result play(unsigned seed, int steps, int owners, int mems, int longlived, int breaking)
{
    struct result r = { 0 }; int s, o, m; memset(own, 0, sizeof own); memset(mem, 0, sizeof mem); memset(released, 0, sizeof released); srand(seed); y_table(&T); may_break = breaking;
    for (s = 0; s <= steps; s++) {
        if (s == steps) { for (m = 0; m < MM; m++) if (mem[m].there && mem[m].loaded) { mem[m].loaded = 0; y_drop(&T, mem[m].y, 0, model_gone); } for (o = 0; o < MO; o++) if (own[o].o) { owner_end(&T, own[o].o, model_gone); own[o].o = NULL; } }
        else switch (rnd(8)) {
        case 0: case 1: o = rnd(owners); if (own[o].o) break; for (m = 0; m < MM; m++) mem[m].real[o] = 0; { int b = may_break; may_break = 0; own[o].o = owner_born(&T); may_break = b; } break;
        case 2: o = rnd(owners); if (!own[o].o || (longlived && o < 3)) break; owner_end(&T, own[o].o, model_gone); own[o].o = NULL; break;
        case 3: m = rnd(mems); if (mem[m].there) break; memset(&mem[m], 0, sizeof mem[m]); mem[m].there = mem[m].loaded = 1; released[m] = 0; { int b = may_break; may_break = 0; mem[m].y = mem_born(&T, (void *)(intptr_t)m); may_break = b; } break;
        case 4: m = rnd(mems); if (!mem[m].there || !mem[m].loaded) break; mem[m].loaded = 0; y_drop(&T, mem[m].y, 0, model_gone); break;
        case 5: if (rnd(4)) break; m = rnd(mems); if (!mem[m].there || mem[m].loaded) break; y_drop(&T, mem[m].y, 1, model_gone); mem[m].there = 0; break;
        default: o = rnd(owners); m = rnd(mems); if (longlived && !rnd(20)) o = rnd(3); if (!own[o].o || !mem[m].there || !mem[m].loaded) break; r.opened++; { char before = mem[m].real[o]; mem[m].real[o] = 1; if (!y_open(&T, &own[o].o->y, mem[m].y)) { r.noroom++; if (REFUSES) mem[m].real[o] = before; } } }
        for (m = 0; m < MM; m++) if (mem[m].there) { int w = wanted(m); if (released[m] > 1) r.twice++; if (w && released[m]) { r.lost++; mem[m].there = 0; } else if (released[m]) mem[m].there = 0; else if (!w) { r.kept++; if (s == steps) r.left++; mem[m].there = s == steps; } } }
    may_break = 0; return r;
}
static void add(struct result *a, struct result b) { long *x = (long *)a, *y = (long *)&b; int i; for (i = 0; i < (int)(sizeof *a / sizeof(long)); i++) x[i] += y[i]; }
static int show(const char *n, struct result r) { printf("   %-44s opened %7ld | LOST %4ld | kept too long %4ld, at the end %3ld | no room %3ld | twice %ld | broken off %ld\n", n, r.opened, r.lost, r.kept, r.left, r.noroom, r.twice, breaks); breaks = 0; fflush(stdout); return r.lost || r.kept || (r.noroom && !REFUSES) || r.twice; }

/* ---- threads ---- */
#define CELLS 4000000
static struct cell { atomic_int alive; } *cells; static atomic_int stop, early, twice, noroom, ncell; static atomic_long opensn, ended, bornm;
static struct { pthread_mutex_t l; struct y *m; int c; } shelf[40];
static void race_gone(struct y *m) { if (!atomic_exchange(&((struct cell *)m->user)->alive, 0)) twice++; free(m); }
static void *racer(void *arg)
{
    unsigned s = (unsigned)(uintptr_t)arg; int i, k, n, slow = s <= 2;
    while (!stop) { struct own *o = owner_born(&T); struct cell *mine[64]; n = 0;
        for (i = 0; i < (slow ? 400 : 1 + (int)(rand_r(&s) % 12)); i++) { k = rand_r(&s) % 40; pthread_mutex_lock(&shelf[k].l);       /* opening and unloading of one library exclude each other */
            if (!shelf[k].m) { int c = ncell++; if (c >= CELLS) { stop = 1; pthread_mutex_unlock(&shelf[k].l); break; } cells[c].alive = 1; shelf[k].c = c; shelf[k].m = mem_born(&T, &cells[c]); bornm++; }
            else if (rand_r(&s) % 3 == 0) { struct y *m = shelf[k].m; shelf[k].m = NULL; y_drop(&T, m, 0, race_gone); }
            else if (n < 64) { int ok = y_open(&T, &o->y, shelf[k].m); if (!ok) noroom++; if (ok || !REFUSES) mine[n++] = &cells[shelf[k].c]; opensn++; }
            pthread_mutex_unlock(&shelf[k].l); }
        for (i = 0; i < n; i++) if (!mine[i]->alive) early++;
        y_end(&T, &o->y, race_gone, &o->mark); free(o); ended++; }
    return NULL;
}
static int race(int seconds)
{
    pthread_t th[8]; int i; long left = 0; cells = calloc(CELLS, sizeof *cells); y_table(&T); for (i = 0; i < 40; i++) pthread_mutex_init(&shelf[i].l, NULL);
    for (i = 0; i < 8; i++) pthread_create(&th[i], NULL, racer, (void *)(uintptr_t)(i + 1)); sleep(seconds); stop = 1; for (i = 0; i < 8; i++) pthread_join(th[i], NULL);
    for (i = 0; i < 40; i++) if (shelf[i].m) y_drop(&T, shelf[i].m, 0, race_gone); for (i = 0; i < CELLS; i++) left += cells[i].alive;
    printf("   %ld owners, %ld memories, %ld openings: gone too early %d, twice %d, no room %d, never back %ld; births tried again %ld; at most %u entries in one hold of the lock\n", (long)ended, (long)bornm, (long)opensn, early, twice, noroom, left, (long)again, y_most); return early || twice || noroom || left;
}
/* ---- room ---- */
#ifdef PLAIN
static void counted(const char *n) { printf("   %-58s %4u owners, %3u loaded\n", n, T.owners, T.loaded); }
#else
static void counted(const char *n)
{
    struct y *x; long o = 0, l = 0, k = 0, bits = 0, rounded = 0; for (x = T.owners.next; x != &T.owners; x = x->next) o++, rounded += x->room; 
#ifdef THIRD
    for (x = T.waiting.next; x != &T.waiting; x = x->next) o++, rounded += x->room;
#endif
    for (x = T.loaded.next; x != &T.loaded; x = x->next) l++, rounded += x->room; for (x = T.kept.next; x != &T.kept; x = x->next) k++, rounded += x->room;
    bits = o * l;
    printf("   %-58s %4ld owners, %3ld loaded, %4ld kept: %6ld pairs that can be opened, %7ld bits set aside, %6ld bytes\n", n, o, l, k, bits, rounded, rounded / 8);
}
#endif
static void nothing(struct y *m) { free(m); }
static int space(void)
{
    static struct own *o[1000]; static struct y *m[1000]; int i, k;
#define FRESH() y_table(&T)
    FRESH(); for (i = 0; i < 10; i++) m[i] = mem_born(&T, 0); for (i = 0; i < 40; i++) o[i] = owner_born(&T); counted("libraries first, then owners");
    FRESH(); for (i = 0; i < 40; i++) o[i] = owner_born(&T); for (i = 0; i < 10; i++) m[i] = mem_born(&T, 0); counted("owners first, then libraries");
    FRESH(); srand(1); { int no = 0, nm = 0; while (no < 40 || nm < 10) if (nm == 10 || (no < 40 && rnd(5))) o[no++] = owner_born(&T); else m[nm++] = mem_born(&T, 0); } counted("mixed");
    for (k = 0; k < 20000; k++) { i = rnd(40); y_end(&T, &o[i]->y, nothing, &o[i]->mark); free(o[i]); o[i] = owner_born(&T); if (!rnd(10)) { i = rnd(10); y_drop(&T, m[i], 0, nothing); m[i] = mem_born(&T, 0); } } counted("the same after 20000 ends and new starts");
    FRESH(); o[0] = owner_born(&T); for (k = 0; k < 500; k++) { m[0] = mem_born(&T, 0); y_open(&T, &o[0]->y, m[0]); y_drop(&T, m[0], 0, nothing); } o[1] = owner_born(&T); m[1] = mem_born(&T, 0); counted("one owner that lives long, 500 loadings, each forgets a block"); 
#ifndef ENTRY
    printf("      the owner that came after them has room for %u bits\n", o[1]->y.room);
#endif
   
    FRESH(); for (i = 0; i < 1000; i++) o[i] = owner_born(&T); for (i = 0; i < 999; i++) { y_end(&T, &o[i]->y, nothing, &o[i]->mark); } for (i = 0; i < 10; i++) m[i] = mem_born(&T, 0); counted("WORST: of 1000 owners only the last is left, then 10 loadings"); return 0;
}
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
static int cost(void)
{
    static const int nm[] = { 0, 1, 10, 50, 200, 1000 }; int k, i, j, w; for (k = 0; k < 6; k++) { double a, b, best = 1e18; y_table(&T); for (i = 0; i < 40; i++) owner_born(&T); for (i = 0; i < nm[k]; i++) mem_born(&T, 0); y_most = 0;
        for (w = 0; w < 100; w++) { a = now(); for (j = 0; j < 100; j++) { struct own *o = owner_born(&T); y_end(&T, &o->y, nothing, &o->mark); free(o); } b = (now() - a) / 100; if (b < best) best = b; } printf("   40 owners, %4d memories: an owner made and ended %5.0f ns, at most %u entries in one hold of the lock\n", nm[k], best, y_most); }
    for (k = 0; k < 3; k++) { static const int nk[] = { 0, 500, 5000 }; double a, b, best = 1e18; struct own *l; y_table(&T); for (i = 0; i < 40; i++) l = owner_born(&T); for (i = 0; i < 10; i++) mem_born(&T, 0); for (i = 0; i < nk[k]; i++) { struct y *m = mem_born(&T, 0); y_open(&T, &l->y, m); y_drop(&T, m, 0, nothing); }
        for (w = 0; w < 100; w++) { a = now(); for (j = 0; j < 100; j++) { struct own *o = owner_born(&T); y_end(&T, &o->y, nothing, &o->mark); free(o); } b = (now() - a) / 100; if (b < best) best = b; } printf("   40 owners, 10 memories, and %4d unloaded ones that one owner still holds: another owner made and ended %5.0f ns\n", nk[k], best); } return 0;
}
int main(int c, char **v)
{
    unsigned seed = c > 2 ? atoi(v[2]) : 1; int steps = c > 3 ? atoi(v[3]) : 4000, k, i, bad = 0; struct result r; if (c < 2) return 2;
#ifdef THIRD
    if (getenv("LATE")) y_late = 1;
#endif
    
#ifdef ENTRY
    if (getenv("POOR")) y_poor = atoi(getenv("POOR"));
#endif
    if (!strcmp(v[1], "race")) { if (c > 3) y_fault = atoi(v[3]); return race(c > 2 ? atoi(v[2]) : 5); } if (!strcmp(v[1], "space")) return space(); if (!strcmp(v[1], "cost")) return cost();
    if (!strcmp(v[1], "rules")) { static const struct { const char *n; int o, m, l, b; } sc[] = { { "40 owners, 60 libraries", 40, 60, 0, 0 }, { "three owners live to the end", 40, 60, 1, 0 }, { "300 owners, 200 libraries", 300, 200, 1, 0 }, { "few of each, places used again all the time", 5, 6, 0, 0 }, { "ends broken off, 30 %", 40, 60, 1, 30 }, { "the same, many of each", 300, 200, 1, 30 } };
        for (i = 0; i < 6; i++) { memset(&r, 0, sizeof r); for (k = 0; k < 20; k++) add(&r, play(seed + k, steps, sc[i].o, sc[i].m, sc[i].l, sc[i].b)); bad |= show(sc[i].n, r); } printf("   at most %u entries in one hold of the lock; %s\n", y_most, bad ? "NOT EXACT" : "exact in all"); return bad; }
    if (!strcmp(v[1], "wrong")) { static const char *const fn[] = { "none", "1 not asked who is younger", "2 not asked whether it could be opened then", "3 a bit not cleared", "4 what was dying is not looked up" }; for (y_fault = 0; y_fault < 5; y_fault++) { memset(&r, 0, sizeof r); for (k = 0; k < 20; k++) add(&r, play(seed + k, steps, 40, 60, 1, y_fault == 4 || !y_fault ? 30 : 0)); show(fn[y_fault], r); } return 0; }
    return 2;
}
