/* Original project material, MIT licence. The places for a module's clients (compiler/crt/stdc/__clients.h, branch experiment/one-crt), word for word, against a referee that is a table.
 * Clients come and go in any order, one of them with several copies, and some openings find no memory. Then faults are put in (clients_faults.py).     cc -DCORE='"…/__clients.h"' -Istubs */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uintptr_t IPTR; typedef int LONG; typedef unsigned int ULONG;
struct MinNode { struct MinNode *mln_Succ, *mln_Pred; }; struct Node { struct Node *ln_Succ, *ln_Pred; };
struct MinList { struct MinNode *mlh_Head, *mlh_Tail, *mlh_TailPred; }; struct List { struct Node *lh_Head, *lh_Tail, *lh_TailPred; };
#define MEMF_PUBLIC 1
#define MEMF_CLEAR 2
#define IsMinListEmpty(l) ((l)->mlh_TailPred == (struct MinNode *)(l))
#define ForeachNode(l, n) for (n = (void *)(l)->mlh_Head; ((struct MinNode *)n)->mln_Succ; n = (void *)((struct MinNode *)n)->mln_Succ)
static int forbid, full, blocks; static IPTR me;
static void Forbid(void) { forbid++; } static void Permit(void) { if (--forbid < 0) { puts("WRONG: Permit() without Forbid()"); exit(1); } }
static IPTR CurrentTaskRun(void) { return me; }
static void *AllocMem(size_t n, int f) { if (full) return NULL; blocks++; size_t *p = calloc(1, n + 16); *p = n; return (char *)p + 16; }
static void FreeMem(void *p, size_t n) { size_t *q = (size_t *)((char *)p - 16); if (*q != n) { puts("WRONG: another size given back"); exit(1); } blocks--; free(q); }
static void AddTail(struct List *l, struct Node *n) { if (!forbid) { puts("WRONG: list changed without Forbid()"); exit(1); } n->ln_Succ = (struct Node *)&l->lh_Tail; n->ln_Pred = l->lh_TailPred; l->lh_TailPred->ln_Succ = n; l->lh_TailPred = n; }
static void Remove(struct Node *n) { if (!forbid) { puts("WRONG: list changed without Forbid()"); exit(1); } n->ln_Pred->ln_Succ = n->ln_Succ; n->ln_Succ->ln_Pred = n->ln_Pred; }
#include CORE
enum { P = 12, S = 40 };
static void die(const char *w) { printf("WRONG: %s\n", w); exit(1); }
int main(int c, char **v)
{
    int life, s, i, uses[P], shown = 0, refused = 0;
    for (life = 0; life < atoi(v[1]); life++) {
        struct MinList l; char own[S] = "own"; char *was[P]; memset(uses, 0, sizeof uses); l.mlh_Head = (void *)&l.mlh_Tail; l.mlh_Tail = NULL; l.mlh_TailPred = (void *)&l;
        srand(life);
        for (s = 0; s < 400; s++) {
            int k = rand() % P; IPTR who = 2 * k + 1; char *r; full = rand() % 5 == 0;
            if (rand() % 2) { int ok = __client_comes(&l, who, S); if (ok != (uses[k] || !full)) die("served without room, or refused without need"); if (ok) { if (!uses[k]++) was[k] = NULL; } else refused++; }
            else { r = __client_goes(&l, who); if (uses[k] && !--uses[k]) { if (!r) die("the last one has gone, his place is still there"); if (was[k] && r != was[k]) die("another one's place is given back"); __client_free(r, S); } else if (r) die("a place is given back too early"); }
            for (i = 0; i <= P; i++) { me = i < P ? 2 * i + 1 : 1000; r = __client_results(&l, own); if (i == P || !uses[i]) { if (r != own) die("who has no place gets another one's"); } else { if (r == own) die("a client gets the module's own"); if (!was[i]) { if (*r) die("a new place is not empty"); was[i] = r; *r = i + 1; } if (r != was[i] || *r != i + 1) die("not his place"); shown++; } }
            if (forbid) die("Forbid() stays");
        }
        while (1) { char *r = __client_goes(&l, 0); if (!r) break; __client_free(r, S); } if (blocks) die("something is left at the end");
    }
    printf("right: %d places looked at, %d refused\n", shown, refused); return 0;
}
