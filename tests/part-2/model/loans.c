/* Original project material, MIT licence. Three forms of the same thing under one referee: a library's memory stays while somebody may have a block of it. A MODEL; not AROS, no proposal for it.
 *   -DFORM=0  P  part 2 as it is: an artificial owner (TOK_HELD) for each memory, holder and note, a reserve for unknown ones; one memory is noted, at the end of the setup
 *   -DFORM=1  R  P repaired as well as we could: ONE artificial owner for each loading, all memories are its clients; whose code; room for holder and note is there before
 *   -DFORM=2  S  synthesis: lending is part of the account (loan_core.diff on part 1's owner_core.c); no artificial owner, no kind TOK_HELD; whose code; room before
 * P and R use rom/task/owner_core.c of part 1 as it is. "Room before" is only assumed here (an allocation that never fails): the form of the relation is not the question.
 *   -DFORM=2 -DRULE_N   S, and closing the C library gives its memory up (loan_closing.diff on top): it stays only while a borrower lives, also while the library is loaded; the opening that loads the library counts from its beginning
 * usage: loans LIVES [SEED]     random lives, one thread; after each step every memory, all code and the number of accounts are compared with the referee
 *        loans -t MS [SEED]     8 threads; blocks are looked at while somebody may have them; at the end nothing may be left
 * env CASES=letters leaves things in: f missing memory at an opening, r the C library opened again (setup, or in the library's own name), c the same in a client's call, g removal by another, l libraries that open libraries. Default all */
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <time.h>
#include <unistd.h>
#if FORM == 2
#define OCF_LENT_ OCF_LENT
struct OwnerLoan; static void loan_free(struct OwnerLoan *);
#define PLACE_FREELOAN(op, l) loan_free(l)
#endif
#include "owner_place.h"
__thread int locked; static int errors; void bad(const char *w, int l) { if (__atomic_add_fetch(&errors, 1, 5) < 6) printf("   WRONG line %d: %s\n", l, w); }
#define NL 5
#define NP 6
#define NT 3
#define NH 3
static struct OwnerPlace A = { .lock = PTHREAD_MUTEX_INITIALIZER }; static long accounts; static int cases = 0; static __thread int poor; static ULONG ids;
#define ADD(x, n) __atomic_add_fetch(&(x), n, __ATOMIC_SEQ_CST)
#define GET(x) __atomic_load_n(&(x), __ATOMIC_SEQ_CST)
struct lib; struct mem { struct mem *next; int n; };
struct heap { struct OwnerClient c; pthread_mutex_t m; struct lib *lib; struct mem *all; int blocks, closed, gone, lent, wascall; struct TaskOwner *held; struct OwnerClient seen; int unheld, known, freed; };
struct handed { struct TaskOwner *h; struct OwnerClient mod, one; int heaps, off; pthread_mutex_t m; };
struct lib { struct TaskOwner *o; struct Task t; struct OwnerClient last; int code_gone; struct heap *noted; struct unknown *unknown; struct TaskOwner *notedheld; struct handed *hd; };
static void pool_gone(struct heap *x) { struct mem *m; if (GET(x->gone)) bad("memory given back twice", __LINE__); while ((m = x->all)) { x->all = m->next; m->n = -1; free(m); } __atomic_store_n(&x->gone, 1, __ATOMIC_SEQ_CST); }
static struct mem *block_new(struct heap *x) { struct mem *m = calloc(1, sizeof *m); m->n = 77; pthread_mutex_lock(&x->m); m->next = x->all; x->all = m; x->blocks++; pthread_mutex_unlock(&x->m); return m; }
static void block_out(struct heap *x, struct mem *b) { struct mem **p; for (p = &x->all; *p && *p != b; p = &(*p)->next) ; if (*p) { *p = b->next; free(b); } }

