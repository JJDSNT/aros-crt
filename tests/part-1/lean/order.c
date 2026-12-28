/* Original project material, MIT licence. Who begins asks for the small record FIRST and then for the larger thing that is needed anyway. Can the record ever be
 * the reason for a refusal? Asked of the allocator of AROS itself (rom/kernel/tlsf.c, unchanged) and of a classic first fit, in random states of memory.
 * usage: order STATES      build: tlsf.c and tlsf.h into a directory with order_stub.h under each name that they include, then link */
#include "order_stub.h"
#include "tlsf.h"
static struct MemHeaderExt *mhe; static _Alignas(16) char area[1 << 19];
/* first fit with merging, blocks of 8, as the classic Allocate() */
struct ch { struct ch *next; IPTR n; }; static struct ch *head;
static void *cget(IPTR n) { struct ch **p, *c, *r; n = (n + 15) & ~(IPTR)15; for (p = &head; (c = *p); p = &c->next) if (c->n >= n) { if (c->n == n) *p = c->next; else { r = (struct ch *)((char *)c + n); r->next = c->next; r->n = c->n - n; *p = r; } return c; } return NULL; }
static void cput(void *m, IPTR n) { struct ch *c = m, *p = NULL, *q = head; n = (n + 15) & ~(IPTR)15; while (q && q < c) p = q, q = q->next; c->n = n; c->next = q; if (p) p->next = c; else head = c; if (q && (char *)c + c->n == (char *)q) { c->n += q->n; c->next = q->next; } if (p && (char *)p + p->n == (char *)c) { p->n += c->n; p->next = c->next; } }
static int classic; static void *get(IPTR n) { return classic ? cget(n) : tlsf_malloc(mhe, n, NULL); } static void put(void *p, IPTR n) { if (classic) cput(p, n); else tlsf_freemem(mhe, p, n); }
static void *held[4096]; static IPTR size[4096]; static int nh;
static void begin(void) { nh = 0; if (classic) { head = (struct ch *)area; head->next = NULL; head->n = sizeof area; } else { krnCreateTLSFMemHeader("m", 0, area, sizeof area, 0); mhe = (struct MemHeaderExt *)area; } }
static IPTR largest(void) { IPTR lo = 0, hi = sizeof area; while (lo + 16 < hi) { IPTR m = (lo + hi) / 2; void *p = get(m); if (p) { put(p, m); lo = m; } else hi = m; } return lo; }
int main(int c, char **v)
{
    long states = atol(v[1]), i; int k; static const struct { const char *name; IPTR r, lo, hi; } w[] = { { "start of a program: record 92, then a stack", 92, 4096, 65536 }, { "the same with 200 more for openings and bits", 292, 4096, 65536 }, { "a new task, m68k: entry 124, then its ETask of 140", 124, 140, 140 }, { "a new task, 64 bit: entry 248, then its ETask of 672", 248, 672, 672 }, { "WRONG ORDER OF SIZE: record 384, then 140", 384, 140, 140 } };
    for (classic = 0; classic < 2; classic++) { printf("%s\n", classic ? "first fit, as the classic one" : "the allocator of AROS");
        for (k = 0; k < 5; k++) { long now = 0, no_record = 0, first = 0, in = 0, worse = 0, better = 0, late = 0; srand(k + 1);
            for (i = 0; i < states; i++) {
                IPTR r = w[k].r, S, L; void *a, *b; int j, u, one, two, m; if (i % 50 == 0) begin();
                for (j = 0; j < 60; j++) { if (nh && (nh > 4000 || rand() % 100 < (i / 50 % 2 ? 30 : 48))) { m = rand() % nh; put(held[m], size[m]); held[m] = held[--nh]; size[m] = size[nh]; } else { IPTR n = rand() % 4 ? 16 + rand() % 400 : 16 + rand() % 9000; if ((a = get(n))) { held[nh] = a; size[nh++] = n; } } }
                L = largest(); S = w[k].lo; if (w[k].hi > S) { S = rand() % 2 && L > S ? L - rand() % 700 : S + rand() % (w[k].hi - S); if (S < 4096) S = 4096; S &= ~(IPTR)15; } else while (nh < 4090 && rand() % 40 && (a = get(L = 16 + rand() % 200))) { held[nh] = a; size[nh++] = L; }     /* small ones: only when memory is nearly full */
                u = (a = get(S)) != NULL; if (a) { b = get(r); if (!b) late++; else put(b, r); put(a, S); }                                  /* unchanged; and the record asked for AFTER it */
                one = (a = get(S + r)) != NULL; if (a) put(a, S + r);                                                                        /* record inside the block */
                two = 0; a = get(r); if (a) { b = get(S); two = b != NULL; if (b) put(b, S); put(a, r); } else if (u) no_record++;            /* record first */
                now += u; first += u && !two; in += u && !one; worse += one && !two; better += two && !one;
            }
            printf("   %-52s of %ld that succeed today: the RECORD was refused %ld | refused for the few bytes more: record first %ld, record inside %ld (only the first %ld, only the second %ld) | record asked for last: refused %ld\n", w[k].name, now, no_record, first, in, worse, better, late);
        } }
    /* what lies just above a stack today */
    { char *a, *b; IPTR n = 40960; ULONG was, is; classic = 0; begin(); a = get(n); b = get(100); printf("above a block of %d bytes: the next block begins %d bytes further, and before it stands the allocator's header of it\n", (int)n, (int)(b - a - n)); was = *(ULONG *)(a + n + 8); memset(a + n, 0xAA, 16); is = *(ULONG *)(a + n + 8); printf("   its length field, before and after 16 bytes written above the first block: %x, %x\n", was, is); }
    return 0;
}
