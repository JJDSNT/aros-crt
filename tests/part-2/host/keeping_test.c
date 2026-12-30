/* Original project material, MIT licence. How long a C memory lives (compiler/crt/stdc/life_core.c, branch experiment/keeping), word for word, against a referee that keeps the history and answers from
 * the sentence: a program's memory goes with its last base; a module's stays while it is loaded, while a base uses it, or while somebody lives who had opened it and a block is out.
 * Who had opened it is asked here, as stdc asks lddemon.      usage: keeping_test STEPS SEED | keeping_test threads N ROUNDS           cc -DCORE='"…/life_core.c"' */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <stdatomic.h>
#include CORE
enum { P = 5, L = 4, M = 400 };
struct mem { struct Life life; int gone, module, loaded, uses, blocks, opened[P + L], told; long name; };
static struct MinList all; static struct mem *m[M]; static int n, prog[P], lib[L]; static long looked[3], given;
static void nl(struct MinList *l) { HEAD(l) = (N *)&l->mlh_Tail; SUCC(&l->mlh_Tail) = 0; *(NP *)&l->mlh_TailPred = (N *)l; }
static void die(const char *w, int i) { printf("WRONG: %s (%s %d)\n", w, m[i]->module ? "library" : "program", i); exit(1); }
static int held(int i) { int k; for (k = 0; k < P + L; k++) if (m[i]->opened[k]) return 1; return 0; }
static int owed(int i) { struct mem *x = m[i]; if (!x->module) return x->uses > 0; return x->loaded || x->uses || (x->blocks && held(i)); }
static void give(struct MinList *o) { N *x, *y; for (x = HEAD(o); (y = SUCC(x)); x = y) { struct mem *g = (struct mem *)x; given++; if (g->gone++) { puts("WRONG: given back twice"); exit(1); } } }
static void done(struct MinList *o) { int i; for (i = 0; i < n; i++) if (!m[i]->gone && m[i]->module && !m[i]->loaded && m[i]->life.li_Held && !held(i)) life_Unheld(&m[i]->life, o); give(o); }  /* as __stdc_life_done() */
#define CORE_(call) do { struct MinList o; nl(&o); call; done(&o); } while (0)
static void judge(void) { int i; for (i = 0; i < n; i++) { struct mem *x = m[i]; if (x->told) { if (!x->gone) die("kept after it was over", i); continue; } if (owed(i)) { if (x->gone) die("gone, and somebody has a right to it", i); looked[x->module && !x->loaded]++; if (life_Find(&all, x->name) != (x->module && !x->loaded ? 0 : &x->life)) die("not found by its name, or found after its end", i); } else { if (!x->gone) die("nobody has a right to it, and it stays", i); x->told = 1; if (x->blocks) looked[2]++; } } }
static int make(int module) { struct mem *x = calloc(1, sizeof *x); static long name = 2; x->module = x->loaded = module; x->name = (name += 2) | !module; life_Begin(&all, &x->life, x->name, module); m[n] = x; return n++; }
static void ends(int k) { int i; for (i = 0; i < n; i++) m[i]->opened[k] = 0; }
static void unload(int l) { int i = lib[l]; lib[l] = -1; m[i]->loaded = 0; ends(P + l); CORE_(life_Ends(&m[i]->life, &o)); }
static void leave(int p) { int i = prog[p]; prog[p] = -1; while (--m[i]->uses) CORE_(life_Unuse(&m[i]->life, &o)); ends(p); CORE_(life_Unuse(&m[i]->life, &o)); }
static void unuse(int i) { m[i]->uses--; CORE_(life_Unuse(&m[i]->life, &o)); }
static void back(int i) { m[i]->blocks--; if (life_Back(&m[i]->life)) CORE_(life_Last(&all, &m[i]->life, &o)); }
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; static atomic_long made, over_; static int rounds;
static void tgive(struct MinList *o) { N *x, *y; for (x = HEAD(o); (y = SUCC(x)); x = y) { atomic_fetch_add(&over_, 1); free(x); } }
#define T(call) do { struct MinList o; nl(&o); pthread_mutex_lock(&lock); call; pthread_mutex_unlock(&lock); tgive(&o); } while (0)
struct job { struct Life *l; int k; }; static void *frees(void *x) { struct job *j = x; while (j->k--) if (life_Back(j->l)) { T(life_Last(&all, j->l, &o)); } return 0; }
static void *unloads(void *x) { struct job *j = x; T(life_Ends(j->l, &o)); return 0; }
int main(int c, char **v)
{
    long s, count; int i, k, l;
    if (c > 3) { int q; rounds = atoi(v[3]); nl(&all); for (q = 0; q < rounds; q++) { struct Life *x = calloc(1, sizeof *x); pthread_t t[8]; struct job j[8]; int nt = atoi(v[2]);
            made++; life_Begin(&all, x, 2 * q + 2, 1); for (i = 0; i < nt * 3; i++) life_Out(x); for (i = 0; i <= nt; i++) { j[i].l = x; j[i].k = 3; pthread_create(&t[i], 0, i < nt ? frees : unloads, &j[i]); } for (i = 0; i <= nt; i++) pthread_join(t[i], 0); }
        printf("%s: threads %s, %ld memories, %ld given back\n", made == over_ ? "right" : "WRONG", v[2], (long)made, (long)over_); return made != over_; }
    count = atol(v[1]); srand(atoi(v[2])); 
    for (s = 0; s < count; ) {
        nl(&all); n = 0; for (i = 0; i < P; i++) prog[i] = -1; for (i = 0; i < L; i++) lib[i] = -1;
        for (k = 0; k < 600 && n < M - 1; k++, s++) {
            int p = rand() % P, w = rand() % 11; l = rand() % L;
            if (w < 2) { if (prog[p] < 0) { prog[p] = make(0); m[prog[p]]->uses = 1; life_Use(&m[prog[p]]->life); } else if (rand() % 3 == 0) leave(p); }
            else if (w == 2) { if (prog[p] >= 0) { m[prog[p]]->uses++; life_Use(&m[prog[p]]->life); if (rand() % 2) unuse(prog[p]); } }
            else if (w < 5) { int who = rand() % (P + L); if (who < P ? prog[who] < 0 : lib[who - P] < 0 || who - P == l) continue; if (lib[l] < 0) lib[l] = make(1); m[lib[l]]->opened[who] = 1; }
            else if (w < 7) { if (lib[l] >= 0) { m[lib[l]]->blocks++; life_Out(&m[lib[l]]->life); } }
            else if (w == 7) { if (lib[l] >= 0) { m[lib[l]]->uses++; life_Use(&m[lib[l]]->life); } }
            else if (w == 8) { if (lib[l] >= 0 && rand() % 2) unload(l); }
            else if (n) { i = n - 1 - rand() % (n < 10 ? n : 10); if (m[i]->gone || !m[i]->module) continue; if (w == 9 && m[i]->blocks) back(i); else if (w == 10 && m[i]->uses) unuse(i); }
            judge();
        }
        for (i = 0; i < P; i++) if (prog[i] >= 0) leave(i); for (i = 0; i < L; i++) if (lib[i] >= 0) unload(i); for (i = 0; i < n; i++) while (!m[i]->gone && m[i]->uses) unuse(i);
        judge(); if (SUCC(HEAD(&all))) { puts("WRONG: something is left at the end"); return 1; } for (i = 0; i < n; i++) free(m[i]);
    }
    printf("right: %ld steps, %ld memories given back, %ld with blocks still out; looked at %ld times loaded, %ld times unloaded and still owed\n", s, given, looked[2], looked[0], looked[1]); return 0;
}
