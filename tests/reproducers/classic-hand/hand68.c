/* A block that changes hands, without any C library of AROS: the same binaries on AmigaOS 2.0 or later and on AROS m68k. MIT licence.
 * -DLIB: hand68.library. Otherwise the program: it is B, and starts A as a process.
 * Exec's part says what the system does. The part with malloc() says what ONE C library does (libnix: its own malloc.c and free.c, in the
 * library and in the program, set up and ended where its start-up code does that), and nothing about a contract. */
#include <aros/libcall.h>
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <exec/resident.h>
#include <exec/memory.h>
#include <dos/dosextens.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define NAME "hand68.library"
#define SIZE 20000
struct ExecBase *SysBase; struct DosLibrary *DOSBase; unsigned long _MSTEP = 16384;    /* libnix's default */
extern void *malloc(unsigned long); extern void free(void *); extern void __initmalloc(void), __exitmalloc(void);
void NewList(struct List *l) { l->lh_Head = (struct Node *)&l->lh_Tail; l->lh_Tail = NULL; l->lh_TailPred = (struct Node *)l; }    /* amiga.lib's */
static void fill(UBYTE *m) { int i; if (m) for (i = 0; i < SIZE; i++) m[i] = i * 7; }
#ifdef LIB
int first(void) { return -1; }
struct base { struct Library lib; BPTR seg; }; extern const struct Resident tag; static const char name[] = NAME, id[] = NAME " 1.0\r\n"; static APTR kept;
AROS_LH1(struct base *, Open, AROS_LHA(ULONG, v, D0), struct base *, b, 1, L) { AROS_LIBFUNC_INIT b->lib.lib_OpenCnt++; b->lib.lib_Flags &= ~LIBF_DELEXP; return b; AROS_LIBFUNC_EXIT }
AROS_LH0(BPTR, Close, struct base *, b, 2, L) { AROS_LIBFUNC_INIT b->lib.lib_OpenCnt--; return BNULL; AROS_LIBFUNC_EXIT }
AROS_LH1(BPTR, Expunge, AROS_LHA(struct base *, l, D0), struct base *, b, 3, L)
{
    AROS_LIBFUNC_INIT
    BPTR s = b->seg;
    if (b->lib.lib_OpenCnt) { b->lib.lib_Flags |= LIBF_DELEXP; return BNULL; }
    __exitmalloc(); Remove(&b->lib.lib_Node); FreeMem((UBYTE *)b - b->lib.lib_NegSize, b->lib.lib_NegSize + b->lib.lib_PosSize); return s;
    AROS_LIBFUNC_EXIT
}
AROS_LH0(IPTR, Null, struct base *, b, 4, L) { AROS_LIBFUNC_INIT return 0; AROS_LIBFUNC_EXIT }
AROS_LH0(APTR, FromExec, struct base *, b, 5, L) { AROS_LIBFUNC_INIT APTR m = AllocMem(SIZE, MEMF_ANY); fill(m); return m; AROS_LIBFUNC_EXIT }
AROS_LH0(APTR, FromC, struct base *, b, 6, L) { AROS_LIBFUNC_INIT APTR m = malloc(SIZE); fill(m); return m; AROS_LIBFUNC_EXIT }
AROS_LH1(void, Keep, AROS_LHA(APTR, m, A0), struct base *, b, 7, L) { AROS_LIBFUNC_INIT kept = m; AROS_LIBFUNC_EXIT }
AROS_LH0(APTR, Kept, struct base *, b, 8, L) { AROS_LIBFUNC_INIT return kept; AROS_LIBFUNC_EXIT }
static const APTR table[] = { &AROS_SLIB_ENTRY(Open, L, 1), &AROS_SLIB_ENTRY(Close, L, 2), &AROS_SLIB_ENTRY(Expunge, L, 3), &AROS_SLIB_ENTRY(Null, L, 4),
    &AROS_SLIB_ENTRY(FromExec, L, 5), &AROS_SLIB_ENTRY(FromC, L, 6), &AROS_SLIB_ENTRY(Keep, L, 7), &AROS_SLIB_ENTRY(Kept, L, 8), (APTR)-1 };
