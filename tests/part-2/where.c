/* Original project material, MIT licence. Every waiting task whose name begins with one of the given words: what it waits for, and which code addresses lie on its stack, as module and offset. For a run that does not end */
#include <stdio.h>
#include <string.h>
#include <exec/execbase.h>
#include <exec/tasks.h>
#include <dos/dosextens.h>
#include <proto/exec.h>
#include <proto/debug.h>
#include <libraries/debug.h>
struct Library *DebugBase;
static struct { char n[40]; ULONG w, st; IPTR s[700]; int k; } t[6]; static int c;
int main(int argc, char **argv)
{
    struct Task *x; int i, j;
    DebugBase = OpenLibrary("debug.library", 0);
    Disable();
    ForeachNode(&SysBase->TaskWait, x) for (i = 1; i < argc; i++) if (c < 6 && x->tc_Node.ln_Name && !strncmp(x->tc_Node.ln_Name, argv[i], strlen(argv[i]))) {
        strncpy(t[c].n, x->tc_Node.ln_Name, 39); t[c].w = x->tc_SigWait; t[c].st = x->tc_State;
        for (j = 0; j < 700 && (IPTR *)x->tc_SPReg + j < (IPTR *)x->tc_SPUpper; j++) t[c].s[t[c].k++] = ((IPTR *)x->tc_SPReg)[j];
        c++; break; }
    Enable();
    for (i = 0; i < c; i++) { int seen = 0; printf("  '%s' waits for %08lx\n", t[i].n, (long)t[i].w);
        for (j = 0; DebugBase && j < t[i].k && seen < 22; j++) { STRPTR m = NULL, s = NULL; APTR a = NULL;
            if (t[i].s[j] > 0x1000 && DecodeLocation((APTR)t[i].s[j], DL_ModuleName, (IPTR)&m, DL_SymbolName, (IPTR)&s, DL_SymbolStart, (IPTR)&a, TAG_DONE) && s && m && strncmp(m, "C:where", 7)) { printf("     %s %s+%lx\n", m, s, (long)(t[i].s[j] - (IPTR)a)); seen++; } } }
    return 0;
}
