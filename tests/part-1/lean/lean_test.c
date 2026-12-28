/* Original project material, MIT licence. The model lean.h beside the core of part 1 (rom/task/owner_core.c, compiled as it is).
 * usage: lean_test same LIVES [SEED [FAULT]]   random lives, one script played by both: every call and its order compared
 *        lean_test race SECONDS [FAULT]        threads; the room is given back once, after the last use
 * build: put owner_core.c, owner_core.h (rom/task) and ../host/owner_place.h into a directory D, rom/task/task.h into D/resources, then
 *        gcc -std=gnu11 -O1 -fno-strict-aliasing -ID -I../host/stubs -I. lean_test.c D/owner_core.c -lpthread          faults 1 to 4: lean_fault in lean.h, 5 here
 *        leancost.c, for m68k: the same with an EMPTY owner_place.h, and lean.h and leancost.c in D too */
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stddef.h>
#include <time.h>
#include "owner_place.h"
#include "lean.h"
__thread int locked; static atomic_int errors; void bad(const char *w, int l) { if (atomic_fetch_add(&errors, 1) < 5) printf("   WRONG line %d: %s\n", l, w); }
#define CHECK(x) do { if (!(x)) bad(#x, __LINE__); } while (0)
static struct OwnerPlace A = { .lock = PTHREAD_MUTEX_INITIALIZER }, B = { .lock = PTHREAD_MUTEX_INITIALIZER };
static char text[2][1 << 16]; static size_t len[2]; static int side;
static void say(const char *f, ...) { va_list v; va_start(v, f); len[side] += vsnprintf(text[side] + len[side], sizeof text[0] - len[side], f, v); va_end(v); if (len[side] > sizeof text[0] - 200) len[side] = sizeof text[0] - 200; }
struct cl { struct OwnerClient c; int id, side, out; };
static void hears(struct OwnerClient *c, ULONG phase, ULONG how) { struct cl *k = (struct cl *)c; if (k->side != side) bad("side", __LINE__); say(" %d:%d%s", k->id, (int)phase, phase == OCP_END && how ? "f" : ""); if (phase == OCP_FREE || (phase == OCP_END && c->oc_Flags & OCF_ENDONLY)) free(k); }
/* the room of a run, as the stack block of RunCommand() would be */
struct block { struct LeanOwner o; struct LeanContext c; int task; }; static long blocks; static int standing = -1, leaked, own_block;     /* OWN=1 in the environment: a block of its own beside the stack, not at its end */
static void block_free(struct block *b) { blocks--; memset(b, 0xdd, sizeof *b); free(b); }
static void room(struct LeanOwner *o, ULONG self) { struct block *b = (struct block *)o; if (own_block) { block_free(b); return; } if (standing >= 0 && standing == b->task && !self) bad("the task stands on this block", __LINE__); if (self && standing == b->task) { leaked++; blocks--; free(b); return; } block_free(b); }

