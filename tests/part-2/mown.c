/* Original project material, MIT licence. Step 1 of part 2: a block names its owner. Uses only the public functions of stdc.library, called by their vectors.
 *  mown spill   F77: a program leaves by Exit(); the next one in this process allocates 200000 bytes, does not free them and ends as it should. They have to come back
 *  mown nested  a program gives a block to one that it runs, which frees it, and gets another one back; the same with realloc(), and with aligned_alloc()
 *  mown two     two openings in one run: two states for rand(), memory that may cross
 *  mown late    the block of a program that was run and has ended is NOT asked for: only that the others stay whole
 *  mown fail    each allocation of an opening is made to fail in turn: it opens or not, and nothing is lost
 *  mown fall    the same for posixc, stdcio and stdc, as a program with startup code opens them
 *  mown falz    the same for z1, which opens others when it is opened
 *  mown pool    F78, exec alone: CreatePool() while each of its allocations fails
 *  mown wrong   wrong case: 200000 bytes are lost on purpose, and have to be reported */
#include "probe.h"
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#ifndef LEAVE
#define LEAVE() Exit(0)
#endif
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
#define Malloc(b, n) CALL(b, L_malloc, void *(*)(IPTR))(n)
#define Free(b, p) CALL(b, L_free, void (*)(void *))(p)
#define Realloc(b, p, n) CALL(b, L_realloc, void *(*)(void *, IPTR))(p, n)
#define Aligned(b, a, n) CALL(b, L_aligned, void *(*)(IPTR, IPTR))(a, n)
#define SRand(b, n) CALL(b, L_srand, void (*)(unsigned))(n)
#define Rand(b) CALL(b, L_rand, int (*)(void))()
enum { L_rand = 322, L_srand, L_free = 325, L_malloc, L_aligned, L_realloc };
static int wide, bad; static void check(const char *what, int ok) { if (!ok) bad = 1; say(S("%s %s\n"), S(ok ? "ok " : "NOT"), S(what)); }
static void fill(UBYTE *m, int n, int v) { int i; for (i = 0; i < n; i++) m[i] = (UBYTE)(i * 7 + v); }
static int whole(UBYTE *m, int n, int v) { int i; if (!m) return 0; for (i = 0; i < n; i++) if (m[i] != (UBYTE)(i * 7 + v)) return 0; return 1; }
static struct { UBYTE *give, *grow, *align, *back; int right; } *box;
static APTR old, oldpool; static struct Task *me; static volatile int left, turn, reached, inside;
static AROS_LH2(APTR, poor, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT if (FindTask(NULL) == me && !inside && left > 0 && !--left) return NULL; return AROS_CALL2(APTR, old, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
/* F78: exec's CreatePool() does not notice that TLSF got no memory for its index, and uses it. So here a pool as a whole is refused, or none of it */
static AROS_LH3(APTR, poorpool, AROS_LHA(ULONG, flags, D0), AROS_LHA(IPTR, puddle, D1), AROS_LHA(IPTR, thresh, D2), struct ExecBase *, SysBase, 116, Exec)
{ AROS_LIBFUNC_INIT APTR p; int mine = FindTask(NULL) == me; if (mine && left > 0 && !--left) return NULL; if (mine) inside++; p = AROS_CALL3(APTR, oldpool, AROS_LCA(ULONG, flags, D0), AROS_LCA(IPTR, puddle, D1), AROS_LCA(IPTR, thresh, D2), struct ExecBase *, SysBase); if (mine) inside--; return p; AROS_LIBFUNC_EXIT }
static void go(BPTR seg, const char *a) { int n = 0; while (a[n]) n++; RunCommand(seg, 65536, (STRPTR)a, n); }
static LONG run(char *args, ULONG length)
{
    struct Library *b = NULL, *c; BPTR seg; IPTR m; int i, k; UBYTE *p, *q;
    if (args[0] != 'F' && !(b = OpenLibrary("stdc.library", 0))) return 20;
    if (args[0] == 'X') { p = Malloc(b, 100); fill(p, 100, 1); LEAVE(); }                       /* as a child: leaves by Exit() */
    if (args[0] == 'Y') { p = Malloc(b, 200000); if (p) fill(p, 200000, 2); CloseLibrary(b); return 0; }
    if (args[0] == 'Z') { p = AllocMem(200000, MEMF_ANY); CloseLibrary(b); return 0; }
    if (args[0] == 'F') { struct Library *e = NULL, *f = NULL; left = turn; if (wide == 2) e = OpenLibrary("z1.library", 0); else if (wide) { e = OpenLibrary("posixc.library", 0); f = OpenLibrary("stdcio.library", 0); } if ((c = OpenLibrary("stdc.library", 0))) { p = Malloc(c, 50); if (p) Free(c, p); CloseLibrary(c); } if (f) CloseLibrary(f); if (e) CloseLibrary(e); reached = left; left = 0; return 0; }
    if (args[0] == 'O') { CloseLibrary(b); return 0; }
    if (args[0] == 'N') { box = 0; for (i = 1, m = 0; args[i] >= '0'; i++) m = m * 16 + (args[i] <= '9' ? args[i] - '0' : args[i] - 'a' + 10); box = (void *)m;
        box->right = whole(box->give, 3000, 3) && whole(box->grow, 3000, 4) && whole(box->align, 3000, 5); Free(b, box->give); box->grow = Realloc(b, box->grow, 9000); box->right &= whole(box->grow, 3000, 4); Free(b, box->align); Free(b, box->grow);
        for (i = 0; i < 20; i++) { p = Malloc(b, 3000); fill(p, 3000, 9); if (i & 1) Free(b, p); } CloseLibrary(b); return 0; }
    if (args[0] == 'p') { APTR pool; int n; CloseLibrary(b); me = FindTask(NULL); old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33));
        for (n = 1; n < 6; n++) { say(S("   CreatePool() without its allocation %id\n"), (IPTR)n); left = n; pool = CreatePool(MEMF_ANY, 65536, 4096); left = 0; if (pool) { say(S("   gives %p\n"), S(pool)); DeletePool(pool); } }
        SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); return 0; }
    if (!(seg = LoadSeg("C:mown"))) return 20;
    if (args[0] == 's' || args[0] == 'w') {
        go(seg, "O\n"); go(seg, "X\n"); m = AvailMem(MEMF_ANY); go(seg, args[0] == 's' ? "Y\n" : "Z\n"); m -= AvailMem(MEMF_ANY); say(S("   the program that ended as it should left %id bytes\n"), m); check("spill: what a program does not free comes back when it ends, whoever ran before", (SIPTR)m < 100000); }
    else if (args[0] == 'n') {
        char a[24]; IPTR v; go(seg, "O\n"); box = AllocMem(sizeof *box, MEMF_ANY | MEMF_CLEAR);
        for (k = 0; k < 3; k++) { p = box->give = Malloc(b, 3000); fill(p, 3000, 3); p = box->grow = Malloc(b, 3000); fill(p, 3000, 4); p = box->align = Aligned(b, 256, 3000); fill(p, 3000, 5); q = Malloc(b, 3000); fill(q, 3000, 6);
            a[0] = 'N'; for (i = 0, v = (IPTR)box; i < 2 * sizeof v; i++, v <<= 4) { int d = v >> (8 * sizeof v - 4); a[1 + i] = d < 10 ? '0' + d : 'a' + d - 10; } a[1 + i] = '\n'; a[2 + i] = 0; go(seg, a);
            check("nested: the program that was run found the blocks whole, freed and grew them", box->right); check("nested: what stayed here is whole", whole(q, 3000, 6)); p = Malloc(b, 3000); fill(p, 3000, 7); check("nested: and new blocks do not lie in it", whole(q, 3000, 6)); Free(b, p); Free(b, q); }
        FreeMem(box, sizeof *box); }
    else if (args[0] == 't') { int x, y; c = OpenLibrary("stdc.library", 0); SRand(b, 5); SRand(c, 5); x = Rand(b); Rand(b); Rand(b); y = Rand(c); check("two: each opening has a state of its own", c != b && x == y);
        p = Malloc(b, 5000); fill(p, 5000, 1); q = Malloc(c, 5000); fill(q, 5000, 2); Free(c, p); check("two: memory may cross", whole(q, 5000, 2)); CloseLibrary(c); check("two: a block stays when the opening it came through is closed", whole(q, 5000, 2)); Free(b, q); }
    else if (args[0] == 'f') { int n, opened = 0, lost = 0; wide = args[2] != 'l' ? 0 : args[3] == 'z' ? 2 : 1; UnLoadSeg(seg); seg = Cli()->cli_Module; /* ourselves: the counters are common */ me = FindTask(NULL); old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33)); oldpool = SetFunction((struct Library *)SysBase, -116 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poorpool, Exec, 116)); turn = 10000; go(seg, "F\n"); say(S("   one opening asks %id times for memory\n"), (IPTR)10000 - reached);
        turn = 0; for (i = 0; i < 2; i++) go(seg, "F\n"); for (n = 1; n < 200 && !opened; n++) { IPTR was = AvailMem(MEMF_ANY), later; turn = n; go(seg, "F\n"); opened = reached; m = was - AvailMem(MEMF_ANY);
            if (m) { Delay(100); later = was - AvailMem(MEMF_ANY); lost = 1; say(S("   allocation %id fails: %id bytes lost"), (IPTR)n, m); say(S(", two seconds later %id\n"), later, 0); } }
        SetFunction((struct Library *)SysBase, -116 * LIB_VECTSIZE, oldpool); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); say(S("   %id allocations failed in turn\n"), (IPTR)n - 2); check("fail: nothing is lost", !lost && opened); seg = BNULL; }
    UnLoadSeg(seg); CloseLibrary(b); return bad ? 10 : 0;
}
