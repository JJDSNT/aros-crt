/* Original project material, MIT licence. A library closes its C library while it stays loaded. When may the memory go? A MODEL.
 * EVERY history of up to N events: two programs A and B, one library, up to 3 memories one after another. Rules for a memory that is CLOSED and still has blocks:
 *   U  goes at the closing                                             (unchanged AROS, where nobody else has that memory open)
 *   M  stays while the library is loaded, or one of H1 lives           (our rule until now)
 *   N  stays while one of H1 lives, whether the library is loaded or not: the library itself has given up its own right by closing
 *   F  as N, but only those count who had opened the library BEFORE that memory was closed
 * A break: once nobody of H1 lives, the memory may go, and somebody who opens the library later does not bring it back.
 *   n  as N, but an opening counts only when it is over, not while the library is being loaded for it
 *   E  one account for the loading: opening the C library again gives the library its old memory back. It stays while the C library is open or one of H1 lives
 *      (proposed by two of the independent evaluators, docs/evidence/evaluation-1)
 *   V  as N, but a memory closed before anybody has ever opened the library waits for the first one (evaluation-1, architectural-3, section 7.5)
 *   Q  (only in the table of growth; for what is lost and kept it is M) one memory for each loading, and the library itself counts as a holder while it is loaded
 * The library is loaded BY AN OPENING of A, which is over with the first a. Its setup runs in between.
 * Asked, for each: a block lost for one who was given it before the closing; for one who was given it only after; lost by the letter of H1;
 *   kept although nobody of H1 lives; kept although nobody lives who could have been given it before the closing; there for good after unloading.
 * closing N s: also loaded BY NOBODY (S): resident, or by somebody whose opening failed or who has ended, as in hand q
 * usage: closing N     closing g   growth: what is there after 10, 100, 1000 rounds of close and open, in four ways of using the library */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define H 3
