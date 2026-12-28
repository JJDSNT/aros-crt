/* Original project material, MIT licence. A program without startup code or C library: START { ... } and say(). */
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#include <dos/dos.h>
#include <dos/dostags.h>
/* How deep in Forbid(). On AArch64 exec keeps it for each CPU, out of reach: there it is only seen whether another task ran */
#ifdef __aarch64__
#define FORBIDS() 0
#else
#define FORBIDS() SysBase->TDNestCnt
#endif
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
#define say(...) do { IPTR v_[] = { __VA_ARGS__, 0 }; VPrintf((CONST_STRPTR)v_[0], (void *)(v_ + 1)); Flush(Output()); } while (0)
#define S(x) ((IPTR)(x))
static LONG run(char *args, ULONG length);
AROS_UFH3(LONG, start, AROS_UFHA(char *, args, A0), AROS_UFHA(ULONG, length, D0), AROS_UFHA(struct ExecBase *, entry_a6, A6))
{ AROS_USERFUNC_INIT SysBase = ENTRY_SYSBASE(entry_a6); if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 0))) return 20; return run(args, length); AROS_USERFUNC_EXIT }
