/* Original project material, MIT licence. How many ends has a library, and does TOK_HELD follow from it? A MODEL; no AROS, no proposal.
 * One script of random lives is played by
 *   REF   rom/task/owner_core.c of part 1, compiled as it is, with TOK_HELD, and the holder and its note as in lddemon.c
 *   ONE   one record for each library, with two counts: who works in its name, and who may have what it handed out
 * After each step is compared: which code may go, which memory has gone, how many accounts are left.
 * usage: ends LIVES [SEED [VARIANT]]    VARIANT, wrong on purpose or simpler:
 *   1 the core of part 1 WITHOUT TOK_HELD: openers simply hold the library's owner    2 ONE, but code and memory go together ("two ends")
 *   3 ONE, a holder lets go only when its own memory has gone too                     4 ONE, the last free() does not release the holders
 *   5 as 0, and a library may close its memory and begin another while it stays loaded: where the two are NOT the same.
 *     CORRECTED: REF is not faithful here. lddemon looks for one memory only, at the end of the setup, and holds it until unloading. See reopen.c and again.c
 * build: owner_core.c, owner_core.h and tests/part-1/host/owner_place.h in D, task.h in D/resources; gcc -std=gnu11 -O1 -ID -I../../part-1/host/stubs ends.c D/owner_core.c */
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "owner_place.h"
__thread int locked; static int errors; void bad(const char *w, int l) { if (errors++ < 5) printf("   WRONG line %d: %s\n", l, w); }
#define NL 5
#define NP 6
#define NT 4
#define NH 3
static struct OwnerPlace A = { .lock = PTHREAD_MUTEX_INITIALIZER }; static int variant, accounts;
/* ---- REF ---- */
struct heap { struct TaskOwner *held; struct OwnerClient seen; int blocks, closed, unheld, gone; };
struct side { struct TaskOwner *o; struct Task t; struct TaskContextNode *c; struct OwnerClient last; struct Task w[NT]; struct TaskContextNode *wc[NT]; int code_gone; struct heap h[NH]; };
static struct side L[NL], P[NP];
struct note; struct holder { struct OwnerClient c; struct TaskOwner *handed; struct note *note; int letgo; }; struct note { struct OwnerClient c; struct holder *h; };
static void let_go(struct holder *h) { struct note *n = h->note; h->letgo = 1; if (n && owner_Release(&A, &n->c)) { free(n); owner_Release(&A, &h->c); } owner_Drop(&A, h->handed); }
static void holder_out(struct holder *h) { if (!h->letgo) let_go(h); accounts--; free(h); }
static void holder_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct holder *h = (struct holder *)c; if (phase == OCP_GONE) let_go(h); else if (phase == OCP_FREE) { accounts--; free(h); } }
static void note_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct note *n = (struct note *)c; if (phase == OCP_END) { if (owner_Release(&A, &n->h->c)) holder_out(n->h); } else if (phase == OCP_FREE) free(n); }
static void ref_open(struct TaskOwner *o, struct heap *x)
{
    struct holder *h; struct note *n; struct OwnerClient *k = owner_Find(&A, o, x->held, (APTR)2); if (k) { if (owner_Release(&A, k)) holder_out((struct holder *)k); return; }
    h = calloc(1, sizeof *h); n = calloc(1, sizeof *n); h->c.oc_Key = h->handed = x->held; h->c.oc_Key2 = (APTR)2; h->c.oc_Function = holder_ends; n->c.oc_Function = note_ends; n->h = h; h->note = n; accounts++;
    owner_Hold(&A, x->held); if (!owner_Enter(&A, o, &h->c)) { accounts--; free(h); free(n); owner_Drop(&A, x->held); return; }
    if (!owner_Enter(&A, x->held, &n->c)) { h->note = NULL; free(n); if (owner_Release(&A, &h->c)) holder_out(h); }
}
static void heap_check(struct heap *x) { if (x->closed && !x->gone && (!x->blocks || x->unheld)) { x->gone = 1; if (!x->unheld) { owner_Hold(&A, x->held); owner_End(&A, x->held, OCH_OWN); owner_Drop(&A, x->held); } } }
static void heap_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct heap *x = (struct heap *)((char *)c - offsetof(struct heap, seen)); if (phase == OCP_END) { x->unheld = 1; heap_check(x); } }
static void ref_heap(struct side *l, int k) { struct heap *x = &l->h[k]; struct TaskContextNode *c = owner_Begin(&A, &l->t, NULL, TOK_HELD); memset(x, 0, sizeof *x); x->seen.oc_Function = heap_ends; x->seen.oc_Flags = OCF_ENDONLY; owner_Enter(&A, c->tcn_Public.tcx_Owner, &x->seen); x->held = owner_Leave(&A, &l->t, c, TRUE); }
static void ref_close(struct heap *x) { if (x->closed || !x->held) return; x->closed = 1; { struct TaskOwner *h = x->held; heap_check(x); owner_Drop(&A, h); } }
static void last_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct side *s = (struct side *)((char *)c - offsetof(struct side, last)); if (phase == OCP_END) owner_Release(&A, c); else if (phase == OCP_FREE) s->code_gone = 1; }
static void ref_born(struct side *s, ULONG kind) { static ULONG id; memset(s, 0, sizeof *s); s->t.id = ++id; s->c = owner_Begin(&A, &s->t, NULL, kind); s->o = s->c->tcn_Public.tcx_Owner; s->last.oc_Function = last_ends; s->last.oc_Flags = OCF_LAST; owner_Enter(&A, s->o, &s->last); if (kind == TOK_MODULE) owner_Leave(&A, &s->t, s->c, TRUE); }
/* variant 1: the opener holds the library's owner itself; memory is a client of it that is released with OCP_GONE */
struct plainhold { struct OwnerClient c; struct TaskOwner *l; }; static void plain_ends(struct OwnerClient *c, ULONG phase, ULONG how) { if (phase == OCP_GONE) owner_Drop(&A, ((struct plainhold *)c)->l); else if (phase == OCP_FREE) { accounts--; free(c); } }
static void ref1_open(struct TaskOwner *o, struct side *l) { struct plainhold *h; struct OwnerClient *k = owner_Find(&A, o, l->o, (APTR)3); if (k) { owner_Release(&A, k); return; } h = calloc(1, sizeof *h); h->c.oc_Key = h->l = l->o; h->c.oc_Key2 = (APTR)3; h->c.oc_Function = plain_ends; owner_Hold(&A, l->o); if (owner_Enter(&A, o, &h->c)) { accounts++; owner_Release(&A, &h->c); } else { owner_Drop(&A, l->o); free(h); } }
/* ---- ONE ---- */
struct one; struct pr { struct pr *next; struct one *who, *lib; }; static struct pr *pairs; static int oneacc;
struct one { int there, ended, workers, code_gone, blocks[NH], used[NH], closed[NH], gone[NH]; }; static struct one l1[NL], p1[NP];
static int holders(struct one *l) { struct pr *p; int n = 0; for (p = pairs; p; p = p->next) n += p->lib == l; return n; }
static void one_check(struct one *x);
static void unpair(struct one *who, struct one *lib) { struct pr **p, *q; for (p = &pairs; (q = *p); ) if ((!who || q->who == who) && (!lib || q->lib == lib)) { struct one *l = q->lib; *p = q->next; free(q); oneacc--; if (!lib) { one_check(l); p = &pairs; } } else p = &q->next; }
static int all_gone(struct one *x) { int k; for (k = 0; k < NH; k++) if (x->used[k] && !x->gone[k]) return 0; return 1; }
static void one_check(struct one *x)
{
    int k, was = all_gone(x); if (!x->there) return;
    for (k = 0; k < NH; k++) if (x->used[k] && x->closed[k] && !x->gone[k] && (!x->blocks[k] || (x->ended && !holders(x)))) x->gone[k] = 1;   /* the library itself may have it as long as it is loaded */
    if (all_gone(x) && !was && x->ended && variant != 4) unpair(NULL, x);
    if (x->ended && !x->workers && !x->code_gone && (variant != 2 || all_gone(x))) { x->code_gone = 1; if (variant != 3) unpair(x, NULL); }
    if (variant == 3 && x->code_gone && all_gone(x)) unpair(x, NULL);
}
static void one_open(struct one *w, struct one *l) { struct pr *p; for (p = pairs; p; p = p->next) if (p->who == w && p->lib == l) return; p = malloc(sizeof *p); p->who = w; p->lib = l; p->next = pairs; pairs = p; oneacc++; }

