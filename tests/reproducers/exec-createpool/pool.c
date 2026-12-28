/* F78. MIT licence. CreatePool() while each of its AllocMem() calls fails in turn: it must give NULL and take nothing,
 * or a pool that works. Also what a pool costs when nothing fails, to compare two systems. An ordinary C program. */
#include <proto/exec.h>
#include <aros/libcall.h>
#include <exec/memory.h>
#include <stdio.h>
#include <string.h>
static APTR old; static struct Task *me; static volatile int left, asked;
static AROS_LH2(APTR, poor, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{
    AROS_LIBFUNC_INIT
    if (FindTask(NULL) == me) { asked++; if (left > 0 && !--left) return NULL; }
    return AROS_CALL2(APTR, old, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase);
    AROS_LIBFUNC_EXIT
}
static int works(APTR p) /* small ones, and one larger than a puddle */
{
    UBYTE *b[64]; int i, j, ok = 1; ULONG n;
    for (i = 0; i < 64; i++) { n = i == 63 ? 200000 : 16 + i * 40; if ((b[i] = AllocPooled(p, n))) memset(b[i], i + 1, n); else ok = 0; }
    for (i = 0; i < 64; i++) if (b[i]) { n = i == 63 ? 200000 : 16 + i * 40; for (j = 0; j < (int)n; j++) if (b[i][j] != i + 1) ok = 0; FreePooled(p, b[i], n); }
    return ok;
}
int main(void)
{
    static const ULONG kind[] = { MEMF_ANY, MEMF_ANY | MEMF_CLEAR, MEMF_ANY | MEMF_SEM_PROTECTED }; static const ULONG puddle[] = { 1024, 4096, 65536 };
    int k, s, n, r, bad = 0; IPTR m, cost; APTR p;
    me = FindTask(NULL); printf("begins\n"); fflush(stdout); p = CreatePool(MEMF_ANY, 4096, 1024); if (p) { works(p); DeletePool(p); }
    old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
    for (k = 0; k < 3; k++) for (s = 0; s < 3; s++) for (n = 0; n < 4; n++)
    {
        int refused = 0, right = 1, hit = 0; cost = 0; m = AvailMem(MEMF_ANY);
        for (r = 0; r < 20; r++)
        {
            asked = 0; left = n; p = CreatePool(kind[k], puddle[s], puddle[s] / 2); if (n && !left) hit++; left = 0;
            if (!r) cost = m - AvailMem(MEMF_ANY);
            if (!p) refused++; else { if (!works(p)) right = 0; DeletePool(p); }
        }
        m -= AvailMem(MEMF_ANY); r = right && !m && (hit ? refused == 20 : !refused); bad += !r;
        printf("%s flags %05lx puddle %5lu, call %d fails: %d refused, %ld bytes stay; a pool takes %ld, %d calls\n", r ? "ok " : "NOT", (unsigned long)kind[k], (unsigned long)puddle[s], n, refused, (long)m, (long)cost, asked); fflush(stdout);
    }
    SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); printf("pool: %d wrong\n", bad); return bad ? 10 : 0;
}
