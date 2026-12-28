/* Original project material, MIT licence. A MODEL for F93 b: the pool of stdc is made by the first malloc() and not by the opening. No AROS code runs here;
 * the order of steps is that of malloc(), free(), closing and the end of the holders in our branch part-2 (compiler/crt/stdc/malloc.c).
 *   lazypool all           every order of 8 calls, and every set of failing allocations: eager beside lazy, against what has to hold
 *   lazypool wrong         faults put in      lazypool race SECONDS [FAULT]   8 threads make the first malloc() at once, allocations fail at random */
#include <errno.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
static __thread unsigned fails, asked; static atomic_long out, made, deleted, badfree; static int lazy, fault, any_fail; static __thread unsigned seed;
static void *get(size_t n) { void *p; if (any_fail ? rand_r(&seed) % 100 < any_fail : fails >> (asked++ & 31) & 1) return NULL; p = calloc(1, n); out++; return p; }
static void put(void *p) { if (p) { out--; free(p); } }
/* A pool as exec has it: a head and an index, two allocations; small blocks come from it while it has room, then it takes one more puddle */
struct puddle { struct puddle *next; }; struct pool { void *index; struct puddle *puddles; int room; };
static struct pool *create(void) { struct pool *p = get(sizeof *p); if (!p) return NULL; if (!(p->index = get(8))) { put(p); return NULL; } p->room = 2; made++; return p; }
static int from(struct pool *p) { if (!p->room) { struct puddle *q = get(sizeof *q); if (!q) return 0; q->next = p->puddles; p->puddles = q; p->room = 2; } p->room--; return 1; }
static void delete(struct pool *p) { while (p->puddles) { struct puddle *q = p->puddles; p->puddles = q->next; put(q); } put(p->index); put(p); deleted++; }
struct ctx { pthread_mutex_t lock; struct pool *pool; long blocks; int closed, unheld; };
struct block { struct ctx *c; };
static struct ctx *opened(void) { struct ctx *c = get(sizeof *c); if (!c) return NULL; pthread_mutex_init(&c->lock, NULL); if (!lazy && !(c->pool = create())) { put(c); return NULL; } return c; }
static struct block *m_alloc(struct ctx *c)
{
    struct block *b = NULL; int ok = 0;
    if (fault == 1) { if (lazy && !c->pool) { struct pool *p = create(); usleep(0); c->pool = p; } pthread_mutex_lock(&c->lock); }     /* not under the lock */
    else { pthread_mutex_lock(&c->lock); if (lazy && !c->pool) c->pool = create(); }
    if (fault == 2) c->blocks++;                                                                        /* counted before it is there */
    if (c->pool) ok = from(c->pool);
    if (ok) { if (fault != 2) c->blocks++; } else if (fault == 3 && lazy && c->pool) c->closed = 1;      /* gives up for good */
    pthread_mutex_unlock(&c->lock);
    if (ok) { b = malloc(sizeof *b); b->c = c; } else errno = ENOMEM; return b;
}
/* as __stdc_memctx_check(): locked and closed; unlocks. "No pool" may now mean "never one" */
static void check(struct ctx *c) { struct pool *p = NULL; int gone; if (!c->blocks || c->unheld) { p = c->pool; c->pool = NULL; if (fault == 4 && !p) { pthread_mutex_unlock(&c->lock); return; } } gone = !c->pool && c->unheld; pthread_mutex_unlock(&c->lock); if (p) delete(p); if (gone) put(c); }
static void m_free(struct block *b) { struct ctx *c = b->c; free(b); pthread_mutex_lock(&c->lock); if (!c->pool) badfree++; else c->pool->room++; if (--c->blocks == 0 && c->closed) check(c); else pthread_mutex_unlock(&c->lock); }
static void m_close(struct ctx *c) { pthread_mutex_lock(&c->lock); c->closed = 1; check(c); }
static void m_unheld(struct ctx *c) { pthread_mutex_lock(&c->lock); c->unheld = 1; check(c); }

