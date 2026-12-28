/* Original project material, MIT licence. A library closes its C library and begins another while it stays loaded. Whose blocks are they, and when may they go? A MODEL.
 * EVERY history of up to N events, two programs A and B, one library, up to 3 memories. Rules compared:
 *   S  a memory is held by those who open the library while that memory is OPEN              (what ends.c, variant 5, took for the present form)
 *   P  what part 2 does: the first memory is held by all who open the library, and by the library while it is loaded; a later one is not noted and goes with its last block only
 *   L  as S, but a memory is also held by the library while loaded, by all who have the library open when the memory is made, and by all who open it later
 *   M  one set for the whole loading: all who opened the library, and the library while it is loaded
 * Asked: H2 by what programs REALLY have (a block was given to somebody who had the library open); H2 by the LETTER (H1: whoever opened it, from then on, until he ends);
 *        H3: library unloaded and nobody of H1 lives, but memory is there. usage: reopen N */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define H 3
struct st { int up, was, open[2], alive[2], h1[2], heaps, cur, bl[H], closed[H], sset[H][2], lset[H][2], pset[2], given[H][2]; };
static long total, end_states, really[4], letter[4], never[4], late[4]; static int N; static char h[32], ex[3][4][32]; static const char *name = "SPLM";
static int kept(struct st *s, int r, int k)
{
    int a, held = 0; if (!s->bl[k]) return 0; if (!s->closed[k]) return 1;
    for (a = 0; a < 2; a++) if (s->alive[a]) held |= r == 0 ? s->sset[k][a] : r == 1 ? !k && s->pset[a] : r == 2 ? s->lset[k][a] : s->h1[a];
    return held || (r == 1 && k) || (r && s->up);
}
static void look(struct st *s, int n)
{
    int r, k, a; total++;
    for (r = 0; r < 4; r++) { int x = 0, y = 0, z = 0;
        for (k = 0; k < s->heaps; k++) if (s->bl[k]) { int real = 0, h1 = 0, there = kept(s, r, k); for (a = 0; a < 2; a++) { real |= s->alive[a] && s->given[k][a]; h1 |= s->alive[a] && s->h1[a]; }
            x |= real && !there; late[r] += there && !real && !s->up; y |= h1 && !there; z |= !s->up && !h1 && there; }
        if (x && !really[r]++) strcpy(ex[0][r], h); if (y && !letter[r]++) strcpy(ex[1][r], h); if (z && !never[r]++) strcpy(ex[2][r], h); }
}
static void go(struct st s, int n)
{
    struct st t; int a, k; h[n] = 0; look(&s, n); if (n == N) return;
#define DO(c, ...) do { t = s; __VA_ARGS__; h[n] = c; go(t, n + 1); h[n] = 0; } while (0)
    if (!s.was) DO('L', t.up = t.was = 1; t.heaps = 1);
    if (s.up) {
        k = s.cur;
        if (!s.closed[k] && !s.bl[k]) DO('m', t.bl[k] = 1);
        if (!s.closed[k]) DO('c', t.closed[k] = 1);
        else if (k + 1 < H) DO('r', t.cur++; t.heaps++; for (a = 0; a < 2; a++) if (s.open[a]) t.lset[k + 1][a] = 1;);
        if (!s.open[0] && !s.open[1]) DO('U', t.up = 0; t.closed[k] = 1);
    }
    for (a = 0; a < 2; a++) if (s.alive[a]) {
        if (s.up && !s.open[a]) DO("ab"[a], t.open[a] = t.h1[a] = 1; t.pset[a] = 1; for (k = 0; k < t.heaps; k++) { t.lset[k][a] = 1; if (!t.closed[k]) t.sset[k][a] = 1; });
        if (s.open[a]) DO("xy"[a], t.open[a] = 0);
        if (s.open[a]) for (k = 0; k < s.heaps; k++) if (s.bl[k] && !s.given[k][a]) DO("0123"[k] + (a ? 5 : 0), t.given[k][a] = 1; );
        if (!s.open[a]) DO("AB"[a], t.alive[a] = 0);
    }
}
int main(int c, char **v)
{
    struct st s; int r; memset(&s, 0, sizeof s); s.alive[0] = s.alive[1] = 1; N = c > 1 ? atoi(v[1]) : 9; go(s, 0);
    printf("   up to %d events: %ld states\n   L loaded, m block, c/r C library closed/opened again, a b opened, x y closed, 0-2 / 5-7 block of memory 0-2 given to A / B, A B ended, U unloaded\n", N, total);
    for (r = 0; r < 4; r++) printf("   %c: lost for one who HAS it %ld (%s); lost by the letter of H1 %ld (%s); there for good %ld (%s)\n", name[r], really[r], ex[0][r], letter[r], ex[1][r], never[r], ex[2][r]);
    return 0;
}
