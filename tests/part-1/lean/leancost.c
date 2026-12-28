/* Original project material, MIT licence. Cost of a run in the core of part 1 as it is, and in the model lean.h. Both compiled INTO THIS PROGRAM: no part of the
 * system is used or changed. The word in the task is a variable here. Times in ns from DateStamp(), turns taken, least and middle of 7. */
#include <proto/exec.h>
#include <proto/dos.h>
#include <stddef.h>
#include <string.h>
#include "owner_core.h"
struct OwnerPlace { struct OwnerTable t; struct TaskContextNode *top; }; static struct OwnerPlace A, B; static ULONG allocs;
#define PLACE_TABLE(op) (&(op)->t)
#define PLACE_CONTEXT(op, me) ((op)->top)
#define PLACE_TASKID(me) 1
#define place_Lock(op) Forbid()
#define place_Unlock(op) Permit()
#define place_Alloc(op, size) (allocs++, AllocMem((size), MEMF_PUBLIC | MEMF_CLEAR))
#define place_Free(op, m, size) FreeMem((m), (size))
#include "owner_core.c"
#include "lean.h"
#undef FIRST
struct block { struct LeanOwner o; struct LeanContext c; }; struct module { struct LeanOwner o; struct LeanContext c; UBYTE owned[200]; };
#define STACK 40960
static struct Task *me; static struct OwnerClient c1; static void f(struct OwnerClient *c, ULONG p, ULONG h) { if (p == OCP_FREE) c1.oc_Uses = 0; }
static ULONG ticks(void) { struct DateStamp d; DateStamp(&d); return d.ds_Minute * 3000 + d.ds_Tick; }
static void now(int client) { struct TaskContextNode *x = owner_Begin(&A, me, NULL, TOK_RUN); if (!x) return; if (client) { c1.oc_Function = f; owner_Enter(&A, x->tcn_Public.tcx_Owner, &c1); c1.oc_Uses = 0; } owner_Leave(&A, me, x, FALSE); }
static void lean(struct block *b, int client) { memset(b, 0, sizeof *b); lean_Make(&b->o, TOK_RUN, NULL); lean_Begin(&B, me, &b->c, &b->o, TRUE); if (client) { c1.oc_Function = f; lean_Enter(&B, &b->o, &c1); c1.oc_Uses = 0; } lean_Leave(&B, me, &b->c, FALSE); }
static void work(int w)
{
    struct block b; UBYTE *s; struct TaskContextNode *x; APTR p, o;
    switch (w) {
    case 1: now(0); break; case 2: lean(&b, 0); break; case 3: now(1); break; case 4: lean(&b, 1); break;
    case 5: s = AllocMem(STACK, MEMF_ANY); now(0); FreeMem(s, STACK); break;
    case 6: s = AllocMem(STACK + sizeof b, MEMF_ANY); lean((struct block *)(s + STACK), 0); FreeMem(s, STACK + sizeof b); break;
    case 7: p = AllocVec(sizeof(struct module) - sizeof(struct block), MEMF_PUBLIC | MEMF_CLEAR); now(0); FreeVec(p); break;       /* loading a library that opens no C library */
    case 8: { struct module *m = AllocVec(sizeof *m, MEMF_PUBLIC | MEMF_CLEAR); lean_Make(&m->o, TOK_MODULE, NULL); lean_Begin(&B, me, &m->c, &m->o, TRUE); lean_Leave(&B, me, &m->c, FALSE); FreeVec(m); break; }
    case 9: x = owner_Begin(&A, me, NULL, TOK_HELD); owner_Enter(&A, x->tcn_Public.tcx_Owner, &c1); c1.oc_Uses = 0; o = owner_Leave(&A, me, x, TRUE); owner_Drop(&A, o); break;     /* what stdc makes for a library */
    case 10: lean_Make(&b.o, TOK_HELD, NULL); lean_Enter(&B, &b.o, &c1); c1.oc_Uses = 0; lean_Out(&B, &b.o); break;
    case 11: { struct block *r = AllocMem(sizeof *r, MEMF_PUBLIC | MEMF_CLEAR); lean_Make(&r->o, TOK_RUN, NULL); lean_Begin(&B, me, &r->c, &r->o, TRUE); lean_Leave(&B, me, &r->c, FALSE); FreeMem(r, sizeof *r); break; } }
}
static ULONG timed(int w, ULONG n) { ULONG s = ticks(), i; while (ticks() == s); s = ticks(); for (i = 0; i < n; i++) work(w); return ticks() - s; }
int main(void)
{
    static const char *name[] = { "loop", "run, as it is", "run, model", "run with one client, as it is", "run with one client, model", "with its stack block, as it is", "with its stack block, model", "library loaded, as it is", "library loaded, model", "TOK_HELD, as it is", "TOK_HELD, model", "run, model, record in a block" };
    ULONG n[12], v[12][7], x; int i, j, k; me = FindTask(NULL); owner_Init(&A.t); owner_Init(&B.t); c1.oc_Function = f;
    for (i = 0; i < 12; i++) for (n[i] = 64; (x = timed(i, n[i])) < 25 && n[i] < 100000000; ) n[i] = x < 4 ? n[i] * 8 : n[i] * 30 / x + 1;
    for (j = 0; j < 7; j++) for (i = 0; i < 12; i++) v[i][j] = (ULONG)((UQUAD)timed(i, n[i]) * 20000000 / n[i]);
    for (i = 0; i < 12; i++) { for (j = 0; j < 7; j++) for (k = j + 1; k < 7; k++) if (v[i][k] < v[i][j]) x = v[i][j], v[i][j] = v[i][k], v[i][k] = x; Printf("%-32s least %7ld  middle %7ld ns\n", (IPTR)name[i], (IPTR)v[i][0], (IPTR)v[i][3]); }
    Printf("bytes: context %ld, owner %ld as they are; %ld, %ld in the model, one block %ld\n", (IPTR)sizeof(struct TaskContextNode), (IPTR)sizeof(struct TaskOwner), (IPTR)sizeof(struct LeanContext), (IPTR)sizeof(struct LeanOwner), (IPTR)sizeof(struct block));
    allocs = 0; now(0); Printf("allocations for a run: %ld as it is, 0 in the model\n", (IPTR)allocs); return 0;
}