#define NT 3
#define NO 24
#define NC 40
struct own { struct TaskOwner *a; struct LeanOwner *b; int holds, open; };
struct ctx { struct TaskContextNode *a; struct LeanContext *b; int own, o; struct block *room; };
static void life(unsigned seed)
{
    struct Task ta[NT], tb[NT]; struct own O[NO] = { { 0 } }; struct ctx C[NT][8]; int depth[NT] = { 0 }, gone[NT] = { 0 }, no = 0, nc = 0, i, step; struct cl *ka[NC], *kb[NC]; int kopen[NC] = { 0 }; struct TaskOwner *oa; void *joined[64]; int nj = 0;
    static ULONG ids; memset(ta, 0, sizeof ta); memset(tb, 0, sizeof tb); for (i = 0; i < NT; i++) ta[i].id = tb[i].id = ++ids; len[0] = len[1] = 0; srand(seed);
    for (step = 0; step < 60; step++) {
        int t = rand() % NT, op = rand() % 16, k = no ? rand() % no : 0, live = no && O[k].holds > 0; if (gone[t]) continue;
        say("\n%d", op); side = 0;
        if (op < 3 && no < NO && depth[t] < 7) {                             /* a run of its own */
            struct ctx *x = &C[t][depth[t]++]; struct block *b = calloc(1, sizeof *b); blocks++; b->task = t; x->own = 1; x->o = no; x->room = b; ULONG kind = rand() % 3;
            x->a = owner_Begin(&A, &ta[t], NULL, kind); oa = x->a->tcn_Public.tcx_Owner; O[no].a = oa; lean_Make(&b->o, kind, room); CHECK(lean_Begin(&B, &tb[t], &b->c, &b->o, TRUE)); x->b = &b->c; O[no].b = &b->o; O[no].open = 1; no++;
        } else if (op == 3 && live && depth[t] < 7) {                        /* a thread joins */
            struct ctx *x = &C[t][depth[t]]; struct LeanContext *c = calloc(1, sizeof *c); BOOL ok; if (nj < 64) joined[nj++] = c; else { free(c); continue; }
            x->a = owner_Begin(&A, &ta[t], O[k].a, 0); ok = lean_Begin(&B, &tb[t], c, O[k].b, FALSE); CHECK(ok == (x->a != NULL)); if (ok) { x->own = 0; x->o = k; x->b = c; x->room = NULL; depth[t]++; }
        } else if (op == 4 && no) {                                          /* hold: only by who works for it, or holds it */
            int works = 0, d, u; for (u = 0; u < NT; u++) for (d = 0; d < depth[u]; d++) works |= C[u][d].o == k; if (works || live) { owner_Hold(&A, O[k].a); lean_Hold(&B, O[k].b); O[k].holds++; }
        } else if (op == 5 && live) { O[k].holds--; owner_Drop(&A, O[k].a); side = 1; lean_Drop(&B, O[k].b, 0); }
        else if (op == 6 && live) { owner_End(&A, O[k].a, OCH_OWN); side = 1; lean_End(&B, O[k].b, OCH_OWN); }
        else if (op == 7 && no < NO) {                                       /* TOK_HELD: its maker needs no context in the model */
            struct TaskContextNode *x = owner_Begin(&A, &ta[t], NULL, TOK_HELD); struct block *b = calloc(1, sizeof *b); struct cl *a = calloc(1, sizeof *a), *z = calloc(1, sizeof *z); BOOL p, q; blocks++; b->task = -2; O[no].a = x->tcn_Public.tcx_Owner; lean_Make(&b->o, TOK_HELD, room); O[no].b = &b->o; O[no].holds = 1;
            a->id = z->id = 1000 + no; z->side = 1; a->c.oc_Function = z->c.oc_Function = hears; a->c.oc_Flags = z->c.oc_Flags = OCF_ENDONLY; p = owner_Enter(&A, O[no].a, &a->c); q = lean_Enter(&B, O[no].b, &z->c); CHECK(p && q); CHECK(owner_Leave(&A, &ta[t], x, TRUE) == O[no].a); no++;
        } else if (op < 12 && depth[t] && nc < NC) {                          /* a library enters */
            int o = C[t][depth[t] - 1].o; struct cl *a = calloc(1, sizeof *a), *b = calloc(1, sizeof *b); BOOL p, q; a->id = b->id = nc; b->side = 1; a->c.oc_Function = b->c.oc_Function = hears; a->c.oc_Flags = b->c.oc_Flags = rand() % 4 ? 0 : OCF_ENDONLY; a->c.oc_Key = b->c.oc_Key = &O[nc % 5];
            p = owner_Enter(&A, O[o].a, &a->c); q = lean_Enter(&B, O[o].b, &b->c); CHECK(p == q); if (!p) { free(a); free(b); } else { ka[nc] = a; kb[nc] = b; kopen[nc] = !(a->c.oc_Flags & OCF_ENDONLY); nc++; }
        } else if (op == 12 && nc) {                                         /* it is closed */
            i = rand() % nc; if (kopen[i]) { BOOL p, q; kopen[i] = 0; p = owner_Release(&A, &ka[i]->c); q = owner_Release(&B, &kb[i]->c); CHECK(p == q); if (p) free(ka[i]); if (q) free(kb[i]); }
        } else if (op < 15 && depth[t]) {                                    /* the program ends; what lies above was left behind */
            int d = op == 13 ? rand() % depth[t] : depth[t] - 1; struct ctx *x = &C[t][d]; struct block *b = x->room; owner_Leave(&A, &ta[t], x->a, FALSE); side = 1; if (lean_Leave(&B, &tb[t], x->b, FALSE)) block_free(b); depth[t] = d;
        } else if (op == 15 && rand() % 6 == 0) {                             /* the task goes: by itself, or stopped by another */
            gone[t] = 1; if (rand() % 2) { owner_LeaveAll(&A, &ta[t]); side = 1; standing = t; lean_LeaveAll(&B, &tb[t]); standing = -1; } else { owner_TaskGone(&A, &ta[t], ta[t].id); side = 1; if (lean_fault == 5 && depth[t] && C[t][depth[t] - 1].room) block_free(C[t][depth[t] - 1].room);      /* 5, as F95: the record was in memory that exec frees with the task */
                lean_TaskGone(&B, &tb[t], tb[t].id); } depth[t] = 0;
        }
        side = 0; if (len[0] != len[1]) { /* both sides get the line heads */ }
        { char *n0 = strrchr(text[0], '\n'); if (n0) { size_t l = strlen(n0 + 1); (void)l; } }
    }
    for (i = 0; i < NT; i++) if (!gone[i]) { side = 0; owner_LeaveAll(&A, &ta[i]); side = 1; lean_LeaveAll(&B, &tb[i]); }
    for (i = 0; i < no; i++) while (O[i].holds) { O[i].holds--; side = 0; owner_Drop(&A, O[i].a); side = 1; lean_Drop(&B, O[i].b, 0); }
    for (i = 0; i < nc; i++) if (kopen[i]) { BOOL p = owner_Release(&A, &ka[i]->c), q = owner_Release(&B, &kb[i]->c); CHECK(p == q); if (p) free(ka[i]); if (q) free(kb[i]); }
    for (i = 0; i < nj; i++) free(joined[i]);
    side = 0; CHECK(A.blocks == 0); CHECK(blocks == 0); blocks = 0; CHECK(!LNODE(LFIRST(&A.table.ot_Contexts))); CHECK(!LNODE(LFIRST(&B.table.ot_Contexts))); CHECK(!LNODE(LFIRST(&B.table.ot_Clients)));
}
/* what clients heard, without the heads of the steps */
static int differs(void) { static char x[2][1 << 16]; int s; for (s = 0; s < 2; s++) { char *p = text[s], *q = x[s]; text[s][len[s]] = 0; while (*p) if (*p == '\n') { p++; while (*p >= '0' && *p <= '9') p++; } else *q++ = *p++; *q = 0; } return strcmp(x[0], x[1]) != 0; }

