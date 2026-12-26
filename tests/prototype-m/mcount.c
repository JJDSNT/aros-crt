/* Original project material, MIT licence. Without a C library: how often are the
 * C libraries open? An internal fact, for the own tests only. */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, SysBase, A6))
{
    AROS_USERFUNC_INIT
    static const char *const names[3] = { "posixc.library", "stdc.library", "stdcio.library" };
    struct DosLibrary *DOSBase; IPTR n[3]; int i;
    if (!(DOSBase = (struct DosLibrary *)OpenLibrary((CONST_STRPTR)"dos.library", 0))) return 20;
    Forbid();
    for (i = 0; i < 3; i++) { struct Library *l = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)names[i]); n[i] = l ? l->lib_OpenCnt : 0; }
    Permit();
    VPrintf((CONST_STRPTR)"open: posixc %p stdc %p stdcio %p\n", (RAWARG)n);
    CloseLibrary((struct Library *)DOSBase);
    return 0;
    AROS_USERFUNC_EXIT
}
