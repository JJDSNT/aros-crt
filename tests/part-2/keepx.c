/* Original project material, MIT licence. A library X keeps for itself a block that library Y made, closes Y, and works on for other clients: slice 3, P2. usage: keepx CASES
 *   e  X took the block EARLY, in its set-up, so in its own name     l  LATE, in the call of a client C, that then ends
 *   h  handed on by a program: C loads Y, takes a block, gives it to D, who opens and closes Y himself; C ends     H  the same, C lives on until D has looked
 * On how a transfer is said (docs/transfer-and-loans.md):   o  as h, D opens Y before C ends and keeps it open     t  as h, D says realloc() with the same size on receipt
 *   s  a stock: Y takes a block in C's call, C ends, D gets that block from Y     r  the same, Y says realloc() when it gives it
 * On rights and mechanisms (docs/rights-before-mechanisms.md):   g  D asks for a block and lends it to C, who only enlarges it with realloc() and ends     G  the same, small enough to stay in place     c  as h, D makes a copy on receipt
 * D (this program) has X open all the time. Then Y is unloaded. Is X's block whole?   (keepx C ...: the client) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define X "chainx.library"
#define Y "givethree.library"
#define CALL(b, n, type) ((type)__AROS_GETVECADDR(b, n))
static struct Library *there(const char *n) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); Permit(); return l; }
static int unload(const char *n) { struct Library *l; int i; for (i = 0; i < 20 && there(n); i++) { Forbid(); l = there(n); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); Delay(1); } return !there(n); }
static void fill(void) { static const int size[] = { 66000, 21000, 5200, 1200, 400, 150 }; static char *a[600]; int i; for (i = 0; i < 600; i++) if ((a[i] = AllocMem(size[i % 6], MEMF_ANY))) memset(a[i], 9, size[i % 6]); for (i = 0; i < 600; i++) if (a[i]) FreeMem(a[i], size[i % 6]); }
struct post { struct MsgPort port; struct Task *d; ULONG sig; unsigned char *volatile m; };
static int handed(int stays)
{
    static struct post p; struct Library *y; char b[60]; int i, w, gone; struct Task *volatile c; LONG s = AllocSignal(-1);
    memset(&p, 0, sizeof(p)); p.port.mp_Node.ln_Name = "keepx"; p.d = FindTask(NULL); p.sig = 1UL << s; AddPort(&p.port); unload(X); unload(Y);
    sprintf(b, "Run >NIL: <NIL: keepx C %c", stays ? 'H' : 'h'); SystemTags(b, TAG_DONE); Wait(p.sig); if (!stays) Delay(25);
    if ((y = OpenLibrary(Y, 0))) CloseLibrary(y); gone = unload(Y); fill(); for (w = i = 0; p.m && i < 5000; i++) w += p.m[i] == (unsigned char)(i * 7);
    printf("  keepx %c: Y unloaded: %s; D, who opened Y, finds %d of 5000 bytes whole\n", stays ? 'H' : 'h', gone ? "yes" : "NO", w);
    p.m = NULL; Delay(50); RemPort(&p.port); FreeSignal(s); return 0;
}
static int argn;
static int giver(int stays)
{
    struct post *p = (struct post *)FindPort("keepx"); struct Library *y = OpenLibrary(Y, 0); if (!p || !y) return 20;
    if (stays == 3) { p->m = realloc(p->m, argn); CloseLibrary(y); Signal(p->d, p->sig); return 0; }
    if (stays == 2) { CALL(y, 11, void (*)(int))(5000); CloseLibrary(y); p->m = (void *)1; Signal(p->d, p->sig); while (p->m) Delay(2); return 0; }
    p->m = CALL(y, 7, unsigned char *(*)(int))(5000); CloseLibrary(y); Signal(p->d, p->sig); while (stays && p->m) Delay(2); return 0;
}
static int look(unsigned char *m) { int i, w = 0; fill(); for (i = 0; m && i < 5000; i++) w += m[i] == (unsigned char)(i * 7); return w; }
static void said(char c)
{
    static struct post p; struct Library *y = NULL; char b[60]; int w, gone; unsigned char *m; LONG s = AllocSignal(-1);
    memset(&p, 0, sizeof(p)); p.port.mp_Node.ln_Name = "keepx"; p.d = FindTask(NULL); p.sig = 1UL << s; AddPort(&p.port); unload(Y);
    if ((c | 32) == 'g') { if ((y = OpenLibrary(Y, 0))) { p.m = CALL(y, 7, unsigned char *(*)(int))(5000); CloseLibrary(y); y = NULL; } }
    sprintf(b, "Run >NIL: <NIL: keepx C %c", (c | 32) == 'g' ? c + ('E' - 'G') : c == 's' || c == 'r' ? 'S' : 'H'); SystemTags(b, TAG_DONE); Wait(p.sig); m = p.m;
    if (c == 'o') y = OpenLibrary(Y, 0); if (c == 't') m = realloc(m, 5000);
    if (c == 'c') { unsigned char *own = malloc(5000); memcpy(own, m, 5000); free(m); m = own; }
    p.m = NULL; Delay(50);      /* C ends */
    if (c == 's' || c == 'r') { if ((y = OpenLibrary(Y, 0))) { m = CALL(y, 12, unsigned char *(*)(int))(c == 'r'); CloseLibrary(y); y = NULL; } }
    if (y) { unload(Y); w = look(m); printf("  keepx %c: C has ended, D holds Y open: %d of 5000 bytes whole\n", c, w); CloseLibrary(y); }
    gone = unload(Y); w = look(m); printf("  keepx %c: C has ended, Y unloaded: %s; D finds %d of 5000 bytes whole\n", c, gone ? "yes" : "NO", w); if (w == 5000) free(m);
    RemPort(&p.port); FreeSignal(s);
}
int main(int argc, char **argv)
{
    struct Library *x; char *c, b[40]; int i, w, gone; unsigned char *m; struct MsgPort *late;
    if (argc > 2 && *argv[1] == 'C' && (*argv[2] | 32) == 'e' && FindPort("keepx")) { argn = *argv[2] == 'E' ? 4990 : 60000; return giver(3); }
    if (argc > 2 && *argv[1] == 'C' && *argv[2] == 'S') return giver(2);
    if (argc > 2 && *argv[1] == 'C' && (*argv[2] | 32) == 'h') return giver(*argv[2] == 'H');
    if (argc > 2 && *argv[1] == 'C') { if (!(x = OpenLibrary(X, 0))) return 20; if (*argv[2] == 'l') CALL(x, 9, void (*)(void))(); CALL(x, 10, void (*)(void))(); CloseLibrary(x); return 0; }
    for (c = argv[1]; *c; c++) {
        if (strchr("otsrgGc", *c)) { said(*c); continue; }
        if ((*c | 32) == 'h') { handed(*c == 'H'); continue; }
        unload(X); unload(Y); late = NULL; if (*c == 'l' && (late = CreateMsgPort())) { late->mp_Node.ln_Name = "chainlate"; AddPort(late); }
        if (!(x = OpenLibrary(X, 0))) { printf("  keepx %c: no library\n", *c); return 20; }
        sprintf(b, "keepx C %c", *c); i = SystemTags(b, TAG_DONE); gone = unload(Y); fill();
        m = CALL(x, 7, unsigned char *(*)(void))(); for (w = i = 0; m && i < 5000; i++) w += m[i] == (unsigned char)(i * 7);
        printf("  keepx %c: Y unloaded: %s; X finds %d of 5000 bytes whole\n", *c, gone ? "yes" : "NO", w);
        CloseLibrary(x); unload(X); if (late) { RemPort(late); DeleteMsgPort(late); }
    }
    return 0;
}