/* --- threads --- */
struct run { struct LeanOwner o; struct LeanContext c; atomic_int back; char stack[64]; }; static atomic_long runs, lent, backs, foreign; static atomic_int stop;
static __thread struct run *mine;
static void run_room(struct LeanOwner *o, ULONG self) { struct run *r = (struct run *)o; if (atomic_fetch_add(&r->back, 1)) bad("given back twice", __LINE__); if (r != mine) atomic_fetch_add(&foreign, 1); atomic_fetch_add(&backs, 1); memset(r, 0xdd, sizeof *r); free(r); }
static void lib(struct OwnerClient *c, ULONG phase, ULONG how) { if (phase == OCP_FREE) free(c); }
static struct LeanOwner *shelf[4]; static pthread_mutex_t shelf_lock = PTHREAD_MUTEX_INITIALIZER;
static struct LeanOwner *swap(int i, struct LeanOwner *o) { struct LeanOwner *p; pthread_mutex_lock(&shelf_lock); p = shelf[i]; shelf[i] = o; pthread_mutex_unlock(&shelf_lock); return p; }
static void uses(struct LeanOwner *o, unsigned *s) { int i, n = rand_r(s) % 3; for (i = 0; i < n; i++) { struct OwnerClient *c = calloc(1, sizeof *c); c->oc_Function = lib; if (!lean_Enter(&B, o, c)) free(c); else owner_Release(&B, c) ? free(c) : (void)0; c = calloc(1, sizeof *c); c->oc_Function = lib; c->oc_Flags = 0; if (!lean_Enter(&B, o, c)) free(c); else { place_Lock(&B); c->oc_Uses = 0; place_Unlock(&B); } } }
static atomic_uint nextid = 1;
static void *thread(void *arg)
{
    unsigned s = (uintptr_t)arg; 
    while (!atomic_load(&stop)) {
        struct Task me = { .id = atomic_fetch_add(&nextid, 1) }; struct LeanOwner *old;
        if (rand_r(&s) % 2) {
            struct run *r = calloc(1, sizeof *r); int how = rand_r(&s) % 8; lean_Make(&r->o, TOK_RUN, run_room); mine = r; lean_Begin(&B, &me, &r->c, &r->o, TRUE); atomic_fetch_add(&runs, 1);
            if (rand_r(&s) % 2) { lean_Hold(&B, &r->o); atomic_fetch_add(&lent, 1); if ((old = swap(rand_r(&s) % 4, &r->o))) lean_Drop(&B, old, 0); }
            uses(&r->o, &s); memset(r->stack, 1, sizeof r->stack);
            if (how == 0) lean_TaskGone(&B, &me, me.id); else if (lean_Leave(&B, &me, &r->c, FALSE)) { if (atomic_fetch_add(&r->back, 1)) bad("given back twice", __LINE__); atomic_fetch_add(&backs, 1); free(r); }
            mine = NULL;
        } else if ((old = swap(rand_r(&s) % 4, NULL))) {                    /* a thread that was created: joins, gives up the hold it was made with */
            struct LeanContext *c = calloc(1, sizeof *c); BOOL in = lean_Begin(&B, &me, c, old, FALSE); lean_Drop(&B, old, 0);
            if (in) { uses(old, &s); if (rand_r(&s) % 8) lean_Leave(&B, &me, c, FALSE); else lean_TaskGone(&B, &me, me.id); } free(c);
        }
    }
    return NULL;
}
int main(int c, char **v)
{
    int i, wrong = 0; own_block = getenv("OWN") != NULL; owner_Init(&A.table); owner_Init(&B.table); setvbuf(stdout, NULL, _IOLBF, 0); if (c < 3) return 2;
    if (!strcmp(v[1], "same")) {
        int n = atoi(v[2]), seed = c > 3 ? atoi(v[3]) : 1; long calls = 0; lean_fault = c > 4 ? atoi(v[4]) : 0;
        for (i = 0; i < n; i++) { int e = errors; char *p; life(seed + i); if (differs() || errors != e) { if (!wrong++) printf("   first life that differs: seed %d\n", seed + i); if (lean_fault) break; } for (p = text[1]; *p; p++) calls += *p == ':'; }
        printf("   %d lives, %ld calls of clients in the model: %d lives differ, %d errors; blocks left under a task that removed itself %d\n", i, calls, wrong, atomic_load(&errors), leaked);
    } else {
        pthread_t t[8]; lean_fault = c > 3 ? atoi(v[3]) : 0; for (i = 0; i < 8; i++) pthread_create(&t[i], NULL, thread, (void *)(uintptr_t)(i + 1)); struct timespec w = { atoi(v[2]), 0 }; nanosleep(&w, NULL); atomic_store(&stop, 1); for (i = 0; i < 8; i++) pthread_join(t[i], NULL);
        for (i = 0; i < 4; i++) if (shelf[i]) lean_Drop(&B, shelf[i], 0);
        CHECK(!LNODE(LFIRST(&B.table.ot_Contexts))); CHECK(!LNODE(LFIRST(&B.table.ot_Clients))); CHECK(runs == backs);
        printf("   %ld runs, %ld of them lent to threads; rooms given back %ld, %ld of them by another task; errors %d\n", (long)runs, (long)lent, (long)backs, (long)foreign, atomic_load(&errors));
    }
    return wrong || errors;
}
