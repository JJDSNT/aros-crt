/* A program without a C library. MIT licence.  usage: runraw; runraw r|E ADDRESS */
#include <utility/hooks.h>
#include <aros/asmcall.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#define __NOLIBBASE__
#include "runshared.h"
__startup AROS_PROCH(start, args, size, SysBase)
{
    AROS_PROCFUNC_INIT
    struct Library *DOSBase, *TaskResBase; IPTR a = 0; ULONG i;
    if (size < 4) return 0;
    for (i = 2; i < size && args[i] > ' '; i++) a = a * 16 + (args[i] <= '9' ? args[i] - '0' : (args[i] | 32) - 'a' + 10);
    DOSBase = OpenLibrary("dos.library", 0); TaskResBase = OpenResource("task.resource");
    enter(&((struct shared *)a)->one, (struct shared *)a, TaskResBase);
    SetIoErr(205); if (args[0] == 'E') Exit(7);
    CloseLibrary(DOSBase); return 5;
    AROS_PROCFUNC_EXIT
}
