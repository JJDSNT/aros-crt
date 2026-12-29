/* Original project material, MIT licence. What does a library that forgot its blocks leave behind, allocation by allocation? As lent f; everything that is taken and given back with AllocMem() and FreeMem() is put down in one round. usage: stay */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#define LIB "givethree.library"
#define CALL(b, n, type) ((type)__AROS_GETVECADDR(b, n))
#define More(b, n) CALL(b, 7, unsigned char *(*)(int))(n)
#define Back(b, m) CALL(b, 9, void (*)(void *))(m)
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, LIB); Permit(); return l; }
static int unload(void) { struct Library *l; int i; for (i = 0; i < 20 && there(); i++) { Forbid(); l = there(); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there()) Delay(2); } return !there(); }
static void churn(void) { static APTR a[200]; int i, k; for (i = 0; i < 200; i++) if ((a[i] = AllocMem(i < 40 ? 66000 : 5100, MEMF_ANY))) memset(a[i], 0xEE, i < 40 ? 66000 : 5100); for (i = 0; i < 200; i++) if (a[i]) FreeMem(a[i], i < 40 ? 66000 : 5100); }
static int whole(unsigned char *m) { int i; if (!m) return 0; for (i = 0; i < 5000; i++) if (m[i] != (unsigned char)(i * 7)) return 0; return 1; }
static unsigned char *take(void) { struct Library *l = OpenLibrary(LIB, 0); unsigned char *m = l ? More(l, 5000) : NULL; if (l) CloseLibrary(l); return m; }
static APTR olda, oldf; static volatile int on; static int n; static struct { void *p; IPTR size; int gone; } a[2000];
static AROS_LH2(APTR, take_, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT APTR p = AROS_CALL2(APTR, olda, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase); if (on && p) { Forbid(); if (n < 2000) { a[n].p = p; a[n].size = size; a[n++].gone = 0; } Permit(); } return p; AROS_LIBFUNC_EXIT }
static AROS_LH2(void, give_, AROS_LHA(APTR, p, A1), AROS_LHA(IPTR, size, D0), struct ExecBase *, SysBase, 35, Exec)
{ AROS_LIBFUNC_INIT int i; if (on) { Forbid(); for (i = n - 1; i >= 0 && !(a[i].p == p && !a[i].gone); i--); if (i >= 0) a[i].gone = 1; Permit(); } AROS_CALL2(void, oldf, AROS_LCA(APTR, p, A1), AROS_LCA(IPTR, size, D0), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
int main(void)
{
    int i; IPTR f, sum = 0; for (i = 0; i < 10; i++) { unsigned char *m = take(); unload(); free(m); }
    Forbid(); olda = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(take_, Exec, 33)); oldf = SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, AROS_SLIB_ENTRY(give_, Exec, 35)); Permit();
    f = AvailMem(MEMF_ANY); on = 1; { unsigned char *m = take(); unload(); free(m); } on = 0; f -= AvailMem(MEMF_ANY);
    Forbid(); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, olda); SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, oldf); Permit();
    for (i = 0; i < n; i++) if (!a[i].gone) { printf("  stays: %ld\n", (long)a[i].size); sum += a[i].size; }
    printf("stay: %d taken, %ld bytes of them stay, %ld bytes less in the system\n", n, (long)sum, (long)f); return 0;
}
