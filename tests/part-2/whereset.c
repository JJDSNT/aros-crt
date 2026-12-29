/* Original project material, MIT licence. In which context is a library set up? The library notes it itself, without any C library. usage: whereset
 * On m68k AROS sets libraries up in the process of lddemon, on purpose, as ramlib of AmigaOS does (AROS commit 6fc7c724, 2014); elsewhere in the task that opens.
 * Built twice (whereset.sh): -DLIBRARY gives wherese1.library, which opens wherese2.library in its set-up; -DLIBRARY -DSECOND that one; without it the program */
#ifdef LIBRARY
#include <aros/symbolsets.h>
#include <exec/execbase.h>
#include <dos/dosextens.h>
#include <proto/exec.h>
static IPTR seen[8]; static struct Library *second;
static int note(struct Library *base)
{
    struct Process *me = (struct Process *)FindTask(NULL); char here;
    seen[0] = (IPTR)me; seen[1] = (IPTR)me->pr_Task.tc_Node.ln_Name; seen[2] = (IPTR)&here - (IPTR)me->pr_Task.tc_SPLower; seen[3] = (IPTR)me->pr_Task.tc_SPUpper - (IPTR)me->pr_Task.tc_SPLower;
    seen[4] = me->pr_Task.tc_Node.ln_Pri; seen[5] = me->pr_CurrentDir != 0; seen[6] = (IPTR)me->pr_CLI != 0;
#ifndef SECOND
    second = OpenLibrary("wherese2.library", 0); if (second) CloseLibrary(second);
#endif
    return TRUE;
}
ADD2INITLIB(note, 0)
IPTR Seen(int which) { return seen[which]; }
#else
#include "probe.h"
#define CALL(l, n) ((IPTR (*)(int))__AROS_GETVECADDR(l, 5))(n)
static LONG run(char *args, ULONG length)
{
    static const char *names[] = { "wherese1.library", "wherese2.library" }; int i;
    for (i = 0; i < 2; i++) {
        struct Library *l = OpenLibrary(names[i], 0); struct Task *me = FindTask(NULL); if (!l) { say(S("    no library\n")); return 5; }
        say(S("    %s, set up in %s: %s, "), S(names[i]), S(CALL(l, 0) == (IPTR)me ? "the task that opens" : "ANOTHER process"), CALL(l, 0) == (IPTR)me ? S("-") : CALL(l, 1));
        say(S("stack free %id of %id, "), CALL(l, 2), CALL(l, 3)); say(S("priority %id, directory %s, CLI %s\n"), CALL(l, 4), S(CALL(l, 5) ? "yes" : "none"), S(CALL(l, 6) ? "yes" : "none")); CloseLibrary(l);
    }
    return 0;
}
#endif
