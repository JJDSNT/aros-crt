/* f69a.library (-DA) and f69b.library: made by hand. MIT licence. */
#include "classic.h"
struct ExecBase *SysBase; struct DosLibrary *DOSBase;
int first(void) { return -1; }
#ifdef A
#define NAME "f69a.library"
#else
#define NAME "f69b.library"
#endif
struct base { struct Library lib; BPTR seg; };
extern const struct Resident tag; static const char name[] = NAME, id[] = NAME " 1.0\r\n";
static struct shared *sh;
AROS_LH1(struct base *, Open, AROS_LHA(ULONG, v, D0), struct base *, b, 1, L) { AROS_LIBFUNC_INIT b->lib.lib_OpenCnt++; b->lib.lib_Flags &= ~LIBF_DELEXP; return b; AROS_LIBFUNC_EXIT }
AROS_LH0(BPTR, Close, struct base *, b, 2, L) { AROS_LIBFUNC_INIT b->lib.lib_OpenCnt--; return BNULL; AROS_LIBFUNC_EXIT }
AROS_LH1(BPTR, Expunge, AROS_LHA(struct base *, l, D0), struct base *, b, 3, L)
{
    AROS_LIBFUNC_INIT
    BPTR s = b->seg;
    if (b->lib.lib_OpenCnt) { b->lib.lib_Flags |= LIBF_DELEXP; return BNULL; }
    Remove(&b->lib.lib_Node); FreeMem((UBYTE *)b - b->lib.lib_NegSize, b->lib.lib_NegSize + b->lib.lib_PosSize); return s;
    AROS_LIBFUNC_EXIT
}
AROS_LH0(IPTR, Null, struct base *, b, 4, L) { AROS_LIBFUNC_INIT return 0; AROS_LIBFUNC_EXIT }
static const APTR table[] = { &AROS_SLIB_ENTRY(Open, L, 1), &AROS_SLIB_ENTRY(Close, L, 2), &AROS_SLIB_ENTRY(Expunge, L, 3), &AROS_SLIB_ENTRY(Null, L, 4), (APTR)-1 };
static struct base *make(BPTR seg)
{
    struct base *b;
    if ((b = (struct base *)MakeLibrary((APTR)table, NULL, NULL, sizeof(*b), BNULL))) {
        b->lib.lib_Node.ln_Type = NT_LIBRARY; b->lib.lib_Node.ln_Name = (char *)name; b->lib.lib_Version = 1; b->lib.lib_IdString = (APTR)id; b->lib.lib_Flags = LIBF_SUMUSED | LIBF_CHANGED; b->seg = seg; AddLibrary(&b->lib); }
    return b;
}
#ifdef A
static BOOL listed(void) { return sh->what == C_LISTED; }
static void helper(void)            /* a process that the init of f69a waits for */
{
    struct Library *l;
    sh->helper = 1;
    l = OpenLibrary(sh->what == C_ROM ? "utility.library" : sh->what == C_SAME ? "f69a.library" : "f69b.library", 0);
    sh->got = l; sh->helper_during = !sh->init_done; sh->helper = 2;
    if (l) CloseLibrary(l);
}
#endif
static AROS_UFH3(struct base *, init, AROS_UFHA(ULONG, d, D0), AROS_UFHA(BPTR, seg, A0), AROS_UFHA(struct ExecBase *, sys, A6))
{
    AROS_USERFUNC_INIT
    struct base *b = NULL; int i;
    SysBase = sys; Forbid(); sh = (struct shared *)FindSemaphore(SHARED); Permit(); if (!sh) return NULL;
    DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 36);
#ifdef A
    sh->a_by = FindTask(NULL); sh->a_start = ++sh->seq; if (listed() && !(b = make(seg))) return NULL;
    sh->inits++; copy(sh->init_task, FindTask(NULL)->tc_Node.ln_Name);
    if (sh->what == C_NEST || sh->what == C_CIRCLE || sh->what == C_LISTED || sh->what == C_ENDS) { if ((sh->nested = OpenLibrary("f69b.library", 0))) CloseLibrary(sh->nested); }
    else if (sh->what != C_PLAIN) {
        struct TagItem t[] = { { NP_Entry, (IPTR)helper }, { NP_Name, (IPTR)"f69 helper" }, { NP_StackSize, 16384 }, { TAG_DONE, 0 } };
        sh->waited = -1;
        if (CreateNewProc(t) && sh->what == C_CROSS) {     /* somebody else asks for f69b first; then we do */
            Delay(50); if ((sh->nested = OpenLibrary("f69b.library", 0))) CloseLibrary(sh->nested); sh->waited = 0; }
        else for (i = 0; i < LIMIT; i += 5) { if (sh->helper == 2) { sh->waited = i; break; } Delay(5); }
    }
#else
    sh->b_by = FindTask(NULL); sh->b_start = ++sh->seq; sh->b_inits++; copy(sh->b_task, FindTask(NULL)->tc_Node.ln_Name);
    if ((sh->what == C_CIRCLE && sh->b_inits < 3) || sh->what == C_LISTED || (sh->what == C_ENDS && sh->b_inits == 1)) { struct Library *l = OpenLibrary("f69a.library", 0); sh->got = l; if (l) CloseLibrary(l); }
#endif
    if (DOSBase) CloseLibrary((struct Library *)DOSBase);
    if (!b) b = make(seg);
#ifdef A
    sh->a_end = ++sh->seq; sh->init_done = 1;
#else
    sh->b_end = ++sh->seq;
#endif
    return b;
    AROS_USERFUNC_EXIT
}
const struct Resident tag = { RTC_MATCHWORD, (struct Resident *)&tag, (APTR)(&tag + 1), 0, 1, NT_LIBRARY, 0, (char *)name, (char *)id, (APTR)init };
