/* Original project material, MIT licence.
 * Owner of an output, without a C library, so that nothing of it depends on what
 * is tested. Opens SYS:out/NAME.txt, runs "kid MODE" with it as output, in its own
 * process as the Shell does, writes "own" to it and closes it.
 * MODE raw, WRONG CASE: no kid; "prog" is left in the buffer by a part without a C library.
 *   owner NAME MODE w|f      w: with Write(), past the buffer;  f: with FPuts() */
#include <aros/asmcall.h>
#include <dos/dosextens.h>
#include <exec/execbase.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
#define S(x) ((CONST_STRPTR)(x))
__startup AROS_PROCH(Start, argstr, argsize, SysBase)
{
    AROS_PROCFUNC_INIT
    struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary(S("dos.library"), 0);
    char path[48] = "SYS:out/", mode[16], *p = path + 8; const char *a = (const char *)argstr; int n = 0;
    BPTR out, old, seg;
    while (*a > ' ') *p++ = *a++;
    *p++ = '.'; *p++ = 't'; *p++ = 'x'; *p++ = 't'; *p = 0; a++;
    while (*a > ' ') mode[n++] = *a++;
    mode[n++] = '\n'; mode[n] = 0; a++;
    seg = LoadSeg(S("C:kid")); out = Open(S(path), MODE_NEWFILE);
    if (!seg || !out) return 20;
    if (mode[0] == 'r') FPuts(out, S("prog"));
    else { old = SelectOutput(out); RunCommand(seg, 65536, (STRPTR)mode, n); SelectOutput(old); }
    if (*a == 'w') Write(out, (APTR)"own", 3); else FPuts(out, S("own"));
    Close(out); UnLoadSeg(seg); CloseLibrary((struct Library *)DOSBase);
    return 0;
    AROS_PROCFUNC_EXIT
}
