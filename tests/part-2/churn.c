/* Original project material, MIT licence. Takes all free memory, piece by piece down to 64 bytes, writes over it and gives it back. No C library: whatever was
 * given back too early is overwritten, wherever it lay. Nothing is unloaded for it. docs/one-crt-for-a-module.md     usage: churn     prints how many bytes, and how many are left untouched */
#include <aros/asmcall.h>
#include <exec/memory.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
__startup AROS_PROCH(Start, argstr, argsize, SysBase)
{
    AROS_PROCFUNC_INIT
    struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary((CONST_STRPTR)"dos.library", 0);
    struct MinNode *all = NULL, *n; IPTR size, i, a[2] = { 0, 0 };
    Forbid();       /* nobody else asks meanwhile */
    for (size = AvailMem(MEMF_LARGEST); size >= 64; ) {
        if (!(n = AllocMem(size & ~(IPTR)15, MEMF_ANY | MEMF_NO_EXPUNGE))) { size = size > 4096 ? size - size / 16 : size - 16; continue; }
        size &= ~(IPTR)15; for (i = 0; i < size / sizeof(IPTR); i++) ((IPTR *)n)[i] = (IPTR)0x5A5A5A5A5A5A5A5AULL;
        n->mln_Succ = all; n->mln_Pred = (APTR)size; all = n; a[0] += size;
        if (AvailMem(MEMF_LARGEST) < size) size = AvailMem(MEMF_LARGEST);
    }
    a[1] = AvailMem(MEMF_ANY);
    while ((n = all)) { all = n->mln_Succ; FreeMem(n, (IPTR)n->mln_Pred); }
    Permit();
    VPrintf((CONST_STRPTR)"written over %id, not reached %id\n", (RAWARG)a); CloseLibrary((struct Library *)DOSBase);
    return 0;
    AROS_PROCFUNC_EXIT
}