#if FORM == 2                                               /* ---- S ---- */
static void loan_free(struct OwnerLoan *l) { ADD(accounts, -1); free(l); }
static struct OwnerLoan *loan_new(void) { ADD(accounts, 1); return calloc(1, sizeof(struct OwnerLoan)); }
static void heap_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct heap *x = (struct heap *)c; if (phase == OCP_GONE) { if (!x->gone) { pool_gone(x); if (owner_Release(&A, c)) bad("released while going", __LINE__); } } else if (phase == OCP_FREE) x->freed = 1; }
static void heap_new(struct lib *l, struct heap *x, struct TaskOwner *caller, int setup) { memset(x, 0, sizeof *x); pthread_mutex_init(&x->m, NULL); x->lib = l; x->c.oc_Function = heap_ends; x->c.oc_Flags = OCF_LENT; owner_Enter(&A, l->o, &x->c); }
/* closed and no block left: the memory goes at once; its entry perhaps later, if the library has ended and a thread of it goes on */
static void heap_done(struct heap *x) { pool_gone(x); if (owner_Release(&A, &x->c)) x->freed = 1; }
#ifdef RULE_N
static void heap_close(struct heap *x) { int d; pthread_mutex_lock(&x->m); x->closed = 1; d = !x->blocks; pthread_mutex_unlock(&x->m); if (d) heap_done(x); else owner_GiveUp(&A, &x->c); }
#else
static void heap_close(struct heap *x) { int d; pthread_mutex_lock(&x->m); x->closed = 1; d = !x->blocks; pthread_mutex_unlock(&x->m); if (d) heap_done(x); }
#endif
static void block_free(struct heap *x, struct mem *b) { int d; pthread_mutex_lock(&x->m); block_out(x, b); d = !--x->blocks && x->closed; pthread_mutex_unlock(&x->m); if (d) heap_done(x); }
static void lib_open(struct lib *l, struct TaskOwner *o) { owner_Lend(&A, l->o, o, loan_new()); }
static void setup_begin(struct lib *l) { } static void setup_end(struct lib *l) { } static void unload_begin(struct lib *l) { }
#else                                                       /* ---- P and R ---- */
struct note; struct holder { struct OwnerClient c; struct TaskOwner *h; struct note *note; int letgo; }; struct note { struct OwnerClient c; struct holder *h; };
static void *room(int size, int mayfail) { if (mayfail && poor) return NULL; ADD(accounts, 1); return calloc(1, size); }
static void unroom(void *p) { ADD(accounts, -1); free(p); }
static void let_go(struct holder *h) { struct note *n = h->note; h->letgo = 1; if (n && owner_Release(&A, &n->c)) { unroom(n); owner_Release(&A, &h->c); } owner_Drop(&A, h->h); }
static void holder_out(struct holder *h) { if (!h->letgo) let_go(h); unroom(h); }
static void holder_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct holder *h = (struct holder *)c; if (phase == OCP_GONE) let_go(h); else if (phase == OCP_FREE) unroom(h); }
static void note_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct note *n = (struct note *)c; if (phase == OCP_END) { if (owner_Release(&A, &n->h->c)) holder_out(n->h); } else if (phase == OCP_FREE) unroom(n); }
static int hold(struct TaskOwner *o, struct TaskOwner *held, int mayfail)
{
    struct OwnerClient *k = owner_Find(&A, o, held, (APTR)2); struct holder *h; struct note *n; if (k) { if (owner_Release(&A, k)) holder_out((struct holder *)k); return 1; }
    h = room(sizeof *h, mayfail); n = room(sizeof *n, mayfail); if (!h || !n) { if (h) unroom(h); if (n) unroom(n); return 0; }
    h->c.oc_Key = h->h = held; h->c.oc_Key2 = (APTR)2; h->c.oc_Function = holder_ends; n->c.oc_Function = note_ends; n->h = h; h->note = n; owner_Hold(&A, held);
    if (!owner_Enter(&A, o, &h->c)) { unroom(h); unroom(n); owner_Drop(&A, held); return 0; }
    if (!owner_Enter(&A, held, &n->c)) { h->note = NULL; unroom(n); if (owner_Release(&A, &h->c)) holder_out(h); }
    return 1;
}
#endif
#if FORM == 0                                               /* ---- P ---- */
struct unknown { struct OwnerClient c; struct TaskOwner *h; };
static void unknown_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct unknown *u = (struct unknown *)c; if (phase == OCP_END) { owner_Release(&A, c); owner_Drop(&A, u->h); } else if (phase == OCP_FREE) free(u); }
static void check(struct heap *x) { if (x->closed && !x->gone && (!x->blocks || (x->unheld && x->known))) { pool_gone(x); if (!x->unheld) { struct TaskOwner *h = x->held; owner_Hold(&A, h); owner_End(&A, h, OCH_OWN); owner_Drop(&A, h); } } }
static void seen_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct heap *x = (struct heap *)((char *)c - offsetof(struct heap, seen)); if (phase == OCP_END) { x->unheld = 1; check(x); } }
static void heap_new(struct lib *l, struct heap *x, struct TaskOwner *caller, int setup)
{
    static struct Task t; struct TaskContextNode *c; memset(x, 0, sizeof *x); pthread_mutex_init(&x->m, NULL); x->lib = l; if (caller) { x->wascall = 1; return; }
    t.id = ++ids; c = owner_Begin(&A, &t, NULL, TOK_HELD); x->seen.oc_Function = seen_ends; x->seen.oc_Flags = OCF_ENDONLY; owner_Enter(&A, c->tcn_Public.tcx_Owner, &x->seen); x->held = owner_Leave(&A, &t, c, TRUE); if (setup) l->noted = x;
}
static void heap_close(struct heap *x) { struct TaskOwner *h = x->held; if (x->closed) return; x->closed = 1; if (x->wascall) { pool_gone(x); return; } check(x); owner_Drop(&A, h); }
static void block_free(struct heap *x, struct mem *b) { block_out(x, b); x->blocks--; check(x); }
static void setup_begin(struct lib *l) { } 
static void setup_end(struct lib *l) { struct unknown *u = calloc(1, sizeof *u); l->notedheld = l->noted->held; l->noted->known = 1; u->c.oc_Function = unknown_ends; u->h = l->notedheld; l->unknown = u; owner_Hold(&A, l->notedheld); }
static void lib_open(struct lib *l, struct TaskOwner *o) { if (o == l->o) return; if (!hold(o, l->notedheld, 1) && l->unknown) { owner_Hold(&A, l->notedheld); if (owner_Enter(&A, l->notedheld, &l->unknown->c)) l->unknown = NULL; else owner_Drop(&A, l->notedheld); } }
static void unload_begin(struct lib *l) { owner_Drop(&A, l->notedheld); if (l->unknown) free(l->unknown); l->unknown = NULL; }
#elif FORM == 1                                             /* ---- R ---- */
static void one_ends(struct OwnerClient *c, ULONG phase, ULONG how) { }
static void hd_check(struct handed *hd, int heaps, int off) { int end; pthread_mutex_lock(&hd->m); hd->heaps += heaps; hd->off |= off; end = hd->off && !hd->heaps && (heaps || off); pthread_mutex_unlock(&hd->m); if (end) owner_End(&A, hd->h, OCH_OWN); }
static void mod_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct handed *hd = (struct handed *)((char *)c - offsetof(struct handed, mod)); if (phase == OCP_END) owner_Release(&A, c); else if (phase == OCP_GONE) { struct TaskOwner *h = hd->h; hd_check(hd, 0, 1); owner_Drop(&A, h); } }
static void setup_begin(struct lib *l) { static __thread struct Task t; struct TaskContextNode *c; struct handed *hd = l->hd; memset(hd, 0, sizeof *hd); pthread_mutex_init(&hd->m, NULL); t.id = ADD(ids, 1); c = owner_Begin(&A, &t, NULL, TOK_HELD); hd->one.oc_Function = one_ends; hd->one.oc_Flags = OCF_ENDONLY; owner_Enter(&A, c->tcn_Public.tcx_Owner, &hd->one); hd->h = owner_Leave(&A, &t, c, TRUE); hd->mod.oc_Function = mod_ends; owner_Enter(&A, l->o, &hd->mod); }
static void setup_end(struct lib *l) { } static void unload_begin(struct lib *l) { }
static void heap_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct heap *x = (struct heap *)c; if (phase == OCP_GONE) { pool_gone(x); if (owner_Release(&A, c)) bad("released while going", __LINE__); } else if (phase == OCP_FREE) x->freed = 1; }
static void heap_new(struct lib *l, struct heap *x, struct TaskOwner *caller, int setup) { memset(x, 0, sizeof *x); pthread_mutex_init(&x->m, NULL); x->lib = l; x->c.oc_Function = heap_ends; hd_check(l->hd, 1, 0); owner_Enter(&A, l->hd->h, &x->c); }
static void heap_done(struct heap *x) { struct handed *hd = x->lib->hd; struct TaskOwner *h = hd->h; owner_Hold(&A, h); if (owner_Release(&A, &x->c)) { pool_gone(x); x->freed = 1; hd_check(hd, -1, 0); } owner_Drop(&A, h); }
static void heap_close(struct heap *x) { int d; pthread_mutex_lock(&x->m); x->closed = 1; d = !x->blocks; pthread_mutex_unlock(&x->m); if (d) heap_done(x); }
static void block_free(struct heap *x, struct mem *b) { int d; pthread_mutex_lock(&x->m); block_out(x, b); d = !--x->blocks && x->closed; pthread_mutex_unlock(&x->m); if (d) heap_done(x); }
static void lib_open(struct lib *l, struct TaskOwner *o) { if (o != l->o) hold(o, l->hd->h, 0); }
#endif
/* ---- common ---- */
static void last_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct lib *l = (struct lib *)((char *)c - offsetof(struct lib, last)); if (phase == OCP_END) owner_Release(&A, c); else if (phase == OCP_FREE) __atomic_store_n(&l->code_gone, 1, __ATOMIC_SEQ_CST); }
static void lib_load(struct lib *l, struct heap *h, int again, struct TaskOwner *opener)
{
    struct TaskContextNode *c; struct handed *hd = l->hd; memset(l, 0, sizeof *l); l->hd = hd; l->t.id = ADD(ids, 1); c = owner_Begin(&A, &l->t, NULL, TOK_MODULE); l->o = c->tcn_Public.tcx_Owner; l->last.oc_Function = last_ends; l->last.oc_Flags = OCF_LAST; owner_Enter(&A, l->o, &l->last);
    setup_begin(l); if (opener) lib_open(l, opener); heap_new(l, h, NULL, 1); if (again) { block_new(h); heap_close(h); heap_new(l, h + 1, NULL, 1); } owner_Leave(&A, &l->t, c, TRUE); setup_end(l);
}
static void lib_unload(struct lib *l, struct heap *h, int n) { int k; for (k = 0; k < n; k++) if (!h[k].closed) heap_close(&h[k]); unload_begin(l); owner_End(&A, l->o, OCH_OWN); owner_Drop(&A, l->o); }

