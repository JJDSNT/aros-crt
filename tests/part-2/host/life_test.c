/* Original project material, MIT licence. The core that decides how long a C memory lives (life_core.c of the test build, word for word) against a judge that shares nothing with it.
 * The judge keeps the whole history: who loaded what, who opened what, which blocks are out; and answers from the sentence of the contract. After every step all memories are compared: too early, too late.
 * usage: life_test judge STEPS SEED LOADER|OPENERS|NOBODY [pass] [made]     made: each block also stays for the one in whose name it was asked for
 *             life_test threads N ROUNDS SEED */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdatomic.h>
#include "life_core.h"
typedef struct MinNode __attribute__((may_alias)) MN; typedef MN *__attribute__((may_alias)) MNP;
#define HD(l) (*(MNP *)&(l)->mlh_Head)
#define SC(n) (*(MNP *)&(n)->mln_Succ)
static void nl(struct MinList *l) { HD(l) = (MN *)&l->mlh_Tail; *(MNP *)&l->mlh_Tail = 0; *(MNP *)&l->mlh_TailPred = (MN *)l; }
static struct MinList all; static unsigned long long seed; static unsigned r(unsigned n) { seed = seed * 6364136223846793005ull + 1442695040888963407ull; return (seed >> 33) % n; }
/* ---- the judge */
#define P 5                             /* programs at a time */
#define L 4                             /* libraries */
#define M 500
struct jb { struct LifeBlock b; int who, over, gone; struct jb *next; };
struct mem { struct Life life; struct MinList list; struct jb *jb; int number, module, gone, dead_told; } *mem[M];                  /* what the core has */
static struct fact { int module, lib, uses, blocks, loaded, over; long loader; char opened[M]; } *f; /* what has happened; loader, opened: numbers of f */
static int n, everyone, pass, made_, nobody, holds_out; static long early, late, never, steps, checked[4];
static int prog[P], lib[L];
static int lives(int i) { return f[i].module ? f[i].loaded : !f[i].over; }
static int heir(int i) { while (i >= 0 && f[i].module && !f[i].loaded) { if (!pass) return -1; i = f[i].loader; } return i >= 0 && lives(i) ? i : -1; }
static int held(int i);
static int owed(int i)
{
    int k; if (f[i].over) return 0;                         /* once over, over */
    if (!f[i].module) return f[i].uses > 0;
    if (f[i].loaded || f[i].uses) return 1;
    if (!f[i].blocks) return 0;
    if (made_) { struct jb *b; for (b = mem[i]->jb; b; b = b->next) if (!b->over) return 1; }
    return held(i);
}
static int held(int i)
{
    int k; if (nobody) return 0;
    if (!everyone) return f[i].loader >= 0 && heir(f[i].loader) >= 0;
    for (k = 0; k < n; k++) if (f[i].opened[k] && heir(k) >= 0) return 1;
    return 0;
}
static void give(struct LifeOver *o)
{
    struct MinNode *x, *y; for (x = (struct MinNode *)HD(&o->lo_Lives); (y = (struct MinNode *)SC(x)); x = y) { struct mem *m = (struct mem *)x; if (m->gone++) printf("WRONG twice\n"), early++; }
    for (x = (struct MinNode *)HD(&o->lo_Holds); (y = (struct MinNode *)SC(x)); x = y) { free(x); holds_out--; }
    for (x = (struct MinNode *)HD(&o->lo_Blocks); (y = (struct MinNode *)SC(x)); x = y) ((struct jb *)x)->gone++;
}
static void sweep(struct LifeOver *o) { struct Life *l, *x; if (made_) for (l = (struct Life *)HD(&all); (x = (struct Life *)SC((struct MinNode *)l)); l = x) life_Sweep(&all, l, &((struct mem *)l)->list, o); }
#define CORE(call) do { struct LifeOver o; nl(&o.lo_Lives); nl(&o.lo_Holds); nl(&o.lo_Blocks); call; sweep(&o); give(&o); } while (0)
static void judge(void)
{
    int i, again; struct jb *b;
    /* rule 5, block by block: once its library has ended, unused and unheld, a block goes with the one it was asked for */
    for (i = 0; i < n; i++) if (!f[i].module && !f[i].uses) f[i].over = 1;         /* who has ended comes first, the blocks ask for it */
    if (made_) for (i = 0; i < n; i++) for (b = mem[i]->jb; b; b = b->next) {
        if (!b->over && f[i].module && !f[i].loaded && !f[i].uses && !held(i) && !(b->who >= 0 && lives(b->who))) { b->over = 1; f[i].blocks--; checked[3]++; }
        if (b->over != b->gone) { if (b->over) late++; else early++; if (early + late < 6) printf("  step %ld, a block of memory %d for %d: judge %s, core %s\n", steps, i, b->who, b->over ? "over" : "owed", b->gone ? "over" : "there"); }
    }
    do for (again = i = 0; i < n; i++) if (!f[i].over && !owed(i)) { f[i].over = 1; again = 1; if (f[i].blocks) checked[2]++; } while (again);
    for (i = 0; i < n; i++) { if (f[i].over != !!mem[i]->gone) { if (f[i].over) late++; else early++; if (early + late < 6) printf("  step %ld, memory %d (%s): judge %s, core %s\n", steps, i, f[i].module ? "library" : "program", f[i].over ? "over" : "owed", mem[i]->gone ? "over" : "there"); }
        if (f[i].module && !f[i].loaded && !f[i].over) checked[0]++; }
}
static int new_(int module, int l, int loader)
{
    struct mem *m = calloc(1, sizeof(*m)); m->number = n; m->module = module; mem[n] = m; memset(&f[n], 0, sizeof(f[n])); f[n].module = module; f[n].lib = l; f[n].loader = loader; f[n].loaded = module; nl(&m->list);
    life_Begin(&all, &m->life, (IPTR)(n + 1) * 2 | !module, module); m->life.li_Each = made_; if (module && !nobody && loader >= 0) life_Holds(&all, &m->life, NULL, mem[loader]->life.li_Id); return n++;
}
static void hold(int i, int who) { struct LifeHold *h; if (f[i].opened[who]) return; f[i].opened[who] = 1; if (!everyone) return; h = malloc(sizeof(*h)); holds_out++; if (!life_Holds(&all, &mem[i]->life, h, mem[who]->life.li_Id)) { free(h); holds_out--; } }
static int someone(void) { int a = r(P + L); return a < P ? prog[a] : lib[a - P]; }     /* a program, or a loaded library, does it */
static void judged(long count)
{
    int i, k, w; char open[P + L][L]; f = calloc(M, sizeof(*f));
    for (steps = 0; steps < count; ) {
        nl(&all); n = 0; memset(open, 0, sizeof(open)); for (i = 0; i < P; i++) prog[i] = -1; for (i = 0; i < L; i++) lib[i] = -1;
        for (k = 0; k < 400 && n < M - 2 && steps < count; k++, steps++) {
            int l = r(L); w = r(12);
            if (w < 2) { i = r(P); if (prog[i] < 0) { prog[i] = new_(0, 0, -1); f[prog[i]].uses = 1; life_Use(&mem[prog[i]]->life); } else if (r(4) == 0) { f[prog[i]].uses = 0; CORE(life_Unuse(&all, &mem[prog[i]]->life, pass, &o)); prog[i] = -1; } }
            else if (w < 4) { i = someone(); if (i >= 0 && i != lib[l]) { if (lib[l] < 0) lib[l] = new_(1, l, i); hold(lib[l], i); } }
            else if (w < 6) { if (lib[l] >= 0 && r(2)) { f[lib[l]].uses++; life_Use(&mem[lib[l]]->life); } else { i = r(n + 1); if (i < n && f[i].module && f[i].uses) { f[i].uses--; CORE(life_Unuse(&all, &mem[i]->life, pass, &o)); } } }
            else if (w < 8) { if (lib[l] >= 0) { f[lib[l]].blocks++; life_Out(&mem[lib[l]]->life); if (made_) { struct mem *m = mem[lib[l]]; struct jb *b = calloc(1, sizeof(*b)); struct MinNode *t; b->who = someone(); if (b->who == lib[l]) b->who = -1; b->b.lb_Who = b->who < 0 ? 0 : mem[b->who]->life.li_Id;
                b->next = m->jb; m->jb = b; t = (struct MinNode *)HD(&m->list); *(MNP *)&b->b.lb_Node.mln_Succ = (MN *)t; *(MNP *)&b->b.lb_Node.mln_Pred = (MN *)&m->list; *(MNP *)&t->mln_Pred = (MN *)b; HD(&m->list) = (MN *)b; } } }
            else if (w < 10) { i = n ? n - 1 - r(n < 12 ? n : 12) : 0; if (n && !f[i].over && f[i].blocks) { f[i].blocks--; if (made_) { struct jb **q, *b; int c = 0; for (b = mem[i]->jb; b; b = b->next) c += !b->over; c = r(c); for (q = &mem[i]->jb; (*q)->over || c--; q = &(*q)->next) ; b = *q; *q = b->next; *(MNP *)&((MN *)b->b.lb_Node.mln_Pred)->mln_Succ = (MN *)b->b.lb_Node.mln_Succ; *(MNP *)&((MN *)b->b.lb_Node.mln_Succ)->mln_Pred = (MN *)b->b.lb_Node.mln_Pred; free(b); }
                 if (life_Back(&mem[i]->life)) CORE(life_Last(&all, &mem[i]->life, &o)); } }
            else if (w < 11 && lib[l] >= 0 && r(2)) { i = lib[l]; f[i].loaded = 0; lib[l] = -1; CORE(life_Ends(&all, mem[i]->life.li_Id, pass, &o)); }
            else if (w == 11) { i = r(P); if (prog[i] >= 0 && r(3)) { f[prog[i]].uses++; life_Use(&mem[prog[i]]->life); if (r(2)) { f[prog[i]].uses--; CORE(life_Unuse(&all, &mem[prog[i]]->life, pass, &o)); } else { f[prog[i]].uses--; mem[prog[i]]->life.li_Uses--; } } }
            judge();
        }
        /* all end: nothing may be left (H3) */
        for (i = 0; i < P; i++) if (prog[i] >= 0) { f[prog[i]].uses = 0; CORE(life_Unuse(&all, &mem[prog[i]]->life, pass, &o)); }
        for (i = 0; i < L; i++) if (lib[i] >= 0) { f[lib[i]].loaded = 0; CORE(life_Ends(&all, mem[lib[i]]->life.li_Id, pass, &o)); }
        for (i = 0; i < n; i++) while (f[i].module && f[i].uses) { f[i].uses--; CORE(life_Unuse(&all, &mem[i]->life, pass, &o)); }
        judge(); if (SC(HD(&all))) never++; for (i = 0; i < n; i++) { struct jb *b; while ((b = mem[i]->jb)) { mem[i]->jb = b->next; free(b); } free(mem[i]); } if (holds_out) { never++; holds_out = 0; }
    }
    printf("%s judge %s%s: %ld steps, %ld times a memory of an unloaded library looked at, %ld ended with blocks out; too early %ld, too late %ld, never back %ld\n", early | late | never ? "NOT" : "ok ", nobody ? "nobody" : everyone ? "every opener" : "the loader", made_ ? (pass ? ", passed on, and made for" : ", and made for") : pass ? ", passed on" : "", steps, checked[0], checked[2], early, late, never); if (made_) printf("      %ld blocks went with the one they were made for\n", checked[3]);
}
/* ---- threads: blocks come back while their library ends and its loader ends */
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; static atomic_long made, gone_; static int nt; static long rounds;
struct tmem { struct Life life; atomic_int out; }; struct tb { struct tmem *m; struct tb *next; }; static struct tb *bag; static pthread_mutex_t bl = PTHREAD_MUTEX_INITIALIZER; static atomic_long num = 2;
static void tgive(struct LifeOver *o) { struct MinNode *x, *y; for (x = (struct MinNode *)HD(&o->lo_Lives); (y = (struct MinNode *)SC(x)); x = y) { atomic_fetch_add(&gone_, 1); free(x); } }
#define TCORE(call) do { struct LifeOver o; nl(&o.lo_Lives); nl(&o.lo_Holds); nl(&o.lo_Blocks); pthread_mutex_lock(&lock); call; pthread_mutex_unlock(&lock); tgive(&o); } while (0)
static void *thread(void *x)
{
    unsigned s = (unsigned)(size_t)x * 7919 + 1; long q; struct Life *p = calloc(1, sizeof(struct tmem)); IPTR me = atomic_fetch_add(&num, 2) | 1;
    TCORE(life_Begin(&all, p, me, 0); life_Use(p)); atomic_fetch_add(&made, 1);                   /* the program outlives its libraries here: a block is never used after its right has ended */
    for (q = 0; q < rounds; q++) {
        struct tmem *m = calloc(1, sizeof(*m)); IPTR id = atomic_fetch_add(&num, 2); int k = rand_r(&s) % 4; struct tb *b;
        atomic_fetch_add(&made, 1); TCORE(life_Begin(&all, &m->life, id, 1); life_Holds(&all, &m->life, NULL, me); life_Use(&m->life));
        while (k--) { b = malloc(sizeof(*b)); b->m = m; life_Out(&m->life); pthread_mutex_lock(&bl); b->next = bag; bag = b; pthread_mutex_unlock(&bl); }
        TCORE(life_Unuse(&all, &m->life, 0, &o)); TCORE(life_Ends(&all, id, 0, &o));
        for (k = rand_r(&s) % 4; k--; ) { pthread_mutex_lock(&bl); if ((b = bag)) bag = b->next; pthread_mutex_unlock(&bl); if (b) { struct Life *l = &b->m->life; if (life_Back(l)) TCORE(life_Last(&all, l, &o)); free(b); } }
    }
    return p;
}
int main(int c, char **v)
{
    if (c > 4 && !strcmp(v[1], "judge")) { seed = atoll(v[3]); everyone = v[4][0] == 'O'; nobody = v[4][0] == 'N'; pass = c > 5 && v[5][0] == 'p'; made_ = v[c - 1][0] == 'm'; judged(atol(v[2])); return !!(early | late | never); }
    if (c > 4) { pthread_t t[16]; void *p[16]; int i; struct tb *b; nl(&all); nt = atoi(v[2]); rounds = atol(v[3]); for (i = 0; i < nt; i++) pthread_create(&t[i], 0, thread, (void *)(size_t)(i + atoi(v[4]))); for (i = 0; i < nt; i++) pthread_join(t[i], &p[i]);
        while ((b = bag)) { struct Life *l = &b->m->life; bag = b->next; if (life_Back(l)) TCORE(life_Last(&all, l, &o)); free(b); }
        for (i = 0; i < nt; i++) TCORE(life_Unuse(&all, p[i], 0, &o)); i = made != gone_ || SC(HD(&all)); printf("%s threads %d: %ld memories, %ld given back\n", i ? "NOT" : "ok ", nt, (long)made, (long)gone_); return i; }
    return 2;
}
