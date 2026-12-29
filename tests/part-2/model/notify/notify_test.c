/* Original project material, MIT licence. Referee for notify_core.c: validity of hooks, of their "code", and of what a stopped task leaves behind.
 * A hook is a record from malloc() that holds its own "code" flag. Whoever takes it out frees it as soon as he may: any use afterwards is a use of freed memory (address sanitizer).
 *   notify_test rules          one thread: order, once, came later, taken out in the call, itself, others
 *   notify_test race SECONDS   6 threads tell, 3 put in and take out, hooks also take out themselves and others; 1 of 40 tellers is stopped in the middle of a hook */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#include <time.h>
#include "notify_place.h"
#include "notify_core.h"
#ifndef LATE
#define LATE 0
#endif
__thread struct Task *me_; pthread_mutex_t big_ = PTHREAD_MUTEX_INITIALIZER;
static struct NotifyPlace np;
#define MUST(x) do { if (!(x)) { printf("WRONG line %d: %s\n", __LINE__, #x); fflush(stdout); _Exit(1); } } while (0)
struct hook { struct MinNode node; void (*f)(struct hook *, long); atomic_int in; atomic_long born, gone; int kind; struct hook *victim; int left; };
void call_(struct MinNode *n, struct Task *about, APTR msg) { struct hook *h = (struct hook *)n; h->f(h, *(long *)msg); }
static struct Task *task(void) { struct Task *t = calloc(1, sizeof *t); pthread_cond_init(&t->c, NULL); return t; }

/* ---- rules ---- */
static char seen[200]; static struct hook *H[6], *late; static int what;
static void hears(struct hook *h, long msg)
{
    char s[2] = { 'a' + h->kind, 0 }; strcat(seen, s);
    if (what == 1 && h == H[1]) { BOOL safe = notify_Remove(&np, &h->node); MUST(!safe); }                      /* itself */
    if (what == 2 && h == H[1]) { MUST(notify_Remove(&np, &H[2]->node)); free(H[2]); H[2] = NULL; }              /* the next one, freed at once */
    if (what == 3 && h == H[1]) { MUST(notify_Remove(&np, &H[0]->node)); free(H[0]); H[0] = NULL; }              /* one that was called already */
    if (what == 4 && h == H[1]) notify_Add(&np, &late->node);                                                   /* one more */
    if (what == 5 && h == H[3]) { MUST(notify_Remove(&np, &H[2]->node)); free(H[2]); H[2] = NULL; }              /* the one before the last */
    if (what == 6 && h == H[2]) { MUST(notify_Remove(&np, &H[3]->node)); free(H[3]); H[3] = NULL; notify_Add(&np, &late->node); } /* the last, and one more */
    if (what == 8 && h == H[1]) { MUST(notify_Remove(&np, &H[3]->node)); free(H[3]); H[3] = NULL; notify_Add(&np, &late->node); } /* the last, while others wait; and one more */
    if (what == 7 && h == H[1]) { long m = 0; what = 0; notify_Tell(&np, NULL, &m, FALSE); what = 7; }           /* tells in the call */
}
static struct hook *new(int kind) { struct hook *h = calloc(1, sizeof *h); h->f = hears; h->kind = kind; return h; }
static void rule(int w, BOOL back, const char *right)
{
    int i; long m = 0; notify_Init(&np); for (i = 0; i < 4; i++) { H[i] = new(i); notify_Add(&np, &H[i]->node); } late = new(25); seen[0] = 0; what = w;
    notify_Tell(&np, NULL, &m, back); if (strcmp(seen, right)) { printf("WRONG rule %d%s: %s, right is %s\n", w, back ? " back" : "", seen, right); exit(1); }
    MUST(!np.np_Calls.mlh_Head->mln_Succ && !np.np_Waits.mlh_Head->mln_Succ); for (i = 0; i < 4; i++) free(H[i]); free(late);
}
static void rules(void)
{
    me_ = task(); rule(0, 0, "abcd"); rule(0, 1, "dcba"); rule(1, 0, "abcd"); rule(1, 1, "dcba"); rule(2, 0, "abd"); rule(2, 1, "dcba"); rule(3, 0, "abcd"); rule(3, 1, "dcb");
    rule(4, 0, "abcd"); rule(4, 1, "dcba"); rule(5, 0, "abcd"); rule(5, 1, "dba"); rule(6, 0, "abc"); rule(6, 1, "dcba"); rule(7, 0, "ababcdcd"); rule(8, 0, "abc"); rule(8, 1, "dcba"); puts("   rules right");
}