/* ---- one thread, with the referee ---- */
static struct lib L[NL]; static struct heap H[NL][NH]; static struct handed HD[NL]; static struct Task PT[NP], TT[NL + NP][NT]; static struct TaskContextNode *PC[NP], *TC[NL + NP][NT];
static int there[NL + NP], mainw[NL + NP], thr[NL + NP], opened[NL + NP][NL], nh[NL]; static long steps, why, late, early, codew, acctw, never; static unsigned rnd; static int R(int n) { rnd = rnd * 1103515245 + 12345; return (rnd >> 16) % n; }
#define ALIVE(q) (there[q] && (mainw[q] || thr[q]))
static struct TaskOwner *OWNER(int q) { return q < NL ? L[q].o : PC[q - NL]->tcn_Public.tcx_Owner; }
static struct TaskOwner *po[NP];
#if FORM == 2       /* what has to hold inside of the account between two calls */
static long inner;
static void inside(struct TaskOwner *o, int workers)
{
    struct MinNode *n; ULONG k = 0; inner++;
    for (n = o->to_Out.mlh_Head; n->mln_Succ; n = n->mln_Succ, k++) { struct OwnerLoan *l = (struct OwnerLoan *)n; struct MinNode *m = &l->ol_In; if (l->ol_Lender != o) bad("loan of another lender", __LINE__); if (m->mln_Succ->mln_Pred != m || m->mln_Pred->mln_Succ != m) bad("loan not with a borrower", __LINE__); }
    if (k != o->to_Borrowers) bad("borrowers miscounted", __LINE__);
    if ((o->to_Settled == TOL_NO) != (o->to_Holders > 0)) bad("settled while somebody works", __LINE__);
    if (o->to_Settled == TOL_WAITS && (!o->to_Borrowers || !o->to_Lent.mlh_Head->mln_Succ)) bad("waits for nobody or for nothing", __LINE__);
    if (o->to_Settled == TOL_GOES) bad("a record that goes is still there", __LINE__);
    if (o->to_Settled && o->to_In.mlh_Head->mln_Succ) bad("borrows after its second end", __LINE__);
}
#endif
#ifdef RULE_N
#define RULE 1
#else
#define RULE 0
#endif
static int dry[NL][NH];       /* closed, and there was a moment when nobody who had opened the library lived */
static void compare(void)
{
    int i, k, q, want = 0; steps++;
    for (i = 0; i < NL; i++) if (there[i]) { int held = mainw[i] || (FORM && thr[i]), left = 0;     /* P: a library's own thread keeps the memory by its own base, which is not modelled. Not held against P */
        for (q = 0; q < NL + NP; q++) held |= opened[q][i] && ALIVE(q);
        if (L[i].code_gone != !ALIVE(i)) codew++;
        for (k = 0; k < nh[i]; k++) { struct heap *x = &H[i][k]; int gone; if (RULE && x->closed) { int b = 0; for (q = 0; q < NL + NP; q++) b |= opened[q][i] && ALIVE(q) && q != i; dry[i][k] |= !b; } gone = (x->closed && !x->blocks) || !held || dry[i][k]; if (x->gone && !gone) { early++; } if (!x->gone && gone) late++; left |= !gone; }
#if FORM == 2
        { int out = 0; for (q = 0; q < NL + NP; q++) out |= opened[q][i] && ALIVE(q) && q != i; if (ALIVE(i) || (left && out)) inside(L[i].o, 0); }
#endif
        if (ALIVE(i) || left) for (q = 0; q < NL + NP; q++) want += opened[q][i] && ALIVE(q) && q != i; }
#if FORM == 2
    for (q = NL; q < NL + NP; q++) if (ALIVE(q)) inside(po[q - NL], 0);
#endif
    if (FORM && accounts != want * (FORM == 1 ? 2 : 1)) { int w = 0; acctw++; for (q = 0; q < NL + NP; q++) w |= there[q] && !mainw[q] && thr[q]; why += w && accounts > want * (FORM == 1 ? 2 : 1); }
}
static void leave(int q, int t) { if (!TC[q][t]) return; owner_Leave(&A, &TT[q][t], TC[q][t], FALSE); TC[q][t] = NULL; thr[q]--; }
static void quit(int p, int foreign) { int q = NL + p; if (!mainw[q]) return; if (foreign) { PT[p].context = NULL; owner_TaskGone(&A, &PT[p], PT[p].id); } else owner_Leave(&A, &PT[p], PC[p], FALSE); mainw[q] = 0; }
static void unload(int i) { if (!mainw[i]) return; lib_unload(&L[i], H[i], nh[i]); mainw[i] = 0; }
static void life(unsigned seed)
{
    memset(dry, 0, sizeof dry);
    int s, i, q, k, t; rnd = seed * 7919; memset(there, 0, sizeof there); memset(mainw, 0, sizeof mainw); memset(thr, 0, sizeof thr); memset(opened, 0, sizeof opened); memset(TC, 0, sizeof TC); memset(nh, 0, sizeof nh);
    for (s = 0; s < 110; s++) {
        i = R(NL); q = NL + R(NP); t = R(NT); poor = 0;
        switch (R(13)) {
        case 0: if (!there[i]) { int a = (cases & 2) && !R(3); L[i].hd = &HD[i]; lib_load(&L[i], H[i], a, RULE && mainw[q] && R(2) ? (opened[q][i] = 1, po[q - NL]) : NULL); nh[i] = 1 + a; there[i] = mainw[i] = 1; } break;
        case 1: if (!there[q]) { PT[q - NL].context = NULL; PT[q - NL].id = ++ids; PC[q - NL] = owner_Begin(&A, &PT[q - NL], NULL, TOK_RUN); po[q - NL] = PC[q - NL]->tcn_Public.tcx_Owner; there[q] = mainw[q] = 1; } break;
        case 2: case 3: case 4: if (mainw[i] && mainw[q]) { poor = (cases & 1) && !R(6); lib_open(&L[i], po[q - NL]); opened[q][i] = 1; } break;
        case 5: k = R(NL); if ((cases & 16) && k != i && mainw[i] && mainw[k]) { lib_open(&L[i], L[k].o); opened[k][i] = 1; } break;
        case 6: case 7: if (mainw[i] && !H[i][nh[i] - 1].closed) block_new(&H[i][nh[i] - 1]); break;
        case 8: k = R(NH); if (there[i] && k < nh[i] && !H[i][k].gone && H[i][k].blocks) block_free(&H[i][k], H[i][k].all); break;
        case 9: k = R(2) ? i : q; if (mainw[k] && !TC[k][t]) { TT[k][t].context = NULL; TT[k][t].id = ++ids; TC[k][t] = owner_Begin(&A, &TT[k][t], k < NL ? L[k].o : po[k - NL], 0); thr[k]++; } break;
        case 10: leave(R(2) ? i : q, t); break;
        case 11: if (mainw[i] && nh[i] < NH && (cases & 6)) { int c = (cases & 4) && mainw[q] && opened[q][i] && (R(2) || !(cases & 2)); if (!c && !(cases & 2)) break; heap_close(&H[i][nh[i] - 1]); heap_new(&L[i], &H[i][nh[i]], c ? po[q - NL] : NULL, 0); nh[i]++; } break;
        case 12: if (R(2)) unload(i); else quit(q - NL, (cases & 8) && R(2)); }
        compare();
    }
    for (k = 0; k < NP; k++) quit(k, 0); for (i = 0; i < NL; i++) unload(i); for (q = 0; q < NL + NP; q++) for (t = 0; t < NT; t++) leave(q, t); compare();
    for (i = 0; i < NL; i++) for (k = 0; k < nh[i]; k++) if (!H[i][k].gone) { never++; while (H[i][k].all) block_free(&H[i][k], H[i][k].all); }
    if (FORM && (accounts || A.blocks)) bad("accounts left", __LINE__); accounts = 0; A.blocks = 0; owner_Init(&A.table);
}
/* ---- threads ---- */
struct tlib { pthread_mutex_t m; struct lib *l; struct heap *h; int nh, open; }; static struct tlib TL[4]; static int stop; static long nopen, nload, nlook, nforeign, nagain;
struct old { struct lib *l; struct heap *h; struct handed *hd; struct old *next; }; static struct old *olds; static pthread_mutex_t om = PTHREAD_MUTEX_INITIALIZER;
static void tload(struct tlib *T, unsigned *r) { T->l = calloc(1, sizeof *T->l); T->h = calloc(NH, sizeof *T->h); T->l->hd = calloc(1, sizeof(struct handed)); T->nh = 1 + !(rand_r(r) % 3); lib_load(T->l, T->h, T->nh - 1, NULL); T->open = 0; ADD(nload, 1); }
static void tunload(struct tlib *T) { struct old *o = malloc(sizeof *o); lib_unload(T->l, T->h, T->nh); o->l = T->l; o->h = T->h; o->hd = T->l->hd; pthread_mutex_lock(&om); o->next = olds; olds = o; pthread_mutex_unlock(&om); T->l = NULL; }
static void *worker(void *v)
{
    unsigned r = (unsigned)(long)v; struct Task me, tt;
    while (!GET(stop)) {
        struct TaskContextNode *c, *tc = NULL; struct mem *b[6]; struct heap *bh[6]; int n = 0, k, i; me.context = NULL; me.id = ADD(ids, 1); c = owner_Begin(&A, &me, NULL, TOK_RUN);
        for (k = 0; k < 6; k++) { struct tlib *T = &TL[rand_r(&r) % 4]; pthread_mutex_lock(&T->m); if (!T->l) tload(T, &r); T->open++; pthread_mutex_unlock(&T->m);
            lib_open(T->l, c->tcn_Public.tcx_Owner); ADD(nopen, 1);
            pthread_mutex_lock(&T->m); if (T->nh < NH && !(rand_r(&r) % 4)) { heap_close(&T->h[T->nh - 1]); heap_new(T->l, &T->h[T->nh], c->tcn_Public.tcx_Owner, 0); T->nh++; ADD(nagain, 1); }
            if (!(rand_r(&r) % 3)) { bh[n] = &T->h[T->nh - 1]; b[n] = block_new(bh[n]); n++; } pthread_mutex_unlock(&T->m);
            pthread_mutex_lock(&T->m); if (!--T->open && rand_r(&r) % 2) tunload(T); pthread_mutex_unlock(&T->m);
            for (i = 0; i < n; i++) { ADD(nlook, 1); if (GET(bh[i]->gone) || b[i]->n != 77) bad("block gone while somebody has it", __LINE__); }
            if (n && !(rand_r(&r) % 4)) { n--; block_free(bh[n], b[n]); } }
        if (rand_r(&r) % 2) { tt.context = NULL; tt.id = ADD(ids, 1); tc = owner_Begin(&A, &tt, c->tcn_Public.tcx_Owner, 0); }
        if (rand_r(&r) % 3) owner_Leave(&A, &me, c, FALSE); else { owner_TaskGone(&A, &me, me.id); ADD(nforeign, 1); }
        if (tc) { for (i = 0; i < n; i++) if (GET(bh[i]->gone) || b[i]->n != 77) bad("block gone while a thread goes on", __LINE__); owner_Leave(&A, &tt, tc, FALSE); }
    }
    return NULL;
}
int main(int c, char **v)
{
    const char *e = getenv("CASES"); int i, k; static const char N[] = "PRS"; owner_Init(&A.table); for (e = e ? e : "frcgl"; *e; e++) cases |= *e == 'f' ? 1 : *e == 'r' ? 2 : *e == 'c' ? 4 : *e == 'g' ? 8 : *e == 'l' ? 16 : 0;
    if (c > 2 && !strcmp(v[1], "-t")) {
        pthread_t t[8]; for (i = 0; i < 4; i++) pthread_mutex_init(&TL[i].m, NULL); for (i = 0; i < 8; i++) pthread_create(&t[i], NULL, worker, (void *)(long)(i + 1 + (c > 3 ? atoi(v[3]) * 100 : 0))); usleep(atoi(v[2]) * 1000); ADD(stop, 1); for (i = 0; i < 8; i++) pthread_join(t[i], NULL);
        for (i = 0; i < 4; i++) if (TL[i].l) tunload(&TL[i]); { struct old *o; long left = 0, code = 0; for (o = olds; o; o = o->next) { code += !o->l->code_gone; for (k = 0; k < NH; k++) left += o->h[k].lib && !o->h[k].gone; }
        printf("   %c, 8 threads: %ld openings, %ld loadings, %ld reopened in a call, %ld runs removed by others, %ld looks; memories left %ld, code left %ld, accounts %ld, records %ld, errors %d\n", N[FORM], nopen, nload, nagain, nforeign, nlook, left, code, accounts, A.blocks, errors);
        while ((o = olds)) { olds = o->next; free(o->l); free(o->h); free(o->hd); free(o); } return errors || left || code || accounts || A.blocks; } }
    k = c > 1 ? atoi(v[1]) : 1000; for (i = 0; i < k; i++) life((c > 2 ? atoi(v[2]) : 1) + i);
#if FORM == 2
    printf("   S: rules inside of the account looked at %ld times\n", inner);
#endif
    printf("   %c, cases %-5s, %d lives, %ld steps: memory gone too early %ld, too late %ld, never back %ld; code wrong %ld; accounts wrong %ld (%ld: too many, and a holder has ended while threads of it go on); errors %d\n", N[FORM], getenv("CASES") ? getenv("CASES") : "all", k, steps, early, late, never, codew, acctw, why, errors); return early || late || never || codew || acctw || errors;
}
