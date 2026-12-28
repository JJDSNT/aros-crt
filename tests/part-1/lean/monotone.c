/* Original project material, MIT licence. Is "the small record is never the reason of a refusal" a PROPERTY of an allocator, or luck of the states that
 * order.c tried? The property is: if n bytes are refused, more than n bytes are refused too, at the same moment, with the same flags.
 * tlsf.c of AROS is included unchanged, so that its own search is asked. Controls that do not have the property must be found out.
 * usage: monotone STATES     build: as order.c, but compile this file only */
#include "order_stub.h"
#include "tlsf.c"
#define AREA (1 << 17)
static struct MemHeaderExt *H[2]; static _Alignas(16) char area[2][AREA], snap[2][AREA]; static void *held[2][4096]; static IPTR size[2][4096]; static int nh[2], snh[2];
static void *sheld[2][4096]; static IPTR ssize[2][4096];
static void save(void) { memcpy(snap, area, sizeof area); memcpy(sheld, held, sizeof held); memcpy(ssize, size, sizeof size); memcpy(snh, nh, sizeof nh); }
static void back(void) { memcpy(area, snap, sizeof area); memcpy(held, sheld, sizeof held); memcpy(size, ssize, sizeof size); memcpy(nh, snh, sizeof nh); }
static void begin(void) { int i; for (i = 0; i < 2; i++) { nh[i] = 0; krnCreateTLSFMemHeader("t", 0, area[i], AREA, MEMF_ANY); H[i] = (struct MemHeaderExt *)area[i]; } }
static void op(int h, int grow) { int m; IPTR n; void *p; if (nh[h] && (nh[h] > 4000 || rand() % 100 >= grow)) { m = rand() % nh[h]; tlsf_freemem(H[h], held[h][m], size[h][m]); held[h][m] = held[h][--nh[h]]; size[h][m] = size[h][nh[h]]; }
    else { n = rand() % 8 ? 16 + rand() % 400 : 1000 + rand() % 9000; if ((p = tlsf_malloc(H[h], n, NULL))) held[h][nh[h]] = p, size[h][nh[h]++] = n; } }