/* ---- race: each teller has a number for each telling; a hook that lives through all of it has to hear it once ---- */
static atomic_int stop; static atomic_long tells, calls, taken, self_out, stopped, waited; static __thread jmp_buf dead; static __thread int may_die; static __thread unsigned seed;
#define KEEP 3
static struct hook *stay[KEEP]; static __thread int heard[KEEP];
static __thread struct hook *mine_out;          /* taken out by itself: to be freed when the call has come back */
static void work(struct hook *h, long msg)
{
    int i, id = h->kind; MUST(id != 99); calls++; h->in++;
    if (id < KEEP) { MUST(h == stay[id]); heard[id]++; }
    for (i = rand_r(&seed) % 60; i; i--) atomic_thread_fence(memory_order_seq_cst);
    if (rand_r(&seed) % 512 == 0) sched_yield();
    if (id == 50 && rand_r(&seed) % 8 == 0 && !atomic_exchange(&h->gone, 1)) { BOOL safe = notify_Remove(&np, &h->node); MUST(!safe); self_out++; h->in--; mine_out = h; return; }
    if (may_die && rand_r(&seed) % 160 == 0) { h->in--; if (!LATE) { struct Task *old = me_; me_ = task(); GONE(&np, old); free(old); } longjmp(dead, 1); }       /* stopped for good in here; another one takes away what is left, while this stack still stands */
    h->in--;
}
static void *teller(void *a)
{
    seed = (long)a * 77 + 1; me_ = task();
    while (!stop)
    {
        long m = ++tells; int i; memset(heard, 0, sizeof heard); mine_out = NULL; may_die = rand_r(&seed) % 40 == 0;
        if (setjmp(dead)) { if (LATE) { struct Task *old = me_; me_ = task(); GONE(&np, old); free(old); } stopped++; continue; }       /* LATE: a fault put in, that stack is used again before */
        notify_Tell(&np, NULL, &m, m & 1); for (i = 0; i < KEEP; i++) MUST(heard[i] == 1);
        if (mine_out) { MUST(mine_out->in == 0 || mine_out->in > 0); while (mine_out->in) sched_yield(); memset(mine_out, 0x99, sizeof *mine_out); free(mine_out); }
    }
    return NULL;
}
static void *changer(void *a)
{
    seed = (long)a * 131 + 7; me_ = task();
    while (!stop)
    {
        struct hook *h = calloc(1, sizeof *h); int k, i; h->f = work; h->kind = 40 + rand_r(&seed) % 11; k = h->kind; notify_Add(&np, &h->node);
        if (k == 50) continue;                                             /* that one goes by itself */
        for (i = rand_r(&seed) % 300; i; i--) atomic_thread_fence(memory_order_seq_cst);
        if (h->in) waited++;
        MUST(notify_Remove(&np, &h->node)); MUST(h->in == 0); h->kind = 99; free(h); taken++;
    }
    return NULL;
}
int main(int c, char **v)
{
    pthread_t t[9]; long i; struct timespec w = { c > 2 ? atoi(v[2]) : 5, 0 };
    if (v[1][1] == 'u') { rules(); return 0; }
    notify_Init(&np); for (i = 0; i < KEEP; i++) { stay[i] = calloc(1, sizeof **stay); stay[i]->f = work; stay[i]->kind = i; notify_Add(&np, &stay[i]->node); }
    for (i = 0; i < 9; i++) pthread_create(&t[i], NULL, i < 6 ? teller : changer, (void *)(i + 1));
    nanosleep(&w, NULL); stop = 1; for (i = 0; i < 9; i++) pthread_join(t[i], NULL);
    MUST(!np.np_Calls.mlh_Head->mln_Succ && !np.np_Waits.mlh_Head->mln_Succ);
    printf("   race right: %ld tellings, %ld calls, %ld hooks taken out and freed (%ld were just being called), %ld took themselves out, %ld tellers stopped in a hook\n", (long)tells, (long)calls, (long)taken, (long)waited, (long)self_out, (long)stopped); return 0;
}
