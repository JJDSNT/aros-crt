/* Original project material, MIT licence. A uses library X, X uses library Y. A gets a block, closes, X and Y are unloaded, A lives: is the block whole? Does it matter who had loaded them?
 * usage: chain D CASES HISTORIES [v]
 *   n  X opens Y in A's NAME: A is given the base, takes a block from Y itself, and closes Y
 *   s  X has opened Y for its own use, in its SET-UP, and hands a block of Y on to A
 *   l  the same, but X opens Y LATE, in A's call
 *   p  a PRIVATE block that X took from Y in its set-up. A is never given it (this program looks at it). Whole here means: kept though nobody may use it
 *   o  control: a block of X's OWN malloc(), given to A        b  as s, but A opens and closes Y itself as well (BOTH)
 *   1  A loads X, and with it Y     2  P had loaded X, and has ended     3  P had loaded X, and lives     4  P had loaded Y only, and has ended; A loads X
 *   5  as 2, but P had also made the FIRST CALL of the same kind (and forgot its block)     6  as 5, but P lives
 *   q  as p, but X takes its private block late, in A's call
 * "missing": what is not back when A and P have ended */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#define X "chainx.library"
#define Y "givethree.library"
#define CALL(b, n, type) ((type)__AROS_GETVECADDR(b, n))
struct actor { struct Task *task; volatile int cmd, ended; unsigned char *volatile m; };
static struct stage { struct MsgPort port; struct Task *director; ULONG sig; struct actor a[2]; } *S;
static struct Library *there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
static int unload(const char *n) { struct Library *l; int i; for (i = 0; i < 20 && there(n); i++) { Forbid(); l = there(n); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there(n)) Delay(1); } return !there(n); }
static void churn(void) { static APTR a[300]; static const int size[] = { 66000, 21000, 5200, 1200, 400, 150 }; int i, z; for (i = 0; i < 300; i++) { z = size[i % 6]; if ((a[i] = AllocMem(z, MEMF_ANY))) memset(a[i], 0xEE, z); } for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], size[i % 6]); }
static int whole(unsigned char *m) { int i; for (i = 0; i < 5000; i++) if (m[i] != (unsigned char)(i * 7)) return 0; return 1; }
static int actor(int n)
{
    struct actor *me; struct Library *x, *y; int c;
    S = (struct stage *)FindPort("chain"); me = &S->a[n]; me->task = FindTask(NULL); Signal(S->director, S->sig);
    for (;;) {
        Wait(SIGBREAKF_CTRL_F); c = me->cmd; if (c == 'E') return 0;
        if (c == 'Y') { if ((y = OpenLibrary(Y, 0))) CloseLibrary(y); }
        else if ((x = OpenLibrary(X, 0))) {
            if (c == 'b' && (y = OpenLibrary(Y, 0))) CloseLibrary(y);
            if (c == 'n' && (y = CALL(x, 8, struct Library *(*)(void))())) { me->m = CALL(y, 7, void *(*)(int))(5000); CloseLibrary(y); }
            if (c == 's' || c == 'l' || c == 'b') me->m = CALL(x, 5, void *(*)(int))(5000);
            if (c == 'o') me->m = CALL(x, 6, void *(*)(int))(5000);
            if (c == 'q') CALL(x, 9, void (*)(void))(); if (c == 'p' || c == 'q') me->m = CALL(x, 7, void *(*)(void))();
            CloseLibrary(x);
        }
        Signal(S->director, S->sig);
    }
}
static void starter(void)
{
    char line[40]; int n = atoi(FindTask(NULL)->tc_Node.ln_Name + 5); BPTR in = Open("NIL:", MODE_OLDFILE), out = Open("NIL:", MODE_NEWFILE);
    struct TagItem tags[] = { { SYS_Input, (IPTR)in }, { SYS_Output, (IPTR)out }, { NP_StackSize, 65536 }, { TAG_DONE } };
    strcpy(line, "chain A 0"); line[8] += n; SystemTagList(line, tags); Close(in); Close(out); Forbid(); S->a[n].ended = 1; Signal(S->director, S->sig);
}
static void start(int n) { struct actor *a = &S->a[n]; memset(a, 0, sizeof(*a)); CreateNewProcTags(NP_Entry, (IPTR)starter, NP_Name, (IPTR)(n ? "start1" : "start0"), NP_StackSize, 40000, TAG_DONE); while (!a->task) Wait(S->sig); }
static void tell(int n, int c) { struct actor *a = &S->a[n]; a->cmd = c; Signal(a->task, SIGBREAKF_CTRL_F); if (c != 'E') Wait(S->sig); else while (!a->ended) Wait(S->sig); }
static int once(int c, int h, long *missing)
{
    struct MsgPort late = { { 0 } }; IPTR before; int w; unsigned char *m; churn(); before = AvailMem(MEMF_ANY);
    late.mp_Node.ln_Name = "chainlate"; late.mp_Node.ln_Type = NT_MSGPORT; late.mp_Flags = PA_IGNORE; if (c == 'l' || c == 'n' || c == 'q') AddPort(&late);
    start(0); if (h != '1') { start(1); tell(1, h == '4' ? 'Y' : 'X'); if (h > '4') { tell(1, c); S->a[1].m = NULL; } if (h != '3' && h != '6') tell(1, 'E'); }
    tell(0, c); m = S->a[0].m; w = !m ? -1 : !unload(X) || !unload(Y) ? -2 : (churn(), whole(m));
    if (h == '3' || h == '6') tell(1, 'E'); tell(0, 'E'); Delay(3); if (c == 'l' || c == 'n' || c == 'q') RemPort(&late); unload(X); unload(Y); churn(); *missing = before - AvailMem(MEMF_ANY); return w;
}
int main(int argc, char **argv)
{
    static const char *const say[] = { "NOT unloaded", "NO block", "LOST", "whole" }; char *c, *h; int w; long missing;
    if (argc < 3) return 5; if (argv[1][0] == 'A') return actor(atoi(argv[2]));
    S = calloc(1, sizeof(*S)); S->port.mp_Node.ln_Name = "chain"; S->port.mp_Node.ln_Type = NT_MSGPORT; S->port.mp_Flags = PA_IGNORE; S->director = FindTask(NULL); S->sig = 1u << AllocSignal(-1); AddPort(&S->port);
    once('o', '1', &missing);
    for (c = argv[2]; *c; c++) { printf("  chain %c:", *c); for (h = argc > 3 ? argv[3] : "123456"; *h; h++) { w = once(*c, *h, &missing); printf("  %c %s (%ld)", *h, say[w + 2], missing); fflush(stdout); } puts(""); }
    RemPort(&S->port); FreeSignal(__builtin_ctz(S->sig)); return 0;
}
