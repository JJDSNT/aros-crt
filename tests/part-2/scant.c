/* Original project material, MIT licence. Memory is short for a moment while a library is loaded: each allocation of the opener fails in turn, once. If the opening succeeds all the same, is the library as good as ever?
 * Then it gives a block, is closed and unloaded, and the block is looked at (H2, H5, G2), 30 more rounds must not cost anything. usage: scant */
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
static APTR old; static struct Task *me; static volatile int on, left, hit; static volatile IPTR which;
static AROS_LH2(APTR, poor, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT if (on && FindTask(NULL) == me && left > 0 && !--left) { hit = 1; which = size; return NULL; } return AROS_CALL2(APTR, old, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
/* Does anybody still write into memory that was given back? We hold what is free, somebody opens libraries meanwhile, and we look */
static int damaged; static void damage(int n, int quiet)
{
    static struct { unsigned char *m; int size; } a[600]; static const int size[] = { 66000, 21000, 5200, 2600, 1200, 640, 400, 300, 150, 96, 64, 32 }; int i, k, at = 0; struct Library *l;
    for (i = 0; i < 600; i++) { a[i].size = size[i % 12]; if ((a[i].m = AllocMem(a[i].size, MEMF_ANY))) memset(a[i].m, 0xEE, a[i].size); }
    if ((l = OpenLibrary("stdc.library", 0))) CloseLibrary(l); if ((l = OpenLibrary(LIB, 0))) CloseLibrary(l); unload();
    for (i = 0; i < 600; i++) if (a[i].m) { for (k = 0; k < a[i].size; k++) if (a[i].m[k] != 0xEE) { if (!at++) printf("  NOT: after %d (%ld) somebody writes into memory that is ours: %lx + %d of %d is %02x\n", n, (long)which, (long)a[i].m, k, a[i].size, a[i].m[k]); break; } FreeMem(a[i].m, a[i].size); }
    damaged += !!at;
}
int main(void)
{
    int n, refused = 0, bad = 0, tried = 0, r; unsigned char *m; IPTR a = 0, before = 0; me = FindTask(NULL); m = take(); unload(); free(m);
    Forbid(); old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33)); Permit();
    for (r = 0; r < 2; r++) { if (r) a = AvailMem(MEMF_ANY); for (n = 1; n < 300; n++) {
        struct Library *l; IPTR f = AvailMem(MEMF_ANY); if (r && n > 1 && f != before) printf("  %d: %ld bytes stay\n", n - 1, (long)(before - f)); before = AvailMem(MEMF_ANY); hit = 0; left = n; on = 1; l = OpenLibrary(LIB, 0); on = 0; if (!hit) { if (l) CloseLibrary(l); unload(); break; }
        if (!r) damage(n, 0);
        if (!r) tried++; if (!l) { if (!r) { refused++; printf("  refused at %d (%ld)\n", n, (long)which); } unload(); continue; }
        m = More(l, 5000); CloseLibrary(l); if (!unload()) puts("NOT unloaded"); if (!r) churn(); if (!whole(m)) { bad++; printf("  at %d (%ld): %s\n", n, (long)which, m ? "LOST" : "no block"); } else { if (!r) printf("  at %d (%ld): opened, whole\n", n, (long)which); free(m); } } }
    a -= AvailMem(MEMF_ANY); Forbid(); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); Permit();
    printf("%d times damaged memory; ", damaged); printf("%s scant: %d allocations failed in turn, %d openings refused, %d blocks wrong, second time through %ld bytes\n", bad || damaged ? "NOT" : "ok ", tried, refused, bad, (long)a); return 0;
}