static long wrong_state, wrong_result, wrong_left, wrong_retry, plays, refused[2], null1[2], same;
/* order: 3 calls coded in base 3: malloc, free the oldest, malloc and remember. Then retry without failures, close, give back half, end of holders */
static int play(int isl, int order, unsigned set, char *seen)
{
    struct ctx *c; struct block *have[16]; int n = 0, i, first = 1; long before = out; lazy = isl; fails = set; asked = 0; plays++;
    if (!(c = opened())) { refused[isl]++; if (out != before) wrong_left++; return -1; }
    for (i = 0; i < 8; i++, order /= 2) { if (order & 1 && n) { m_free(have[0]); memmove(have, have + 1, --n * sizeof *have); seen[i] = 'f'; continue; }
        { long blocks = c->blocks; struct pool *p = c->pool; struct block *b; errno = 0; b = m_alloc(c); seen[i] = b ? 'm' : '0'; if (b) have[n++] = b; else { if (first) null1[isl]++; if (errno != ENOMEM || c->blocks != blocks || (p && c->pool != p) || c->closed) wrong_state++; } first = 0; if (c->blocks != n) wrong_state++; if (c->pool && !c->pool->index) wrong_state++; } }
    seen[8] = 0; fails = 0; { struct block *b = m_alloc(c); if (b) m_free(b); else wrong_retry++; }        /* there is memory again */
    if (n || fault != 4) { int half = n / 2; int blocks = n; if (!blocks) { m_close(c); if (fault != 4) m_unheld(c); } else { m_close(c); for (i = 0; i < half; i++) m_free(have[i]); m_unheld(c); for (i = half; i < n; i++) free(have[i]); } }
    else { m_close(c); m_unheld(c); }
    if (out != before) { wrong_left++; out = before; } return 0;
}
static int all(void)
{
    int order, sets = 1 << 9; unsigned set; char a[9], b[9]; for (order = 0; order < 256; order++) for (set = 0; set < (unsigned)sets; set++) { int x = play(0, order, set, a), y = play(1, order, set, b); if (!set && !x && !y && !strcmp(a, b)) same++; if (x == 0 && y < 0) wrong_result++; }
    /* opened, never used, closed: with no pool at any time */
    { struct ctx *c; long before = out, m = made; lazy = 1; fails = 0; c = opened(); m_close(c); m_unheld(c); if (out != before || made != m) wrong_left++; out = before; }
    printf("   %ld lives; with all memory %ld of 256 orders give the same answers; openings refused: eager %ld, lazy %ld; lazy refused where eager was not %ld\n   state after a NULL wrong %ld; malloc() again after a NULL failed %ld; something left %ld; freed into nothing %ld; first malloc() NULL: eager %ld, lazy %ld\n", plays, same, refused[0], refused[1], wrong_result, wrong_state, wrong_retry, wrong_left, (long)badfree, null1[0], null1[1]);
    return wrong_result || wrong_state || wrong_retry || wrong_left || badfree || same != 256;
}
static struct ctx *rc; static pthread_barrier_t gate; static atomic_int stop; static atomic_long nulls, got;
static void *racer(void *arg) { int i; seed = (unsigned)(uintptr_t)arg * 7919; for (;;) { struct block *b[4]; pthread_barrier_wait(&gate); if (stop) return NULL; for (i = 0; i < 4; i++) { b[i] = m_alloc(rc); if (b[i]) got++; else nulls++; } for (i = 0; i < 4; i++) if (b[i] && (i & 1)) m_free(b[i]); else if (b[i]) m_free(b[i]); pthread_barrier_wait(&gate); } }
int main(int c, char **v)
{
    if (c > 1 && !strcmp(v[1], "all")) return all();
    if (c > 1 && !strcmp(v[1], "wrong")) { for (fault = 2; fault <= 4; fault++) { printf("fault %d: %s\n", fault, fault == 2 ? "block counted before it is there" : fault == 3 ? "gives up for good after a failure" : "no pool is taken for: all is done"); if (fork() == 0) { int r = all(); fflush(stdout); _exit(r); } else { int st; wait(&st); } plays = 0; } return 0; }
    if (c > 1 && !strcmp(v[1], "race")) { pthread_t th[8]; int i; long rounds = 0, twice = 0, left = 0, s = c > 2 ? atol(v[2]) : 5; time_t end = time(NULL) + s; if (c > 3) fault = atoi(v[3]); pthread_barrier_init(&gate, NULL, 9); lazy = 1; for (i = 0; i < 8; i++) pthread_create(&th[i], NULL, racer, (void *)(uintptr_t)(i + 1));
        while (time(NULL) < end) { long before = out, m = made; any_fail = 0; fails = 0; rc = opened(); any_fail = rounds % 3 * 20; pthread_barrier_wait(&gate); pthread_barrier_wait(&gate); any_fail = 0; if (made - m > 1) twice++; if (rc->blocks) wrong_state++; m_close(rc); m_unheld(rc); if (out != before) { left++; out = before; } rounds++; }
        stop = 1; pthread_barrier_wait(&gate); for (i = 0; i < 8; i++) pthread_join(th[i], NULL); printf("   %ld rounds, malloc() gave a block %ld times and NULL %ld times: two pools made %ld, count wrong %ld, left %ld, freed into nothing %ld\n", rounds, (long)got, (long)nulls, twice, wrong_state, left, (long)badfree); return twice || left || wrong_state || badfree; }
    return 2;
}