static AROS_UFH3(struct base *, init, AROS_UFHA(ULONG, d, D0), AROS_UFHA(BPTR, seg, A0), AROS_UFHA(struct ExecBase *, sys, A6))
{
    AROS_USERFUNC_INIT
    struct base *b; SysBase = sys;
    if (!(b = (struct base *)MakeLibrary((APTR)table, NULL, NULL, sizeof(*b), BNULL))) return NULL;
    __initmalloc(); b->lib.lib_Node.ln_Type = NT_LIBRARY; b->lib.lib_Node.ln_Name = (char *)name; b->lib.lib_Version = 1; b->lib.lib_IdString = (APTR)id;
    b->lib.lib_Flags = LIBF_SUMUSED | LIBF_CHANGED; b->seg = seg; AddLibrary(&b->lib); return b;
    AROS_USERFUNC_EXIT
}
const struct Resident tag = { RTC_MATCHWORD, (struct Resident *)&tag, (APTR)(&tag + 1), 0, 1, NT_LIBRARY, 0, (char *)name, (char *)id, (APTR)init };
#else
static int run(void);
__attribute__((section(".aros.startup"))) int first(void) { return run(); }
#define FromExec(b) AROS_LC0(APTR, FromExec, struct Library *, b, 5, L)
#define FromC(b) AROS_LC0(APTR, FromC, struct Library *, b, 6, L)
#define Keep(b, m) AROS_LC1(void, Keep, AROS_LCA(APTR, m, A0), struct Library *, b, 7, L)
#define Kept(b) AROS_LC0(APTR, Kept, struct Library *, b, 8, L)
static void say(const char *f, ...) { VPrintf((STRPTR)f, (APTR)(&f + 1)); Flush(Output()); }
static int whole(UBYTE *m) { int i; if (!m) return 0; for (i = 0; i < SIZE; i++) if (m[i] != (UBYTE)(i * 7)) return 0; return 1; }
/* writes over all memory that is free */
static void churn(void) { struct MinNode *all = NULL, *n; ULONG size, i; Forbid(); while ((size = AvailMem(MEMF_LARGEST) - 64) >= 1024 && size < 0x7fffffff && (n = AllocMem(size, MEMF_ANY))) { for (i = 2; i < size / 4; i += 4) ((ULONG *)n)[i] = 0xEEEEEEEE; n->mln_Succ = all; n->mln_Pred = (APTR)size; all = n; }
  while ((n = all)) { all = n->mln_Succ; FreeMem(n, (ULONG)n->mln_Pred); } Permit(); }
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, NAME); Permit(); return l; }
static void unload(void) { struct Library *l; Forbid(); if ((l = there())) RemLibrary(l); Permit(); Delay(10); if (there()) say("  STILL LOADED\n"); }
enum { E_LIB, E_CLIENT, E_ENTRY, C_LIB, C_OPENED, C_CLIENT, CASES };
static struct Task *me; static volatile int what; static APTR volatile block;
static void a(void)
{
    struct Library *l = OpenLibrary(NAME, 0); APTR m = NULL; __initmalloc();
    if (l) switch (what) {
        case E_LIB: m = FromExec(l); break;
        case E_CLIENT: fill(m = AllocMem(SIZE, MEMF_ANY)); Keep(l, m); break;
        case E_ENTRY: { struct { struct Node n; UWORD count; struct { ULONG reqs, length; } e[1]; } want = { { 0 }, 1, { { MEMF_ANY, SIZE } } }; struct MemList *e = AllocEntry((struct MemList *)&want);
            if (!((ULONG)e & 0x80000000)) { m = e->ml_ME[0].me_Un.meu_Addr; fill(m); Forbid(); AddTail(&FindTask(NULL)->tc_MemEntry, &e->ml_Node); Permit(); Keep(l, m); } } break;
        case C_LIB: case C_OPENED: m = FromC(l); break;
        case C_CLIENT: fill(m = malloc(SIZE)); Keep(l, m); break; }
    block = m; if (l) CloseLibrary(l); __exitmalloc(); Forbid(); Signal(me, SIGBREAKF_CTRL_F);
}
static void one(int k)
{
    static const char *const t[] = { "Exec: a block of the library's AllocMem()", "Exec: a block of the client's AllocMem(), kept by the library", "Exec: a block on the client's tc_MemEntry, kept by the library",
        "libnix: a block of the library's malloc(); B never opened the library", "libnix: the same, B has opened the library and closed it", "libnix: a block of the client's malloc(), kept by the library" };
    struct TagItem p[] = { { NP_Entry, (IPTR)a }, { NP_Name, (IPTR)"hand A" }, { NP_StackSize, 16384 }, { TAG_DONE, 0 } }; struct Library *l; ULONG before; int at_end;
    unload(); what = k; block = NULL; before = AvailMem(MEMF_ANY); SetSignal(0, SIGBREAKF_CTRL_F);
    if (k == C_OPENED && (l = OpenLibrary(NAME, 0))) CloseLibrary(l);
    if (!CreateNewProc(p)) { say("no process\n"); return; } Wait(SIGBREAKF_CTRL_F); Delay(10); churn(); at_end = whole(block);
    say("case %ld: %s\n  got it %ld, library still loaded %ld; A ended: %s", k, t[k], block != NULL, there() != NULL, at_end ? "whole" : "LOST");
    unload(); churn(); say("; library unloaded: %s; %ld bytes missing\n", whole(block) ? "whole" : "LOST", before - AvailMem(MEMF_ANY));
}
static int run(void)
{
    int i; SysBase = *(struct ExecBase **)4; me = FindTask(NULL); if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 36))) return 20;
    say("exec %ld.%ld\n", SysBase->LibNode.lib_Version, SysBase->LibNode.lib_Revision); for (i = 0; i < CASES; i++) one(i); say("hand68: ended\n"); return 0;
}
#endif
