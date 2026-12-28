/* Original project material, MIT licence. Resource tracking as it was begun in 1996/97, completed and evolved: which traits are needed for H2, H3, H5? A MODEL; no AROS.
 * EVERY combination of four traits is judged on EVERY history of up to N events. None is taken for right beforehand.
 *   account of   task: as in 1997                    run: each program that is run, also several in one Shell
 *   noted for    who executes: as in 1997            whose code asks (1997 has this for file and line only)
 *   borrowed     none | until closed | until the borrower ends    (1997 marks borrowed things, "must not be freed", but the lender does not wait for them)
 *   no memory    refuse: as in 1997 | not noted | room was there before
 * World: runs 0 and 1, one after the other in one Shell; run 2 in a task of its own; a library that is loaded up to twice and hands out one block each time.
 * -DJUDGE_OPEN: another judge: a block is somebody's as long as he HAS THE LIBRARY OPEN, instead of H1 (until his end). The rules that are judged are the same.
 * usage: track N */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define CF 36
struct st { char run[3], task[2], n, up, open[3], h1[2][3], rich[2][3], b[2], maker[2], given[2][3]; unsigned long long freed[2], out; };
static long lostreal[CF], lost[CF], late[CF], refused[CF], states; static int N;
#ifdef JUDGE_OPEN
#define RIGHT(l, r) (s.up && s.n == (l) + 1 && s.open[r])
#else
#define RIGHT(l, r) 1
#endif
static const int T[3] = { 0, 0, 1 };
static int kept(struct st *s, int c, int l)
{
    int run = c % 2, code = c / 2 % 2, borrow = c / 4 % 3, room = c / 12, r, m = s->maker[l]; if (!code) return run ? s->run[m] == 1 : s->task[T[m]];
    if (s->up && s->n == l + 1) return 1; if (!borrow) return 0;
    for (r = 0; r < 3; r++) if (s->h1[l][r] && (run ? s->run[r] == 1 : s->task[T[r]]) && (room != 1 || s->rich[l][r]) && (borrow == 2 || (s->n == l + 1 && s->open[r]))) return 1;
    return 0;
}
static void go(struct st s, int n)
{
    struct st t; int c, l, r; states++;
    for (l = 0; l < s.n; l++) if (s.b[l]) { int real = 0, h1 = 0; for (r = 0; r < 3; r++) { real |= s.given[l][r] && s.run[r] == 1 && RIGHT(l, r); h1 |= s.h1[l][r] && s.run[r] == 1 && RIGHT(l, r); }
        for (c = 0; c < CF; c++) if (!(s.out >> c & 1)) { if (!(s.freed[l] >> c & 1) && !kept(&s, c, l)) s.freed[l] |= 1ULL << c; if (s.freed[l] >> c & 1) { lostreal[c] += real; lost[c] += h1; } else late[c] += !h1 && !(s.up && s.n == l + 1); } }
    if (n == N) return;
#define DO(...) do { t = s; __VA_ARGS__; go(t, n + 1); } while (0)
    for (r = 0; r < 3; r++) { if (!s.run[r] && s.task[T[r]] && (r != 1 || s.run[0] == 2)) DO(t.run[r] = 1); if (s.run[r] == 1 && !s.open[r]) DO(t.run[r] = 2); }
    if (s.task[0] && s.run[0] != 1 && s.run[1] != 1) DO(t.task[0] = 0);
    if (s.task[1] && s.run[2] == 2) DO(t.task[1] = 0);
    if (!s.up && s.n < 2) DO(t.up = 1; t.n++);
    if (s.up) { l = s.n - 1; if (!s.open[0] && !s.open[1] && !s.open[2]) DO(t.up = 0);
        for (r = 0; r < 3; r++) if (s.run[r] == 1) { if (!s.open[r]) { DO(t.open[r] = t.h1[l][r] = t.rich[l][r] = 1); if (!s.h1[l][r]) DO(t.open[r] = t.h1[l][r] = 1; for (c = 0; c < 12; c++) if (c / 4 && c / 2 % 2 && !(t.out >> c & 1)) { refused[c]++; t.out |= 1ULL << c; }); }
            else { DO(t.open[r] = 0); if (!s.b[l]) DO(t.b[l] = 1; t.maker[l] = r; t.given[l][r] = 1); else if (!s.given[l][r]) DO(t.given[l][r] = 1); } } }
}
int main(int argc, char **v)
{
    static const char *B[3] = { "none", "until closed", "until his end" }, *M[3] = { "refuse", "not noted", "room before" }; struct st s; int c; memset(&s, 0, sizeof s); s.task[0] = s.task[1] = 1; N = argc > 1 ? atoi(v[1]) : 9; go(s, 0);
    printf("   up to %d events, %ld histories\n   account  noted for      borrowed       no memory    | lost for one who has it  lost by H1  there though nobody of H1 lives  refused\n", N, states);
    for (c = 0; c < CF; c++) { if ((c / 4 % 3 == 0 || !(c / 2 % 2)) && c >= 12) continue;      /* without borrowed notes the fourth trait does nothing */
        if (!(c / 2 % 2) && c >= 4) continue; printf("   %-7s  %-13s  %-13s  %-11s  | %-10ld %-10ld %-10ld %-8ld %s\n", c % 2 ? "run" : "task", c / 2 % 2 ? "whose code" : "who executes", B[c / 4 % 3], c / 4 % 3 ? M[c / 12] : "-", lostreal[c], lost[c], late[c], refused[c], lost[c] || late[c] || refused[c] ? "" : "<- meets all three"); }
    return 0;
}
