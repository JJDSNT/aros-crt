/* Original project material, MIT licence. Are the openings noted for Exit() (tcx_Openings) and the holders of memory two records of ONE fact?
 * Every history of up to N events of one run is played, and both records are computed as lddemon.c keeps them. Two histories with the same one and
 * another other show that the first does not contain the second. No AROS. usage: books N
 * o p: the startup code / the program opens library 1 (it hands out memory)    q: the program opens library 2 (it does not)
 * c d: library 1 / 2 is closed    r: the C library is started, the program runs    t: a thread of the program opens library 1 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char ev[] = "opqcdrt"; struct st { int run, n[3], cnt1, cnt2, thr, holds; };
static int play(const char *h, struct st *s)
{
    memset(s, 0, sizeof *s);
    for (; *h; h++) switch (*h) {
    case 'o': if (s->run) return 0; s->n[0]++; s->cnt1++; s->holds = 1; break;
    case 'p': if (!s->run) s->n[1]++; s->cnt1++; s->holds = 1; break;
    case 'q': if (!s->run) s->n[2]++; s->cnt2++; break;
    case 'c': if (!s->cnt1) return 0; s->cnt1--; if (!s->run) { if (s->n[1]) s->n[1]--; else if (s->n[0]) s->n[0]--; } break;
    case 'd': if (!s->cnt2) return 0; s->cnt2--; if (!s->run && s->n[2]) s->n[2]--; break;
    case 'r': if (s->run) return 0; s->run = 1; break;
    case 't': s->thr = 1; s->cnt1++; s->holds = 1; break; }
    return 1;
}
int main(int c, char **v)
{
    int N = c > 1 ? atoi(v[1]) : 5, len, i, a, n1 = 0, n2 = 0; long total = 0; static char first[4096][2][12]; static long seen[4096][2]; char h[12]; int idx[12]; struct st s;
    for (len = 0; len <= N; len++) for (memset(idx, 0, sizeof idx); ; ) {
        for (i = 0; i < len; i++) h[i] = ev[idx[i]]; h[len] = 0;
        if (play(h, &s)) { total++; a = (s.n[0] & 7) | (s.n[1] & 7) << 3 | (s.n[2] & 7) << 6 | s.run << 9; if (!seen[a][s.holds]++) strcpy(first[a][s.holds], h); }
        for (i = 0; i < len && ++idx[i] == 7; i++) idx[i] = 0; if (i == len) break; }
    for (a = 0; a < 4096; a++) if (seen[a][0] && seen[a][1]) { if (n1++ < 3) printf("   the SAME openings noted, holder differs: \"%s\" no, \"%s\" yes\n", first[a][0], first[a][1]); }
    for (a = 0; a < 4096; a++) n2 += seen[a][1] > 0;
    printf("   %ld histories. %d states of the openings do not tell who holds. The holder record alone, \"yes\", goes with %d different states of the openings\n", total, n1, n2); return 0;
}
