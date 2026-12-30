/* Original project material, MIT licence. A client of forwhom.library that has no C library. docs/file-for-whom.md */
#include <aros/asmcall.h>
#include <proto/exec.h>
#include "forwhom_client.h"
struct ExecBase *SysBase; struct Library *ForwhomBase;
__startup AROS_PROCH(start, argstr, argsize, sys)
{
    AROS_PROCFUNC_INIT
    int r = 20;
    SysBase = sys;
    if ((ForwhomBase = OpenLibrary("forwhom.library", 0))) { r = Fw('w', Fw('O', 0, "T:fwf", 0), "of A", 0) == 4 ? 0 : 10; CloseLibrary(ForwhomBase); }
    return r;
    AROS_PROCFUNC_EXIT
}
