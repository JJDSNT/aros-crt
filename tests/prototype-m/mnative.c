/* Original project material, MIT licence.
 * A client of mown.library without a C library: no start code repairs what an
 * earlier program has left behind. Calls a function that fails, 20 times. */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#define __NOLIBBASE__
#include <proto/exec.h>
struct Library *MOwnBase;
int MErrno(void);
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, SysBase, A6))
{
    AROS_USERFUNC_INIT
    int i, bad = 0;
    if (!(MOwnBase = OpenLibrary((CONST_STRPTR)"mown.library", 0))) return 20;
    for (i = 0; i < 20; i++) if (MErrno() != -1) bad++;
    CloseLibrary(MOwnBase);
    return bad ? 10 : 0;
    AROS_USERFUNC_EXIT
}
