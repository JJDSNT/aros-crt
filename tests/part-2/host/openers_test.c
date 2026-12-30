/* Original project material, MIT licence. Who has opened what (rom/lddemon/openers_core.c, branch experiment/openings), word for word, against a referee that is only a
 * table "opened by, and lives". Random orders of loading, opening, missing memory, ends, unloading, loading again at the same address.
 * cc -DCORE='"…/openers_core.c"' openers_test.c    usage: openers_test LIVES STEPS | openers_test cost */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#define OPENERS_TYPES
typedef uintptr_t IPTR; typedef void *APTR; typedef short BOOL; typedef int LONG; enum { FALSE, TRUE };
struct MinNode { struct MinNode *mln_Succ, *mln_Pred; };
struct MinList { struct MinNode *mlh_Head, *mlh_Tail, *mlh_TailPred; };
#include CORE
#define L 6             /* places where a library can be loaded: code and base have the same address each time */
#define P 10            /* programs */
#define N 40000
static struct LDRelation all; static char code[L], base[L];
static struct { int slot, loaded, doubt, told, gone; } m[N]; static int nm;      /* every loading there ever was: m[i] has the name 2 * (i + 1) */
static unsigned char by[N][P + L]; static int at[L];     /* opened by program p, or by the module that is loaded at l */
static IPTR prog[P], run = 1; static long over_, notes, doubts, again;
static void die(const char *w, int i) { printf("WRONG: %s, loading %d\n", w, i); exit(1); }
static int rule(int i) { int k, n = m[i].loaded || m[i].doubt; for (k = 0; k < P + L; k++) n |= by[i][k]; return n; }
static void given(struct LDOver *o)
{
    struct MinNode *n, *x;
    for (n = o->lv_Openers.mlh_Head; (x = n->mln_Succ); n = x) { memset(n, 0xa5, sizeof(struct LDOpener)); free(n); }
    for (n = o->lv_Modules.mlh_Head; (x = n->mln_Succ); n = x) { int i = ((struct LDModule *)n)->lm_Name / 2 - 1; if (rule(i)) die("told too early", i); if (m[i].told++) die("told twice", i); over_++; memset(n, 0xa5, sizeof(struct LDModule)); free(n); }
}
static void judge(void) { int i; for (i = nm > 60 ? nm - 60 : 0; i < nm; i++) { if (openers_Held(&all, 2 * (i + 1)) != !!rule(i)) die(rule(i) ? "held, and not known" : "held by nobody, and kept", i); if (!rule(i) && !m[i].told) die("not told", i); } }
static void ends(IPTR who, int k) { struct LDOver o; int i; for (i = 0; i < nm; i++) by[i][k] = 0; openers_Ends(&all, who, &o); given(&o); }
static void life(int steps)
{
    int s, k, l, i; struct LDModule *x; struct LDOver o;
    openers_Init(&all); nm = 0; memset(m, 0, sizeof m); memset(by, 0, sizeof by); memset(at, 0, sizeof at); for (k = 0; k < P; k++) prog[k] = run += 2;
    for (s = 0; s < steps; s++)
    {
        l = rand() % L; k = rand() % (P + L); x = openers_ByLibrary(&all, &base[l]); if (!!x != !!at[l]) die("a loaded library is not found, or one that is gone", at[l] - 1);
        if (x && x->lm_Name != 2 * (IPTR)at[l]) die("taken for another loading", at[l] - 1);
        if (!at[l] && openers_ByCode(&all, &code[l])) die("one that is gone is found by its code", nm);      /* a loading without a record, at an old address */
        switch (rand() % 8)
        {
        case 0: if (!at[l]) { x = malloc(sizeof *x); openers_Loaded(&all, x, openers_NewName(&all), &code[l]); if (x->lm_Name != 2 * (IPTR)(nm + 1)) die("a name again", nm); x->lm_Library = &base[l]; at[l] = ++nm; m[nm - 1].loaded = 1; m[nm - 1].slot = l; } break;
        case 1: case 2: case 3: case 4:
            if (at[l] && (k < P || (at[k - P] && k - P != l)))
            {
                IPTR who = k < P ? prog[k] : 2 * (IPTR)at[k - P]; struct LDOpener *r = rand() % 60 ? malloc(sizeof *r) : NULL; int had = by[at[l] - 1][k];
                if (openers_Has(&all, x, who) != had) die("an opener is not known", at[l] - 1);
                if (had) again++;
                if (!had) { if (r) { by[at[l] - 1][k] = 1; notes++; } else { m[at[l] - 1].doubt = 1; doubts++; } }
                if (openers_Note(&all, x, who, r) == (had || !r)) die("room taken or not", at[l] - 1);
                if (had) free(r);
            }
            break;
        case 5: if (k < P) { ends(prog[k], k); prog[k] = run += 2; } break;
        default:
            if (at[l])          /* as LDUnload(): the module ends as an opener, then it is loaded no more */
            {
                x = openers_ByCode(&all, &code[l]); if (!x || x->lm_Name != 2 * (IPTR)at[l]) die("not found by its code", at[l] - 1);
                ends(x->lm_Name, P + l); m[at[l] - 1].loaded = 0; openers_Unloaded(&all, x, &o); given(&o); at[l] = 0;
            }
        }
        judge();
    }
    for (l = 0; l < L; l++) if (at[l]) { x = openers_ByCode(&all, &code[l]); ends(x->lm_Name, P + l); m[at[l] - 1].loaded = 0; openers_Unloaded(&all, x, &o); given(&o); at[l] = 0; }
    for (k = 0; k < P; k++) ends(prog[k], k);
    judge();
    { struct LDModule *n, *z; for (n = (void *)all.lr_Modules.mlh_Head; (z = (void *)n->lm_Node.mln_Succ); n = z) { if (!m[n->lm_Name / 2 - 1].doubt) die("stays at the end", n->lm_Name / 2 - 1); free(n); } }
}
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
int main(int argc, char **argv)
{
    if (argc > 1 && !strcmp(argv[1], "cost"))
    {
        int others[] = { 0, 100, 1000, 10000 }, a, i, k; static struct LDModule mm[5]; static struct LDOpener e[50000], mine[5];
        for (a = 0; a < 4; a++)
        {
            double t; struct LDOver o; IPTR who = 1; openers_Init(&all); for (k = 0; k < 5; k++) { openers_Loaded(&all, &mm[k], openers_NewName(&all), &code[k]); mm[k].lm_Library = &mm[k]; }
            for (i = 0; i < others[a]; i++) for (who += 2, k = 0; k < 5; k++) openers_Note(&all, &mm[k], who, &e[i * 5 + k]);
            t = now(); for (i = 0; i < 200000; i++) { who += 2; for (k = 0; k < 5; k++) openers_Note(&all, openers_ByLibrary(&all, &mm[k]), who, &mine[k]); openers_Ends(&all, who, &o); }
            printf("%6d others, 5 libraries each: a program that opens 5 and ends: %.0f ns\n", others[a], (now() - t) / 200000);
        }
        return 0;
    }
    { int i, n = argc > 1 ? atoi(argv[1]) : 1000, s = argc > 2 ? atoi(argv[2]) : 300; for (i = 0; i < n; i++) { srand(i); life(s); } printf("%d lives: %ld entries, %ld openings again, %ld without memory, %ld times held no more, each told once and at the right moment\n", n, notes, again, doubts, over_); }
    return 0;
}
