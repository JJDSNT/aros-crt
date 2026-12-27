/* What one base of each library costs (F72): memory that an open takes, when the library itself is there already. MIT licence.
 * Each is opened on top of the ones before, so that a shared one is counted once.
 * usage: bsize [p|z]: begin with posixc, or z1, which then opens the others itself */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <dos/dostags.h>
#ifdef __mc68000
#define ENTRY_SYSBASE(a6) (*(struct ExecBase *volatile *)4)
#else
#define ENTRY_SYSBASE(a6) (a6)
#endif
AROS_UFP3(LONG, start, AROS_UFPA(char *, args, A0), AROS_UFPA(ULONG, length, D0), AROS_UFPA(struct ExecBase *, entry_a6, A6));
AROS_UFH3(__used LONG, entry, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, entry_a6, A6))
{ AROS_USERFUNC_INIT return AROS_UFC3(LONG, start, AROS_UFCA(char *, args, A0), AROS_UFCA(ULONG, length, D0), AROS_UFCA(struct ExecBase *, entry_a6, A6)); AROS_USERFUNC_EXIT }
#include <proto/exec.h>
#include <proto/dos.h>
struct ExecBase *SysBase; struct DosLibrary *DOSBase;
static CONST_STRPTR const name[] = { "stdc.library", "stdcio.library", "posixc.library", "z1.library" };
#define N 4
AROS_UFH3(LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, entry_a6, A6))
{
    AROS_USERFUNC_INIT
    struct Library *l[N]; IPTR v[4], sum = 0, m; int i, round, first = args[0] == 'p' ? 2 : args[0] == 'z' ? 3 : 0;
    SysBase = ENTRY_SYSBASE(entry_a6); if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0))) return 20;
    for (round = 0; round < 3; round++) {       /* the first two only load and warm up */
        for (i = first; i < N; i++) {
            m = AvailMem(MEMF_ANY); if (!(l[i] = OpenLibrary(name[i], 0))) return 20; m -= AvailMem(MEMF_ANY);
            if (round == 2) { v[0] = (IPTR)name[i]; v[1] = m; v[2] = l[i]->lib_NegSize; v[3] = l[i]->lib_PosSize; sum += m; VPrintf("%s: %id bytes, of these vectors %id, base %id\n", (void *)v); Flush(Output()); } }
        while (i-- > first) CloseLibrary(l[i]); }
    VPrintf("together %id bytes\n", (void *)&sum); CloseLibrary((struct Library *)DOSBase); return 0;
    AROS_USERFUNC_EXIT
}
