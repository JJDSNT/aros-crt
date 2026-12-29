/* Original project material, MIT licence. A trial in place of AROS's relbases.o: the calls of a program go through the bases of the PROGRAM, whichever of its
 * threads makes them. One table for the program, filled before main(); no table, no posixc base for each task. Not for programs whose data is shared by several runs */
#include <proto/exec.h>
#include <proto/posixc.h>
#include <aros/symbolsets.h>
#include <aros/startup.h>
#include <libraries/stdc.h>
#include <setjmp.h>
#include <stddef.h>
static struct bases { struct PosixCBase *PosixCBase; struct StdCBase *StdCBase; struct StdCIOBase *StdCIOBase; } program;
const IPTR __aros_rellib_offset_PosixCBase = offsetof(struct bases, PosixCBase);
const IPTR __aros_rellib_offset_StdCBase = offsetof(struct bases, StdCBase);
const IPTR __aros_rellib_offset_StdCIOBase = offsetof(struct bases, StdCIOBase);
char *__aros_getoffsettable(void) { return (char *)&program; }
static int Open_(void)
{
    if (!(program.PosixCBase = (struct PosixCBase *)OpenLibrary("posixc.library", 0))) return FALSE;
    program.StdCBase = program.PosixCBase->StdCBase; program.StdCIOBase = program.PosixCBase->StdCIOBase; return TRUE;
}
static int Close_(void) { if (program.PosixCBase) CloseLibrary((struct Library *)program.PosixCBase); return TRUE; }
ADD2INIT(Open_, -60); ADD2EXIT(Close_, -60);
static void start(struct ExecBase *SysBase)
{
    jmp_buf leave;
    if (setjmp(leave) == 0) { __stdc_program_startup(leave, (int *)&__startup_error); __startup_entries_next(); }
    __stdc_program_end();
}
ADD2SET(start, PROGRAM_ENTRIES, 0);
