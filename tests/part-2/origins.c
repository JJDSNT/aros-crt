/* Original project material, MIT licence. Question C of part 2: can an opening that the *startup code* made be told from one that the program's author made?
 * usage: origins COMMAND...   Stands in front of OpenLibrary() while the command runs; notes openings of stdc, stdcio and posixc made by the code of the command itself.
 *   origins + COMMAND...   the same, and the command's output is shown. Also used to see what happens if somebody stands in front of OpenLibrary()
 * Predicted, before the first run: all openings of the startup code come from one address; an opening written in the program comes from another;
 *   and of the stdc bases, the startup code's one alone was given to __stdc_program_startup(). */
#include "probe.h"
#include "__stdc_intbase.h"
static APTR old; static struct Task *me; static int n; static struct { char lib[20]; APTR pc; struct Library *base; int started; } e[40];
static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static int own(APTR pc)
{
    struct Process *p = (struct Process *)FindTask(NULL); BPTR s; if (p->pr_Task.tc_Node.ln_Type != NT_PROCESS || !p->pr_CLI) return 0;
    for (s = ((struct CommandLineInterface *)BADDR(p->pr_CLI))->cli_Module; s; s = *(BPTR *)BADDR(s)) { IPTR b = (IPTR)BADDR(s), z = *(ULONG *)(b - sizeof(ULONG)); if ((IPTR)pc >= b && (IPTR)pc < b + z) return 1; }
    return 0;
}
static AROS_LH2(struct Library *, opened, AROS_LHA(CONST_STRPTR, name, A1), AROS_LHA(ULONG, version, D0), struct ExecBase *, SysBase, 92, Exec)
{
    AROS_LIBFUNC_INIT
    APTR pc = __builtin_return_address(0); struct Library *l = AROS_CALL2(struct Library *, old, AROS_LCA(CONST_STRPTR, name, A1), AROS_LCA(ULONG, version, D0), struct ExecBase *, SysBase); int i;
    if (name && l && FindTask(NULL) != me && n < 40 && (same(name, "stdc.library") || same(name, "stdcio.library") || same(name, "posixc.library")) && own(pc)) { Forbid(); for (i = 0; i < 19 && name[i]; i++) e[n].lib[i] = name[i]; e[n].pc = pc; e[n++].base = l; Permit(); }
    return l;
    AROS_LIBFUNC_EXIT
}
static LONG run(char *args, ULONG length)
{
    int shown = args[0] == '+'; if (shown) args += 2;
    char line[200]; int i, k; BPTR nil; for (i = 0; i < 199 && args[i] && args[i] != '\n'; i++) line[i] = args[i]; line[i] = 0; me = FindTask(NULL);
    old = SetFunction((struct Library *)SysBase, -92 * LIB_VECTSIZE, AROS_SLIB_ENTRY(opened, Exec, 92)); nil = Open("NIL:", MODE_NEWFILE); SystemTags(line, SYS_Input, BNULL, SYS_Output, shown ? Output() : nil, TAG_DONE); Close(nil); SetFunction((struct Library *)SysBase, -92 * LIB_VECTSIZE, old);
    say(S("%s: opened by its own code\n"), S(line));
    for (i = 0; i < n; i++) { APTR task = NULL; for (k = 0; k < i && e[k].pc != e[i].pc; k++); if (same(e[i].lib, "stdc.library")) task = ((struct StdCIntBase *)e[i].base)->startup_task;   /* only looked at: the command leaves by Exit(), so its bases are still there */
        say(S("   %s from place %id%s\n"), S(e[i].lib), (IPTR)k, S(same(e[i].lib, "stdc.library") ? task ? ", given to the startup function" : ", not given to it" : "")); }
    return 0;
}
