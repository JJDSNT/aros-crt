/* A real library with a base for each task, z1.library, and posixc.library below it. No C library here. MIT licence.
 *   zuse exit     opens z1, leaves by Exit() without closing
 *   zuse who      the same, and which libraries that use them are loaded
 *   zuse bases    how many bases of z1 and of posixc are there: lib_OpenCnt of the library itself */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <dos/dos.h>
#ifdef __mc68000         /* there nobody promises it in A6 */
#define ENTRY_SYSBASE(a6) (*(struct ExecBase *volatile *)4)
#else
#define ENTRY_SYSBASE(a6) (a6)
#endif
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>
AROS_UFH3(__used LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, entry_a6, A6))
{
    AROS_USERFUNC_INIT
    struct ExecBase *SysBase = ENTRY_SYSBASE(entry_a6);
    struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0); struct Library *z, *r, *p; IPTR v[4];
    if (!DOSBase) return 20;
    if (!(z = OpenLibrary("z1.library", 0))) { PutStr("no z1.library\n"); return 20; }
    Forbid(); r = (struct Library *)FindName(&SysBase->LibList, "z1.library"); p = (struct Library *)FindName(&SysBase->LibList, "posixc.library"); Permit();
    v[0] = (IPTR)z; v[1] = r ? r->lib_OpenCnt : 0; v[2] = p ? p->lib_OpenCnt : 0;
    VPrintf("base %ix, z1 %iu bases, posixc %iu\n", (void *)v); Flush(Output());
    if (args[0] == 'w') {      /* who else has them open: the libraries that were linked with them */
        static const char *const n[] = { "png.library", "freetype2.library", "tiff.library", "jfif.library", "bz2.library", "stdc.library", "own.library", NULL }; int i;
        for (i = 0; n[i]; i++) { Forbid(); r = (struct Library *)FindName(&SysBase->LibList, n[i]); v[1] = r ? r->lib_OpenCnt : 0; Permit(); v[0] = (IPTR)n[i]; if (r) VPrintf("  %s is there, open %iu\n", (void *)v); }
        Flush(Output()); }
    if (args[0] == 'e') Exit(0);
    CloseLibrary(z); CloseLibrary((struct Library *)DOSBase); return 0;
    AROS_USERFUNC_EXIT
}
