/* A library made by hand, without genmodule and C library: says in whose name it was loaded, and
 * enters a function of its own. MIT licence.   -DKIND=, -DNAME= */
#include <aros/libcall.h>
#include <aros/asmcall.h>
#include <exec/resident.h>
#include <exec/libraries.h>
#include <exec/execbase.h>
#include <utility/hooks.h>
#include <dos/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include "loadshared.h"
#define TYPE (KIND == DEV ? NT_DEVICE : KIND == RES ? NT_RESOURCE : NT_LIBRARY)
struct base { struct Library lib; BPTR seg; struct ExecBase *sys; struct Library *inner; };
static struct OwnerClient client; static ULONG canary = 0x5afe5afe;
struct ExecBase *SysBase;
static int start(void) { return -1; }
int first(void) { return start(); }
extern const struct Resident tag; static const char name[] = NAME, id[] = NAME " 1.0\r\n";
static struct lib_seen *seen(void) { struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED); return s ? &s->lib[KIND] : NULL; }
static void ended(struct OwnerClient *c, ULONG phase, ULONG how)
{
    struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED);
    if (!s) return;
    Forbid(); s->ends++; Permit();
    s->lib[KIND].end++; s->lib[KIND].how = how; s->lib[KIND].end_at = ++s->count; s->lib[KIND].broken |= canary != 0x5afe5afe || phase != OCP_END;
}
AROS_LH1(struct base *, Open, AROS_LHA(ULONG, v, D0), struct base *, b, 1, L) { AROS_LIBFUNC_INIT b->lib.lib_OpenCnt++; b->lib.lib_Flags &= ~LIBF_DELEXP; { struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED); if (s && s->opening) s->opening(KIND); } return b; AROS_LIBFUNC_EXIT }
AROS_LH0(BPTR, Close, struct base *, b, 2, L) { AROS_LIBFUNC_INIT b->lib.lib_OpenCnt--; return BNULL; AROS_LIBFUNC_EXIT }
#if KIND == HOLDS
static struct Library *held;
AROS_LH1(struct Library *, DOpen, AROS_LHA(ULONG, v, D0), struct Library *, b, 1, D) { AROS_LIBFUNC_INIT b->lib_OpenCnt++; return b; AROS_LIBFUNC_EXIT }
AROS_LH0(BPTR, DClose, struct Library *, b, 2, D) { AROS_LIBFUNC_INIT b->lib_OpenCnt--; return BNULL; AROS_LIBFUNC_EXIT }
AROS_LH1(BPTR, DExpunge, AROS_LHA(struct Library *, d, D0), struct Library *, b, 3, D)
{
    AROS_LIBFUNC_INIT
    struct lib_seen *me = seen(); if (me) me->asked++;
    Remove(&b->lib_Node); FreeMem((UBYTE *)b - b->lib_NegSize, b->lib_NegSize + b->lib_PosSize); held = NULL; return BNULL;
    AROS_LIBFUNC_EXIT
}
AROS_LH0(IPTR, DNull, struct Library *, b, 4, D) { AROS_LIBFUNC_INIT return 0; AROS_LIBFUNC_EXIT }
static const APTR dtable[] = { &AROS_SLIB_ENTRY(DOpen, D, 1), &AROS_SLIB_ENTRY(DClose, D, 2), &AROS_SLIB_ENTRY(DExpunge, D, 3), &AROS_SLIB_ENTRY(DNull, D, 4), (APTR)-1 };
static void hold(void)
{
    if ((held = MakeLibrary(dtable, NULL, NULL, sizeof(*held), BNULL))) { held->lib_Node.ln_Type = NT_DEVICE; held->lib_Node.ln_Name = HELD; held->lib_Version = 1; AddDevice((struct Device *)held); }
}
/* the code goes next; a device that is still there is noted, and taken away by hand, or the guest would go down */
static void let_go(void)
{
    if (held) RemDevice((struct Device *)held);
    if (held) { struct lib_seen *me = seen(); if (me) me->broken = 1; AROS_LVO_CALL1(BPTR, AROS_LCA(struct Library *, held, D0), struct Library *, held, 3, ); }
}
#else
#define hold()
#define let_go()
#endif
AROS_LH1(BPTR, Expunge, AROS_LHA(struct base *, d, D0), struct base *, b, 3, L)
{
    AROS_LIBFUNC_INIT
    BPTR seg = b->seg; struct lib_seen *me = seen(); struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED);
    if (me && me->loading) { me->asked++; return BNULL; }
    if (b->lib.lib_OpenCnt) { b->lib.lib_Flags |= LIBF_DELEXP; return BNULL; }
    Remove(&b->lib.lib_Node); if (me) me->expunged_at = ++s->count;
    let_go();
    if (b->inner) CloseLibrary(b->inner);
    FreeMem((UBYTE *)b - b->lib.lib_NegSize, b->lib.lib_NegSize + b->lib.lib_PosSize); return seg;
    AROS_LIBFUNC_EXIT
}
AROS_LH0(IPTR, Null, struct base *, b, 4, L) { AROS_LIBFUNC_INIT return 0; AROS_LIBFUNC_EXIT }
static const APTR table[] = { &AROS_SLIB_ENTRY(Open, L, 1), &AROS_SLIB_ENTRY(Close, L, 2), &AROS_SLIB_ENTRY(Expunge, L, 3), &AROS_SLIB_ENTRY(Null, L, 4), (APTR)-1 };
static AROS_UFH3(struct base *, init, AROS_UFHA(APTR, d, D0), AROS_UFHA(BPTR, seg, A0), AROS_UFHA(struct ExecBase *, sys, A6))
{
    AROS_USERFUNC_INIT
    struct lib_seen *me; struct Library *TaskResBase; struct TaskContext *c; struct base *b;
    SysBase = sys; TaskResBase = OpenResource("task.resource"); me = seen(); if (!me) return NULL;
    c = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(FALSE) : NULL; me->owner = c ? c->tcx_Owner : NULL; me->task = FindTask(NULL); me->seg = seg; me->canary = &canary;
    if (c && KIND != EMPTY) { client.oc_Function = ended; client.oc_Flags = OCF_ENDONLY; me->entered = AddOwnerClient(c->tcx_Owner, &client); if (me->entered) { Forbid(); ((struct load_shared *)FindSemaphore(SHARED))->inits++; Permit(); } }
    if (KIND != HOLDS) {
    { struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED); if (s->during) { s->during(KIND); if (c) me->broken |= CurrentTaskContext(FALSE) != c; } }
    if (((struct load_shared *)FindSemaphore(SHARED))->refuse == KIND + 1) return NULL; }
    if (KIND == LEAVES) BeginTaskContext(NULL, TOK_RUN);
    if (KIND == FAILS || KIND == LEAVES) return NULL;
    b = (struct base *)MakeLibrary(table, NULL, NULL, sizeof(*b), BNULL); if (!b) return NULL;
    b->lib.lib_Node.ln_Type = TYPE; b->lib.lib_Node.ln_Name = (char *)name; b->lib.lib_Version = 1; b->lib.lib_IdString = (APTR)id; b->lib.lib_Flags = LIBF_CHANGED | LIBF_SUMUSED;
    b->seg = seg; b->sys = sys;
    if (KIND == HOLDS) {
    AddLibrary(&b->lib);     /* in the list before it is ready, as libraries without RTF_AUTOINIT may */
    hold();
    { struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED); if (s->during) { s->during(KIND); if (c) me->broken |= CurrentTaskContext(FALSE) != c; } }
    { struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED); if (s->refuse == KIND + 1) { let_go(); { Forbid(); Remove(&b->lib.lib_Node); FreeMem((UBYTE *)b - b->lib.lib_NegSize, b->lib.lib_NegSize + b->lib.lib_PosSize); Permit(); } return NULL; } }
    }
    if (KIND == OUTER) { b->inner = OpenLibrary("l0.library", 0); if (!b->inner) { Forbid(); ((struct load_shared *)FindSemaphore(SHARED))->denied++; Permit(); } if (c) me->broken |= CurrentTaskContext(FALSE) != c; }
    if (KIND == SLOW) me->loading = 1;
    if (KIND == DEV) AddDevice((struct Device *)b); else if (KIND == RES) AddResource(b); else if (KIND != HOLDS) AddLibrary(&b->lib);
    if (KIND == SLOW) { Signal((struct Task *)((struct load_shared *)FindSemaphore(SHARED))->parent, SIGBREAKF_CTRL_E); { struct load_shared *s = (struct load_shared *)FindSemaphore(SHARED); while (!s->go) Wait(SIGBREAKF_CTRL_D); } me->loading = 0; }
    return b;
    AROS_USERFUNC_EXIT
}
const struct Resident tag = { RTC_MATCHWORD, (struct Resident *)&tag, (APTR)(&tag + 1), 0, 1, TYPE, 0, (char *)name, (char *)id, (APTR)init };
