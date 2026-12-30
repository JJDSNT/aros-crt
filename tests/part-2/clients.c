/* Original project material, MIT licence. What does a library cost for each client that has it open at the same time? docs/form-and-responsibility.md
 *   clients CLIENT LIBRARY       CLIENT: clientc (a C program), clientb (a program without a C library); LIBRARY "none": the client alone
 * Programs are begun by a Shell, one after the other, and all stay. Bytes held with 1, 2, 4 and 8 of them, when they have ended, and when what nobody uses is unloaded.
 * No C library in this one. The clients: clientc.c, built also with -DBARE */
#include <aros/asmcall.h>
#include <dos/dostags.h>
#include <exec/memory.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
#include "clients.h"
#define S(x) ((CONST_STRPTR)(x))
static IPTR quiet(struct ExecBase *SysBase, struct DosLibrary *DOSBase)     /* until the number stands still */
{
    IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0;
    for (i = 0; i < 100 && same < 8; i++) { Delay(3); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; }
    return b;
}
static void unload(struct ExecBase *SysBase) { APTR m; int i; for (i = 0; i < 3; i++) if ((m = AllocMem(~0UL >> 2, MEMF_ANY))) FreeMem(m, ~0UL >> 2); }
__startup AROS_PROCH(Start, argstr, argsize, SysBase)
{
    AROS_PROCFUNC_INIT
    struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary(S("dos.library"), 0);
    static struct meet meet; static char line[128]; static const int at[] = { 1, 2, 4, 8 };
    IPTR before, held[4], a[8]; int i, k, n, round;
    for (i = 0; i < 100 && i < argsize && argstr[i] && argstr[i] != '\n'; i++) line[i + 2] = argstr[i];
    line[0] = 'C'; line[1] = ':';
    InitSemaphore(&meet.sem); meet.sem.ss_Link.ln_Name = MEET; AddSemaphore(&meet.sem);
    for (round = 0; round < 2; round++) {       /* the first is not counted: what the system keeps after a first time */
        meet.here = meet.gone = meet.go = meet.failed = 0; unload(SysBase); before = quiet(SysBase, DOSBase);
        for (n = k = 0; k < 4; k++) {
            for (; n < at[k]; n++) {
                BPTR in = Open(S("NIL:"), MODE_OLDFILE), out = Open(S("NIL:"), MODE_NEWFILE);
                struct TagItem t[] = { { SYS_Asynch, TRUE }, { SYS_Input, (IPTR)in }, { SYS_Output, (IPTR)out }, { TAG_DONE } };
                if (SystemTagList((STRPTR)line, t) == -1) { PutStr(S("NOT STARTED\n")); return 20; }
                for (i = 0; i < 500 && meet.here <= n; i++) Delay(1);
                if (meet.here <= n) { PutStr(S("A CLIENT DID NOT COME\n")); return 20; }
            }
            held[k] = before - quiet(SysBase, DOSBase);
        }
        meet.go = 1; for (i = 0; i < 1000 && meet.gone < n; i++) Delay(1);
        a[0] = (IPTR)(line + 2); for (k = 0; k < 4; k++) a[k + 1] = held[k];
        a[5] = before - quiet(SysBase, DOSBase); unload(SysBase); a[6] = before - quiet(SysBase, DOSBase); a[7] = meet.failed + (n - meet.gone);
        if (round) VPrintf(S("%s | held 1 2 4 8: %id %id %id %id | ended %id | unloaded %id | failed %id\n"), (RAWARG)a);
    }
    RemSemaphore(&meet.sem); CloseLibrary((struct Library *)DOSBase);
    return 0;
    AROS_PROCFUNC_EXIT
}
