/* Original project material, MIT licence. Tests of handover.h on the build machine. No AROS, and no evidence for AROS with several CPUs.
 *   handover rules SEED STEPS [FAULT]             random lives against an exact referee
 *   handover orders SCENES BREAKS [FAULT [SEED]]  every order of short scenes with at most BREAKS interruptions; -DORDERS
 *   handover race SECONDS                         8 threads of the build machine; -DRACE
 *   handover size                                 bytes for each task and run
 *   LATE=1 in the environment: numbers are given late, see younger3.h */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef uint32_t y_u32; typedef uint64_t y_u64;
#ifdef RACE
#include <pthread.h>
#include <stdatomic.h>
static pthread_mutex_t lock = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
#define Y_LOCK(t) pthread_mutex_lock(&lock)
#define Y_UNLOCK(t) pthread_mutex_unlock(&lock)
#define Y_BETWEEN() sched_yield()
#else
#define Y_LOCK(t) do { } while (0)
#define Y_UNLOCK(t) do { } while (0)
#endif
#ifdef ORDERS
void swap(void **from, void *to);
asm(".text\nswap:\n push %rbp\n push %rbx\n push %r12\n push %r13\n push %r14\n push %r15\n mov %rsp,(%rdi)\n mov %rsi,%rsp\n pop %r15\n pop %r14\n pop %r13\n pop %r12\n pop %rbx\n pop %rbp\n ret\n");
static void *mainc, *ctx[3]; static char *stack[3]; static int now_at;
static void yield(void) { swap(&ctx[now_at], mainc); }
#define Y_BETWEEN() yield()
#define Y_BATCH 1
#elif !defined RACE
static void yield(void) { }
#define Y_BETWEEN() do { } while (0)
#endif
#define Y_BITS(need) (need)     /* no rounding: it would hide that there is too little room */
#include "younger3.h"
#ifdef RACE
struct hand; static void r_last(struct hand *), r_left(struct hand *);
#define H_LAST(h) r_last(h)
#define H_LEFT(h) r_left(h)
#endif
#include "handover.h"
static struct ytable T;
#ifndef RACE
/* tasks, names, libraries: what is true, kept apart from the model */
#define NT 200
#define NL 4000
static struct { struct hand *h; int name; } task[NT]; static struct { int users, ending; } name[100000]; static int names;
static struct { struct y *y; int alive, loaded, freed, nh, h[NT]; } lib[NL]; static int libs; static long early, late, noroom, twice, again, lastwrong, opened;
static int holds(int l, int n) { int i; for (i = 0; i < lib[l].nh; i++) if (lib[l].h[i] == n) return 1; return 0; }
static int wanted(int l) { int i; if (lib[l].loaded) return 1; for (i = 0; i < lib[l].nh; i++) if (name[lib[l].h[i]].users) return 1; return 0; }
static struct y *dead[NL * 2]; static int ndead;
static void gone(struct y *m) { int l = (int)(intptr_t)m->user, i; if (!lib[l].alive) { twice++; return; } lib[l].alive = 0; if (lib[l].loaded) early++; else if (!lib[l].freed) for (i = 0; i < lib[l].nh; i++) if (name[lib[l].h[i]].users && !name[lib[l].h[i]].ending) { early++; break; } if (ndead < NL * 2) dead[ndead++] = m; }
static void referee(void) { int l; for (l = 0; l < libs; l++) if (lib[l].alive && !wanted(l)) late++; }
static struct hand *stale[100000]; static int nstale; static void keep(struct hand *h) { if (nstale < 100000) stale[nstale++] = h; }      /* freed at the end only: a fault is to be counted and not to crash */
static void t_first(int k) { y_u32 b; struct hand *h; for (;;) { b = y_need(&T, Y_OWNER); yield(); h = malloc(H_SIZE(b)); if (h_first(&T, h, b)) break; free(h); again++; } name[names].users = 1; name[names].ending = 0; task[k].name = names++; task[k].h = h; }
static void t_join(int by, int k) { y_u32 b = h_need(&T, task[by].h); struct hand *h; yield(); h = malloc(H_SIZE(b)); h_join(&T, task[by].h, h, b); name[task[by].name].users++; task[k].name = task[by].name; task[k].h = h; }
static void t_leave(int k) { int n = task[k].name, last = name[n].users == 1; struct hand *h = task[k].h; if (last) name[n].ending = 1; else name[n].users--; if (h_leave(&T, h, gone) != last) lastwrong++; if (last) name[n].users = 0; task[k].h = NULL; keep(h); }
static void t_open(int k, int l) { opened++; if (!holds(l, task[k].name)) lib[l].h[lib[l].nh++] = task[k].name; if (!h_open(&T, task[k].h, lib[l].y)) noroom++; }
static int l_load(void) { int l = libs++; y_u32 b; struct y *m; memset(&lib[l], 0, sizeof lib[l]); for (;;) { b = y_need(&T, Y_LOADED); yield(); m = malloc(Y_SIZE(b)); m->user = (void *)(intptr_t)l; if (y_load(&T, m, b)) break; free(m); again++; } lib[l].y = m; lib[l].alive = lib[l].loaded = 1; return l; }
static void l_unload(int l) { lib[l].loaded = 0; y_drop(&T, lib[l].y, 0, gone); }
static long wrong(void) { return early + late + noroom + twice + lastwrong + h_short; }
static void clear(void) { y_table(&T); memset(task, 0, sizeof task); names = libs = 0; while (nstale) free(stale[--nstale]); while (ndead) free(dead[--ndead]); }
static int left(void) { return T.owners.next != &T.owners || T.waiting.next != &T.waiting || T.loaded.next != &T.loaded || T.kept.next != &T.kept || T.wait; }
static void show(const char *n) { printf("   %-46s %7ld openings, %6ld handed on: too early %ld, too late %ld, no room at an opening %ld, no room at the handing on %ld, twice %ld, last use wrong %ld; at most %u asked for the record\n", n, opened, h_moves, early, late, noroom, h_short, twice, lastwrong, h_most); early = late = noroom = twice = lastwrong = h_short = opened = h_moves = again = 0; h_most = 0; }
static int rnd(int n) { return rand() % n; }
static void play(unsigned seed, int steps, int tasks, int most)
{
    int s, k, j, l, slot[60]; srand(seed); clear(); for (l = 0; l < 60; l++) slot[l] = -1;
    for (s = 0; s < steps && libs < NL - 1 && names < 99999 && nstale < 99999; s++) { k = rnd(tasks); l = rnd(most); switch (rnd(9)) {
        case 0: if (!task[k].h) t_first(k); break;
        case 1: case 2: j = rnd(tasks); if (!task[k].h && task[j].h) t_join(j, k); break;
        case 3: case 4: if (task[k].h) t_leave(k); break;
        case 5: if (slot[l] < 0) slot[l] = l_load(); break;
        case 6: if (slot[l] >= 0) { l_unload(slot[l]); slot[l] = -1; } break;
        default: if (task[k].h && slot[l] >= 0) t_open(k, slot[l]); } if (!(s % 7)) referee(); }
    for (l = 0; l < 60; l++) if (slot[l] >= 0) l_unload(slot[l]); for (k = 0; k < tasks; k++) if (task[k].h) t_leave(k);
    referee(); if (left()) late++;
}
#endif
#ifdef ORDERS
/* Three actors. B: begins in a new name; 1 2 3: makes that actor a thread in its own name; E: leaves; a b opens library 0, 1; L M loads; U V unloads. What is impossible at that moment is left out */
static char script[3][24]; static int finished[3], sl[2], slstate[2];
static void op(int me, char c)
{
    int s = c == 'b' || c == 'M' || c == 'V', k;
    switch (c) {
    case 'B': if (!task[me].h && task[me].name != -9) { task[me].name = -9; t_first(me); } return;
    case '1': case '2': case '3': k = c - '1'; if (k != me && task[me].h && !task[k].h && task[k].name != -9) { task[k].name = -9; { y_u32 b = h_need(&T, task[me].h); struct hand *h; yield(); h = malloc(H_SIZE(b)); h_join(&T, task[me].h, h, b); name[task[me].name].users++; task[k].name = task[me].name; task[k].h = h; if (finished[k]) t_leave(k); } } return;       /* its actor has gone meanwhile: somebody removes it */
    case 'E': if (task[me].h) t_leave(me); return;
    case 'a': case 'b': if (task[me].h && slstate[s] == 2) t_open(me, sl[s]); return;
    case 'L': case 'M': if (!slstate[s]) { slstate[s] = 1; sl[s] = l_load(); slstate[s] = 2; } return;
    case 'U': case 'V': if (slstate[s] == 2) { slstate[s] = 0; l_unload(sl[s]); } return; }
}
static void actor(int me) { char *p; for (p = script[me]; *p; p++) { op(me, *p); referee(); yield(); } while (task[me].h) { t_leave(me); referee(); yield(); } finished[me] = 1; yield(); }
static void begin(void) { actor(now_at); abort(); }
static int breaks; static unsigned char choice[4000], options[4000];
static int once(void)
{
    int i, n = 0, live, which, cur = -1, broke = 0; clear(); memset(finished, 0, sizeof finished); memset(slstate, 0, sizeof slstate);
    for (i = 0; i < 3; i++) { void **sp = (void **)(((uintptr_t)stack[i] + 65536) & ~15ul); *--sp = NULL; *--sp = (void *)begin; for (n = 0; n < 6; n++) *--sp = NULL; ctx[i] = sp; } n = 0;
    while ((live = !finished[0] + !finished[1] + !finished[2])) { if (n >= 4000) { printf("no end\n"); exit(3); } which = choice[n]; if (cur >= 0 && !finished[cur]) { options[n] = broke < breaks ? live : 1; if (!which) i = cur; else { broke++; which--; for (i = 0; ; i++) if (i != cur && !finished[i] && !which--) break; } } else { options[n] = live; for (i = 0; ; i++) if (!finished[i] && !which--) break; } cur = now_at = i; n++; swap(&mainc, ctx[i]); }
    for (i = 0; i < 3; i++) if (task[i].h) { printf("a task is left\n"); exit(3); }
    for (i = 0; i < 2; i++) if (slstate[i] == 2) l_unload(sl[i]);
    referee(); if (left()) late++;
    return n;
}
static int orders(int scenes, int seed)
{
    static const char pick[] = "aabbLMUVLMUVB123123E"; long total = 0; int i, k, n, found = 0; srand(seed); for (i = 0; i < 3; i++) stack[i] = malloc(65536);
    for (; scenes; scenes--) { long bad = wrong();
        for (i = 0; i < 3; i++) { int len = 2 + rand() % 3; for (k = 0; k < len; k++) script[i][k] = pick[rand() % (sizeof pick - 1)]; script[i][k] = 0; } strcpy(script[0], rand() % 2 ? "LB2" : "LB23"); k = strlen(script[0]); { int len = 1 + rand() % 3; while (len--) script[0][k++] = pick[rand() % (sizeof pick - 1)]; script[0][k] = 0; }
        memset(choice, 0, sizeof choice);
        for (;;) { n = once(); total++; while (n && choice[n - 1] + 1 >= options[n - 1]) choice[--n] = 0; if (!n) break; choice[n - 1]++; if (wrong() > bad) break; }
        if (wrong() > bad) { if (!found++) printf("   first scene that is wrong: %s | %s | %s\n", script[0], script[1], script[2]); } }
    printf("   %ld orders, wrong scenes %d\n", total, found); show("all of them"); return found != 0;
}
#endif
#ifdef RACE
/* names of 1 to 8 tasks; each worker of the build machine plays tasks of any name. The truth about holders lies in atomics beside the model */
struct rlib { struct y *y; atomic_int real, there; }; struct rname { atomic_int users; struct rlib *held[24]; atomic_int nheld; }; struct rtask { struct hand *h; struct rname *n; };      /* y.user of the place: the name */
static atomic_long r_early, r_twice, r_names, r_libs, r_open, r_short; static atomic_int stop;
static struct { pthread_mutex_t m; struct rlib *l; } rs[24];
static void r_gone(struct y *m) { struct rlib *l = m->user; if (!atomic_exchange(&l->there, 0)) r_twice++; if (atomic_load(&l->real) > 0) r_early++; free(m); }
static atomic_long r_wrong;
static void r_last(struct hand *h) { struct rname *n = h->y.user; int i; if (--n->users) r_wrong++; for (i = 0; i < n->nheld; i++) atomic_fetch_sub(&n->held[i]->real, 1); }
static void r_left(struct hand *h) { struct rname *n = h->y.user; if (!--n->users) r_wrong++; }
static void r_leave(struct rtask *t) { h_leave(&T, t->h, r_gone); free(t->h); free(t); }
static void *run_thread(void *a);
struct rarg { struct rtask *t; unsigned seed; int depth; };
static void live(struct rtask *t, unsigned *seed, int depth)
{
    int i, k; pthread_t p[3]; int np = 0;
    for (i = 0; i < 6; i++) { k = rand_r(seed) % 24;
        if (rand_r(seed) % 5 == 0 && depth < 3 && np < 3) { y_u32 b = h_need(&T, t->h); struct rtask *n = malloc(sizeof *n); struct rarg *g = malloc(sizeof *g); n->h = malloc(H_SIZE(b)); n->n = t->n; Y_LOCK(&T); t->n->users++; h_join(&T, t->h, n->h, b); n->h->y.user = t->n; Y_UNLOCK(&T); g->t = n; g->seed = rand_r(seed); g->depth = depth + 1; if (pthread_create(&p[np], NULL, run_thread, g)) abort(); pthread_detach(p[np++]); }
        else { pthread_mutex_lock(&rs[k].m);
            if (rs[k].l && rand_r(seed) % 6 == 0) { struct rlib *l = rs[k].l; rs[k].l = NULL; atomic_fetch_sub(&l->real, 1); y_drop(&T, l->y, 0, r_gone); }
            else if (!rs[k].l) { struct rlib *l = calloc(1, sizeof *l); struct y *m; y_u32 b; l->real = 1; l->there = 1; do { b = y_need(&T, Y_LOADED); m = malloc(Y_SIZE(b)); m->user = l; l->y = m; } while (!y_load(&T, m, b) && (free(m), 1)); rs[k].l = l; r_libs++; }
            else { struct rlib *l = rs[k].l; int j, had = 0, n; Y_LOCK(&T); n = t->n->nheld; for (j = 0; j < n; j++) had |= t->n->held[j] == l; if (!had && n < 24) { t->n->held[n] = l; t->n->nheld = n + 1; atomic_fetch_add(&l->real, 1); } if (had || n < 24) { if (!h_open(&T, t->h, l->y)) r_short++; r_open++; } Y_UNLOCK(&T); }
            pthread_mutex_unlock(&rs[k].m); } }
    r_leave(t);
}
static atomic_int running;
static void *run_thread(void *a) { struct rarg *g = a; unsigned s = g->seed; running++; live(g->t, &s, g->depth); running--; free(g); return NULL; }
static void *racer(void *a) { unsigned s = (unsigned)(intptr_t)a; while (!stop) { struct rtask *t = malloc(sizeof *t); y_u32 b; t->n = calloc(1, sizeof *t->n); t->n->users = 1; do { b = y_need(&T, Y_OWNER); t->h = malloc(H_SIZE(b)); } while (!h_first(&T, t->h, b) && (free(t->h), 1)); t->h->y.user = t->n; r_names++; live(t, &s, 0); while (running > 200) sched_yield(); } return NULL; }
#endif
int main(int c, char **v)
{
    if (getenv("LATE")) y_late = 1;
    if (c < 2) return 2;
#ifdef RACE
    { pthread_t p[8]; int i; struct timespec w = { atoi(v[2]), 0 }; y_table(&T); for (i = 0; i < 24; i++) pthread_mutex_init(&rs[i].m, NULL); for (i = 0; i < 8; i++) pthread_create(&p[i], NULL, racer, (void *)(intptr_t)(i + 1)); nanosleep(&w, NULL); stop = 1; for (i = 0; i < 8; i++) pthread_join(p[i], NULL); w.tv_sec = 0; w.tv_nsec = 100000000; do nanosleep(&w, NULL); while (running);
      nanosleep(&w, NULL); for (i = 0; i < 24; i++) if (rs[i].l) { atomic_fetch_sub(&rs[i].l->real, 1); y_drop(&T, rs[i].l->y, 0, r_gone); }
      printf("   8 threads and their threads, %d s: %ld names, %ld libraries, %ld openings, %ld handed on: too early %ld, last use wrong %ld, twice %ld, no room %ld/%ld, left %d\n", atoi(v[2]), (long)r_names, (long)r_libs, (long)r_open, h_moves, (long)r_early, (long)r_wrong, (long)r_twice, (long)r_short, h_short, T.owners.next != &T.owners || T.waiting.next != &T.waiting || T.loaded.next != &T.loaded || T.kept.next != &T.kept); return r_early || r_wrong || r_twice || r_short || h_short; }
#else
    if (!strcmp(v[1], "size")) { printf("   for each task or run: %zu bytes and one bit for each loaded library (this machine); struct y alone %zu\n", offsetof(struct hand, y) + offsetof(struct y, map), offsetof(struct y, map)); return 0; }
#ifdef ORDERS
    breaks = atoi(v[3]); y_fault = c > 4 ? atoi(v[4]) : 0; return orders(atoi(v[2]), c > 5 ? atoi(v[5]) : 1);
#else
    { static const struct { const char *n; int t, l; } sc[] = { { "30 tasks, 40 libraries", 30, 40 }, { "200 tasks, 60 libraries", 200, 60 }, { "few: 5 tasks, 5 libraries", 5, 5 } }; int i, k, bad = 0, seed = atoi(v[2]), steps = atoi(v[3]); y_fault = c > 4 ? atoi(v[4]) : 0;
      for (i = 0; i < 3; i++) { for (k = 0; k < 10; k++) play(seed + k, steps, sc[i].t, sc[i].l); bad |= wrong() != 0; show(sc[i].n); } printf("   at most %u entries, or %u words copied, in one hold of the lock\n", y_most, h_words); return bad; }
#endif
#endif
}
