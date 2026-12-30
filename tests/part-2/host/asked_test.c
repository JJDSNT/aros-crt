/* Original project material, MIT licence. How long each block of a C memory lives (compiler/crt/stdc/life_core.c, branch experiment/asked), word for word, against a referee that keeps the history and
 * answers from the sentence: a library's block stays while it is loaded, while a base uses its memory, while somebody lives who had opened it, or while the one lives in whose name it was made.
 * A program's memory goes with its last base; a library's with its last block.       usage: asked_test STEPS SEED | asked_test threads N ROUNDS        cc -DCORE='"…/life_core.c"' */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <stdatomic.h>
#include CORE
enum { P = 5, L = 4, M = 400, B = 3000 };
struct mem { struct Life life; struct MinList list; int gone, module, loaded, uses, opened[P + L]; long name; };
struct blk { struct LifeBlock b; int of, gone, back; long who; };
static struct MinList all; static struct mem *m[M]; static struct blk *b[B]; static int n, nb, prog[P], lib[L]; static long looked[5], mems;
static void nl(struct MinList *l) { HEAD(l) = (N *)&l->mlh_Tail; SUCC(&l->mlh_Tail) = 0; *(NP *)&l->mlh_TailPred = (N *)l; }
static void die(const char *w) { printf("WRONG: %s\n", w); exit(1); }
static int held(int i) { int k; for (k = 0; k < P + L; k++) if (m[i]->opened[k]) return 1; return 0; }
static int lives(long who) { int k; for (k = 0; k < P; k++) if (prog[k] >= 0 && m[prog[k]]->name == who) return 1; for (k = 0; k < L; k++) if (lib[k] >= 0 && m[lib[k]]->name == who) return 1; return 0; }
static int owed(struct blk *x) { struct mem *y = m[x->of]; if (y->loaded) { looked[0]++; return 1; } if (y->uses) { looked[1]++; return 1; } if (held(x->of)) { looked[2]++; return 1; } if (lives(x->who)) { looked[3]++; return 1; } looked[4]++; return 0; }
/* as __stdc_life_over(), which spares itself the lock where life_Sweep() would do nothing. Here it is always asked, so that this is seen */
static void done(struct MinList *o)
{
    struct MinList g; N *x, *y; int i; nl(&g);
    for (i = 0; i < n; i++) { struct mem *q = m[i]; if (q->gone || !q->module) continue; if (q->life.li_Held && !q->life.li_Id && !held(i)) life_Unheld(&q->life);
        life_Out(&q->life); life_Sweep(&all, &q->life, &q->list, &g, o); life_Back(&q->life); life_Last(&all, &q->life, o); }
    for (x = HEAD(&g); (y = SUCC(x)); x = y) { struct blk *q = (struct blk *)x; if (q->gone++ || q->back) die("a block is given back twice"); }
    for (x = HEAD(o); (y = SUCC(x)); x = y) { struct mem *q = (struct mem *)x; mems++; if (q->gone++) die("a memory is given back twice"); if (q->module) for (i = 0; i < nb; i++) if (m[b[i]->of] == q && !b[i]->gone && !b[i]->back) die("a memory goes with a block in it"); }
}
#define CORE_(call) do { struct MinList o; nl(&o); call; done(&o); } while (0)
static void judge(void)
{
    int i, left[M] = { 0 };
    for (i = 0; i < nb; i++) { if (b[i]->back) continue; if (b[i]->gone) { if (lives(b[i]->who) || m[b[i]->of]->loaded || m[b[i]->of]->uses || held(b[i]->of)) if (b[i]->gone == 1) die("a block is gone, and somebody has a right to it"); b[i]->gone = 2; continue; }
        if (!owed(b[i])) die("a block is kept for nobody"); left[b[i]->of]++; }
    for (i = 0; i < n; i++) { int o = !m[i]->module ? m[i]->uses > 0 : m[i]->loaded || m[i]->uses || left[i]; if (o && m[i]->gone) die("a memory is gone too early"); if (!o && !m[i]->gone) die("a memory is kept for nothing"); }
}
static int make(int module) { struct mem *x = calloc(1, sizeof *x); static long name = 2; x->module = x->loaded = module; x->name = (name += 2) | !module; nl(&x->list); life_Begin(&all, &x->life, x->name, module); m[n] = x; return n++; }
static void ends(int k) { int i; for (i = 0; i < n; i++) m[i]->opened[k] = 0; }
static void unload(int l) { int i = lib[l]; lib[l] = -1; m[i]->loaded = 0; ends(P + l); CORE_(life_Ends(&m[i]->life, &o)); }
static void unuse(int i) { m[i]->uses--; CORE_(life_Unuse(&m[i]->life, &o)); }
static void leave(int p) { int i = prog[p]; while (m[i]->uses > 1) unuse(i); prog[p] = -1; ends(p); unuse(i); }
static void block(int i, long who) { struct blk *x = calloc(1, sizeof *x); life_Out(&m[i]->life); x->who = who; x->of = i; x->b.lb_Who = who == m[i]->name ? 0 : who; put(&m[i]->list, &x->b.lb_Node); b[nb++] = x; }
static void back(struct blk *x) { struct Life *l = &m[x->of]->life; out(&x->b.lb_Node); x->back = 1; if (life_Back(l)) CORE_(life_Last(&all, l, &o)); }
/* threads: free() against the walk, in the order of malloc.c. The asker of every second block lives, and all of those are freed by somebody */
struct shared { struct Life life; struct MinList list; pthread_mutex_t sem; }; struct tb { struct LifeBlock b; atomic_int *seen; };
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; static atomic_long blocks, given, memories;
static void after(struct shared *only, struct MinList *o)
{
    struct MinList g; N *x, *y; struct Life *l, *nx; nl(&g);
    for (l = (void *)HEAD(&all); (nx = (void *)SUCC(l)); l = nx) { struct shared *s = (void *)l; if (l->li_Id || l->li_Held) continue; pthread_mutex_lock(&s->sem); life_Out(l); life_Sweep(&all, l, &s->list, &g, o); pthread_mutex_unlock(&s->sem); life_Back(l); life_Last(&all, l, o); }
    pthread_mutex_unlock(&lock);
    for (x = HEAD(&g); (y = SUCC(x)); x = y) { given++; free(x); } for (x = HEAD(o); (y = SUCC(x)); x = y) { memories++; free(x); }
}
struct job { struct shared *s; struct tb *t[8]; int k; };
static void *frees(void *v) { struct job *j = v; int i; for (i = 0; i < j->k; i++) { struct shared *s = j->s; pthread_mutex_lock(&s->sem); out(&j->t[i]->b.lb_Node); pthread_mutex_unlock(&s->sem); free(j->t[i]); given++; if (life_Back(&s->life)) { struct MinList o; nl(&o); pthread_mutex_lock(&lock); life_Last(&all, &s->life, &o); after(s, &o); } } return 0; }
static void *unloads(void *v) { struct job *j = v; struct MinList o; nl(&o); pthread_mutex_lock(&lock); life_Ends(&j->s->life, &o); after(j->s, &o); nl(&o); pthread_mutex_lock(&lock); { struct Life *l; EACH(&all, l) if (l == &j->s->life) { life_Unheld(l); break; } } after(j->s, &o); return 0; }
int main(int c, char **v)
{
    long s, count; int i, k, l;
    nl(&all);
    if (c > 3) { int q, nt = atoi(v[2]), rounds = atoi(v[3]); struct Life asker; life_Begin(&all, &asker, 1, 0); life_Use(&asker);
        for (q = 0; q < rounds; q++) { struct shared *x = calloc(1, sizeof *x); pthread_t t[16]; struct job j[16]; pthread_mutex_init(&x->sem, 0); nl(&x->list); life_Begin(&all, &x->life, 2 * q + 2, 1);
            for (i = 0; i < nt; i++) { j[i].s = x; for (j[i].k = 0; j[i].k < 6; j[i].k++) { struct tb *y = calloc(1, sizeof *y); y->b.lb_Who = 1; blocks++; life_Out(&x->life); put(&x->list, &y->b.lb_Node); j[i].t[j[i].k] = y; y = calloc(1, sizeof *y); y->b.lb_Who = 99; blocks++; life_Out(&x->life); put(&x->list, &y->b.lb_Node); } }
            j[nt].s = x; for (i = 0; i <= nt; i++) pthread_create(&t[i], 0, i < nt ? frees : unloads, &j[i]); for (i = 0; i <= nt; i++) pthread_join(t[i], 0); }
        i = blocks == given && memories == rounds; printf("%s: threads %d, %ld blocks, %ld given back, %d memories, %ld given back\n", i ? "right" : "WRONG", nt, (long)blocks, (long)given, rounds, (long)memories); return !i; }
    count = atol(v[1]); srand(atoi(v[2]));
    for (s = 0; s < count; ) {
        nl(&all); n = nb = 0; for (i = 0; i < P; i++) prog[i] = -1; for (i = 0; i < L; i++) lib[i] = -1;
        for (k = 0; k < 400 && n < M - 1; k++, s++) {
            int p = rand() % P, w = rand() % 12; l = rand() % L;
            if (w < 2) { if (prog[p] < 0) { prog[p] = make(0); m[prog[p]]->uses = 1; life_Use(&m[prog[p]]->life); } else if (rand() % 3 == 0) leave(p); }
            else if (w == 2) { if (prog[p] >= 0) { m[prog[p]]->uses++; life_Use(&m[prog[p]]->life); if (rand() % 2) unuse(prog[p]); } }
            else if (w < 5) { int who = rand() % (P + L); if (who < P ? prog[who] < 0 : lib[who - P] < 0 || who - P == l) continue; if (lib[l] < 0) lib[l] = make(1); m[lib[l]]->opened[who] = 1; }
            else if (w < 8) { int who = rand() % (P + L); if (lib[l] < 0 || (who < P ? prog[who] < 0 : lib[who - P] < 0)) continue; block(lib[l], m[who < P ? prog[who] : lib[who - P]]->name); }     /* opened it or not */
            else if (w == 8) { if (lib[l] >= 0) { m[lib[l]]->uses++; life_Use(&m[lib[l]]->life); } }
            else if (w == 9) { if (lib[l] >= 0 && rand() % 2) unload(l); }
            else if (w == 10) { if (nb) { struct blk *x = b[nb - 1 - rand() % (nb < 20 ? nb : 20)]; if (!x->gone && !x->back) back(x); } }
            else if (n) { i = n - 1 - rand() % (n < 10 ? n : 10); if (!m[i]->gone && m[i]->module && m[i]->uses) unuse(i); }
            judge();
        }
        for (i = 0; i < P; i++) if (prog[i] >= 0) leave(i); for (i = 0; i < L; i++) if (lib[i] >= 0) unload(i); for (i = 0; i < n; i++) while (!m[i]->gone && m[i]->uses) unuse(i);
        judge(); if (SUCC(HEAD(&all))) die("something is left at the end"); for (i = 0; i < n; i++) free(m[i]); for (i = 0; i < nb; i++) free(b[i]);
    }
    printf("right: %ld steps, %ld memories given back; a block was looked at %ld times loaded, %ld in use, %ld for an opener, %ld ONLY for who had it made\n", s, mems, looked[0], looked[1], looked[2], looked[3]); return 0;
}