struct st { int up, was, loading, open[2], alive[2], h1[2], heaps, cur, bl[H], closed[H], at[H][2], before[H][2], after[H][2], gone[7][H], dry[H]; };       /* gone: what went once does not come back when somebody opens the library later */
static const char *name = "UMNFnEV", *asked[6] = { "lost, given before the closing", "lost, given only after it", "lost by the letter of H1", "kept, nobody of H1 lives", "kept, nobody from before lives", "there for good" };
static long total, n6[7][6]; static char h[32], ex[7][6][32]; static int N, S;
static int holds(struct st *s, int r, int k)
{
    int a, held = 0; if (!s->bl[k]) return 0; if (!s->closed[k]) return 1; if (!r) return 0;
    for (a = 0; a < 2; a++) held |= s->alive[a] && (r == 3 ? s->at[k][a] : s->h1[a] && !(r == 4 && !a && s->loading));
    return held || (r == 1 && s->up) || (r == 5 && s->up && !s->closed[s->cur]) || (r == 6 && s->up && !s->h1[0] && !s->h1[1]);
}
static int kept(struct st *s, int r, int k) { if (!holds(s, r, k)) s->gone[r][k] |= s->bl[k]; return s->bl[k] && !s->gone[r][k]; }
static void look(struct st *s)
{
    int r, k, a, q; total++;
    for (r = 0; r < 7; r++) { int f[6] = { 0 };
        for (k = 0; k < s->heaps; k++) if (s->bl[k] && s->closed[k]) { int b = 0, l = 0, h1 = 0, was = 0, there = kept(s, r, k);
            for (a = 0; a < 2; a++) if (s->alive[a]) { b |= s->before[k][a]; l |= s->after[k][a]; h1 |= s->h1[a]; was |= s->at[k][a]; }
            if (!h1) s->dry[k] = 1;
            f[0] |= b && !there; f[1] |= l && !there; f[2] |= h1 && !s->dry[k] && !there; f[3] |= there && !h1; f[4] |= there && !was; f[5] |= there && !h1 && !s->up; }
        for (q = 0; q < 6; q++) if (f[q] && !n6[r][q]++) strcpy(ex[r][q], h); }
}
static void go(struct st s, int n)
{
    struct st t; int a, k; h[n] = 0; look(&s); if (n == N) return;
#define DO(c, ...) do { t = s; __VA_ARGS__; h[n] = c; go(t, n + 1); h[n] = 0; } while (0)
#define SHUT(k) (t.closed[k] = 1, t.at[k][0] = t.h1[0], t.at[k][1] = t.h1[1])
    if (S && !s.was) DO('S', t.up = t.was = 1; t.heaps = 1);
    if (!s.was) DO('L', t.up = t.was = t.loading = t.h1[0] = 1; t.heaps = 1);
    if (s.up) { k = s.cur;
        if (!s.closed[k] && !s.bl[k]) DO('m', t.bl[k] = 1);
        if (!s.closed[k]) DO('c', SHUT(k)); else if (k + 1 < H) DO('r', t.cur++; t.heaps++);
        if (!s.open[0] && !s.open[1] && !s.loading) DO('U', t.up = 0; if (!t.closed[k]) SHUT(k)); }
    for (a = 0; a < 2; a++) if (s.alive[a]) {
        if (s.up && !s.open[a] && (!a || !s.loading)) DO("ab"[a], if (!a) t.loading = 0; t.open[a] = t.h1[a] = 1);
        if (s.open[a]) DO("xy"[a], t.open[a] = 0);
        if (s.open[a]) for (k = 0; k < s.heaps; k++) if (s.bl[k] && !s.before[k][a] && !s.after[k][a]) DO("0123"[k] + (a ? 5 : 0), (s.closed[k] ? t.after : t.before)[k][a] = 1);
        if (!s.open[a] && (a || !s.loading)) DO("AB"[a], t.alive[a] = 0); }
}
/* each round: open the C library, forget a block, close it. Programs are numbered by age; [from, to) is when each lives, in rounds */
static void growth(void)
{
    static const char *way[4] = { "nobody has the library open", "one after another, with gaps", "one after another, overlapping", "one that opened it first and stays" }; int w, r, R, i, p;
    for (w = 0; w < 4; w++) { printf("   %-36s", way[w]);
        for (r = 1; r < 4; r++) { printf(" %c", name[r]); for (R = 10; R <= 1000; R *= 10) { int left = 0;
            for (i = 0; i < R; i++) { int held = 1, now;      /* the memory of round i, looked at in each round until the last */
                for (now = i; r > 1 && now < R && held; now++) { held = 0; for (p = 0; p < 3 * R + 2; p++) {
                    int from = w == 1 ? 3 * p : p, to = w == 0 ? from : w == 1 ? from + 2 : w == 2 ? from + 2 : p ? from : R + 1;
                    if (from > now) break;
                    if (to > now && (r == 2 || from <= i)) { held = 1; break; } } }
                left += held; }
            printf(" %4d", left); } printf(" ;"); }
        printf("\n"); }
    printf("   Q: as M, but a library that opens its C library again gets the memory it has (one for each loading). Whoever uses it: memories 1 1 1, and the forgotten blocks 10 100 1000\n");
}
int main(int c, char **v)
{
    struct st s; int r, q; if (c > 1 && *v[1] == 'g') { growth(); return 0; }
    memset(&s, 0, sizeof s); s.alive[0] = s.alive[1] = 1; N = c > 1 ? atoi(v[1]) : 10; S = c > 2; go(s, 0);
    printf("   up to %d events: %ld states. L loaded, m block, c/r C library closed/opened again, a b library opened, x y closed, 0-2 / 5-7 block of memory 0-2 given to A / B, A B ended, U unloaded\n", N, total);
    for (q = 0; q < 6; q++) { printf("   %-32s", asked[q]); for (r = 0; r < 7; r++) printf(" %c %8ld %-10s", name[r], n6[r][q], ex[r][q]); printf("\n"); }
    return 0;
}