static int cls(IPTR n) { int f, s; MAPPING_SEARCH(&n, &f, &s); return f * MAX_SLI + s; }          /* the class where the search for n begins */
static int cin(IPTR n) { int f, s; MAPPING_INSERT(n, &f, &s); return f * MAX_SLI + s; }           /* the class in which a free block of n lies */
static int found(int h, IPTR n) { int f, s; n = ROUNDUP(n); MAPPING_SEARCH(&n, &f, &s); return FIND_SUITABLE_BLOCK((tlsf_t *)H[h]->mhe_UserData, &f, &s) != NULL; }
/* a request walks the two regions; what other tasks do comes before the first, between them and after the second: ev[0..2] */
static unsigned ev[3]; static void others(int k) { srand(ev[k]); int i, n = rand() % 6; for (i = 0; i < n; i++) op(rand() % 2, 40 + rand() % 20); }
static void *walk(IPTR n, int busy) { void *p = NULL; int i; for (i = 0; i < 2 && !p; i++) { if (busy) others(i); p = tlsf_malloc(H[i], n, NULL); } return p; }
/* handlers for low memory: they give back a store of blocks. kind 1: whoever asks. kind 2: only if much is asked for */
static int store[2]; static IPTR much; static int handler(int kind, IPTR n) { int h; if (kind == 2 && n < much) return 0; for (h = 0; h < 2; h++) if (store[h] && nh[h]) { store[h]--; nh[h]--; tlsf_freemem(H[h], held[h][nh[h]], size[h][nh[h]]); return 1; } return 0; }
static void *ask(IPTR n, int kind) { void *p; while (!(p = walk(n, 0)) && handler(kind, n)) ; return p; }
/* so full that even a record may find no room */
static void fill(void) { int h; IPTR n; void *p; for (h = 0; h < 2; h++) for (n = 700; n; ) { IPTR w = 1 + rand() % n; if (nh[h] < 4000 && (p = tlsf_malloc(H[h], w, NULL))) held[h][nh[h]] = p, size[h][nh[h]++] = w; else n /= 2; } }
/* control: small sizes come from cells of their own, as in many allocators with size classes */
static int cells; static int slab(IPTR n) { return n <= 128 ? cells > 0 : found(0, n) || found(1, n); }
int main(int c, char **v)
{
    long st = atol(v[1]), i, bad = 0, checks = 0, loss = 0, pred = 0, differ = 0, ok2 = 0, slack = 0; IPTR n, last; int h, k;
    for (n = 16, last = 16; n < (IPTR)1 << 27; last = n, n += 16) { checks++; if (cls(n) < cls(last)) bad++; { IPTR r = n; int f, s; MAPPING_SEARCH(&r, &f, &s); if (r < n) bad++; } }
    printf("1. the class where the search begins never falls when more is asked for: %ld sizes, up to 128 MB: %ld wrong\n", checks, bad);
    srand(7); checks = bad = 0; long sl = 0, slb = 0;
    for (i = 0; i < st / 10; i++) { if (i % 25 == 0) begin(); for (k = 0; k < 80; k++) op(rand() % 2, i / 25 % 2 ? 70 : 52);
        for (h = 0; h < 2; h++) { int was = 1, is; for (n = 1; n < AREA; n++, checks++) { is = found(h, n); if (is && !was) bad++; was = is; } }
        cells = rand() % 2; { int was = 1, is; for (n = 16; n < 4096; n += 16, sl++) { is = slab(n); if (is && !was) slb++; was = is; } } }
    printf("2. every size asked for in %ld states, tlsf.c: %ld questions, a larger one granted where a smaller one is refused: %ld\n   control, cells for small sizes: %ld questions, %ld times\n", st / 10, checks, bad, sl, slb);
    for (i = 0; i < st; i++) { IPTR r = 16 * (3 + rand() % 20), S = 4096 + rand() % 40000, b0 = 0; void *a, *b; int one = 0, forr = 0, f, s, x; bhdr_t *q; if (i % 50 == 0) begin(); for (k = 0; k < 40; k++) op(0, i / 50 % 2 ? 66 : 50);
        for (n = 0; n + 16 < AREA; n += 1024) if (!found(0, n + 16)) break; if (rand() % 2 && n > 6000) { S = n - rand() % 2000; } S = ROUNDUP(S);
        tlsf_t *t = H[0]->mhe_UserData; for (f = 0; f < REAL_FLI; f++) for (s = 0; s < MAX_SLI; s++) for (q = t->matrix[f][s]; q; q = q->free_node.next) { x = f * MAX_SLI + s; if (x >= cls(S)) one++, b0 = GET_SIZE(q); if (x >= cls(r)) forr++; }
        save(); a = tlsf_malloc(H[0], S, NULL); back(); if (!a) continue; ok2++; a = tlsf_malloc(H[0], r, NULL); b = tlsf_malloc(H[0], S, NULL); back();
        { IPTR rr = r; MAPPING_SEARCH(&rr, &f, &s); x = one == 1 && forr == 1 && (b0 <= rr + 16 || cin(b0 - rr - 16) < cls(S)); if (x && (long)(b0 - S) > slack) slack = b0 - S; }
        loss += a && !b; pred += x; differ += (a && !b) != x; if (!a) bad++; }
    printf("3. record granted, then the larger thing refused that would have been granted alone: %ld of %ld\n   predicted by the rule \"one single free block serves both, and what is left of it falls below\": %ld, in another state than predicted: %ld; at most %ld bytes above what was asked for\n", loss, ok2, pred, differ, slack);
    for (k = 0; k < 3; k++) { long no = 0, rno = 0, today = 0, less = 0, more = 0; srand(11);
        for (i = 0; i < st; i++) { unsigned seed = rand(); IPTR r = 100, S; void *a, *b; int t1, t2 = 0; srand(seed); if (i % 50 == 0 || !H[0]) begin(); { int j; for (j = 0; j < 40; j++) op(rand() % 2, i / 50 % 2 ? 72 : 55); }
            S = 4096 + rand() % 12000; if (rand() % 2) { r = 16 * (1 + rand() % 40); S = r + 16 * (rand() % 20); } if (rand() % 2) fill(); much = S; ev[0] = rand(); ev[1] = rand(); ev[2] = rand(); store[0] = rand() % 4; store[1] = rand() % 4; int s0 = store[0], s1 = store[1]; save();
            if (k == 0) { t1 = walk(S, 1) != NULL; back(); a = walk(r, 1); if (a) { others(2); b = walk(S, 0); t2 = b != NULL; } }
            else { t1 = ask(S, k) != NULL; back(); store[0] = s0; store[1] = s1; a = ask(r, k); if (a) t2 = ask(S, k) != NULL; }
            back(); store[0] = store[1] = 0; today += t1; no += t1 && !a; rno += !a; less += t1 && a && !t2; more += !t1 && t2; srand(seed ^ 0x5bd1e995u); }
        printf("%s: %ld granted today; record refused in %ld states; the RECORD refused where the larger thing is granted at the same moments: %ld; larger thing refused afterwards %ld; granted only now %ld\n",
            k == 0 ? "4. two regions, other tasks active between any two steps" : k == 1 ? "5. handlers for low memory that help whoever asks" : "   control: a handler that helps only who asks for much", today, rno, no, less, more); }
    return 0;
}