static int R(int n) { return rand() % n; }
static long accmore, accwhy; static long steps, codelate, codeearly, memlate, memearly, acc, left;
static void compare(void)
{
    int i, k, a = 0; steps++;
    for (i = 0; i < NL; i++) if (l1[i].there) { if (l1[i].code_gone != L[i].code_gone) *(l1[i].code_gone ? &codeearly : &codelate) += 1; for (k = 0; k < NH; k++) if (l1[i].used[k] && l1[i].gone[k] != L[i].h[k].gone) *(l1[i].gone[k] ? &memearly : &memlate) += 1; }
    if (accounts != oneacc) { int w = 0; a = 1; if (accounts > oneacc) accmore++; for (i = 0; i < NP; i++) w |= p1[i].there && p1[i].ended && p1[i].workers; for (i = 0; i < NL; i++) w |= l1[i].there && l1[i].ended && l1[i].workers; accwhy += w; } acc += a;
}
static void unload(int i) { int k; if (!l1[i].there || l1[i].ended) return; for (k = 0; k < NH; k++) if (l1[i].used[k]) { if (variant != 1) ref_close(&L[i].h[k]); l1[i].closed[k] = 1; } owner_End(&A, L[i].o, OCH_OWN); owner_Drop(&A, L[i].o); l1[i].ended = 1; one_check(&l1[i]); }
static void quit(int i) { if (!p1[i].there || p1[i].ended) return; owner_Leave(&A, &P[i].t, P[i].c, FALSE); p1[i].ended = 1; one_check(&p1[i]); }
static void leave(struct side *s, struct one *x, int t) { if (!s->wc[t]) return; owner_Leave(&A, &s->w[t], s->wc[t], FALSE); s->wc[t] = NULL; x->workers--; one_check(x); }
static void life(unsigned seed)
{
    int s, i, j, k, t; srand(seed); memset(l1, 0, sizeof l1); memset(p1, 0, sizeof p1); memset(L, 0, sizeof L); memset(P, 0, sizeof P);
    for (s = 0; s < 120; s++) {
        i = R(NL); j = R(NP); t = R(NT);
        switch (R(12)) {
        case 0: if (!l1[i].there) { ref_born(&L[i], TOK_MODULE); if (variant != 1) ref_heap(&L[i], 0); l1[i].there = l1[i].used[0] = 1; } break;
        case 1: if (!p1[j].there) { ref_born(&P[j], TOK_RUN); p1[j].there = 1; } break;
        case 2: case 3: case 4: if (l1[i].there && !l1[i].ended && p1[j].there && !p1[j].ended) { if (variant == 1) ref1_open(P[j].o, &L[i]); else for (k = 0; k < NH; k++) if (l1[i].used[k] && !l1[i].closed[k]) ref_open(P[j].o, &L[i].h[k]); one_open(&p1[j], &l1[i]); } break;
        case 5: k = R(NL); if (k != i && l1[i].there && !l1[i].ended && l1[k].there && !l1[k].ended) { int h; if (variant == 1) ref1_open(L[k].o, &L[i]); else for (h = 0; h < NH; h++) if (l1[i].used[h] && !l1[i].closed[h]) ref_open(L[k].o, &L[i].h[h]); one_open(&l1[k], &l1[i]); } break;
        case 6: case 7: for (k = NH - 1; k > 0 && !l1[i].used[k]; k--) ; if (l1[i].there && !l1[i].ended && !l1[i].closed[k]) { L[i].h[k].blocks++; l1[i].blocks[k]++; } break;
        case 8: k = R(NH); if (l1[i].there && l1[i].used[k] && !l1[i].gone[k] && l1[i].blocks[k] && (variant == 1 || !L[i].h[k].gone)) { l1[i].blocks[k]--; L[i].h[k].blocks--; if (variant != 1) heap_check(&L[i].h[k]); one_check(&l1[i]); } break;
        case 9: if (R(2)) { if (l1[i].there && !l1[i].ended && !L[i].wc[t]) { L[i].w[t].id = 100000 + s; L[i].wc[t] = owner_Begin(&A, &L[i].w[t], L[i].o, 0); l1[i].workers++; } } else if (p1[j].there && !p1[j].ended && !P[j].wc[t]) { P[j].w[t].id = 100000 + s; P[j].wc[t] = owner_Begin(&A, &P[j].w[t], P[j].o, 0); p1[j].workers++; } break;
        case 10: if (R(2)) leave(&L[i], &l1[i], t); else leave(&P[j], &p1[j], t); break;
        case 11: if (variant == 5 && !R(2)) { for (k = 0; k < NH && l1[i].used[k]; k++) ; if (l1[i].there && !l1[i].ended && k && k < NH) { ref_close(&L[i].h[k - 1]); l1[i].closed[k - 1] = 1; ref_heap(&L[i], k); l1[i].used[k] = 1; one_check(&l1[i]); } } else if (R(2)) unload(i); else quit(j); }
        compare();
    }
    for (j = 0; j < NP; j++) quit(j); for (i = 0; i < NL; i++) unload(i); for (i = 0; i < NL; i++) for (t = 0; t < NT; t++) leave(&L[i], &l1[i], t); for (j = 0; j < NP; j++) for (t = 0; t < NT; t++) leave(&P[j], &p1[j], t); compare();
    for (i = 0; i < NL; i++) for (k = 0; k < NH; k++) left += l1[i].used[k] && !l1[i].gone[k]; while (pairs) { struct pr *q = pairs; pairs = q->next; free(q); } if (oneacc && variant < 2) bad("accounts left in ONE", __LINE__); oneacc = 0;
    if (accounts || A.blocks) bad("something left in REF", __LINE__); accounts = 0; A.blocks = 0;
}
int main(int c, char **v)
{
    int n = c > 1 ? atoi(v[1]) : 1000, i, seed = c > 2 ? atoi(v[2]) : 1; variant = c > 3 ? atoi(v[3]) : 0; owner_Init(&A.table); for (i = 0; i < n; i++) life(seed + i);
    if (variant == 1) { printf("   variant 1, %d lives: the library's code goes LATER than with TOK_HELD at %ld of %ld steps, earlier at %ld\n", n, codeearly, steps, codelate); return 0; }
    printf("   variant %d, %d lives, %ld comparisons: code late %ld, early %ld; memory late %ld, early %ld; accounts differ %ld (more in REF %ld; a holder had ended and threads of it went on %ld); never back %ld; errors %d\n", variant, n, steps, codelate, codeearly, memlate, memearly, acc, accmore, accwhy, left, errors);
    return variant == 0 && (codelate || codeearly || memlate || memearly || acc != accmore || acc != accwhy || left || errors);
}
