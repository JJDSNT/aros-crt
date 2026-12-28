/* Original project material, MIT licence. The resource tracking of AROS as it was on 1998-08-29 (fc4fdf0e33), RUN, not read: rt.c and rt_exec.c are taken from
 * AROS's history by rt1998.sh and compiled as they are. What stands for exec here is a toy: tasks, memory that is counted, libraries with a count of openings and
 * blocks that they hand out. A library is unloaded when nobody has it open. One thread; build machine; no AROS. */
#include "stub.h"
#define ENABLE_RT_EXEC 1
static struct Task T[6]; struct Task *cur = &T[0]; static long out, failat; static int loud;
static struct Library L[3] = { { "one" }, { "two" }, { "crt" } };
APTR x_AllocMem(ULONG n, ULONG f) { IPTR *p; if (failat && !--failat) return NULL; p = calloc(1, n + 16); p[0] = n; out++; return p + 2; }
void x_FreeMem(APTR p, ULONG n) { IPTR *q = (IPTR *)p - 2; if (q[0] != n) { printf("  FreeMem with a wrong size\n"); exit(1); } q[0] = 0; out--; free(q); }
APTR x_AllocVec(ULONG n, ULONG f) { return x_AllocMem(n, f); } void x_FreeVec(APTR p) { x_FreeMem(p, ((IPTR *)p - 2)[0]); }
struct Library *x_OpenLibrary(STRPTR n, ULONG v) { int i; for (i = 0; i < 3; i++) if (!strcmp(L[i].name, n)) { if (!L[i].count++) { L[i].loads++; if (loud) printf("      %s loaded\n", n); } return &L[i]; } return NULL; }
void x_CloseLibrary(struct Library *l) { if (l->count < 1) l->under++; else --l->count; if (l->count < 1 && l->blocks) { l->lost += l->blocks; l->blocks = 0; } }   /* unloaded at once: the hardest case */
void kprintf(const char *f, ...) { va_list a; if (!loud) return; va_start(a, f); printf("      | "); vprintf(f, a); va_end(a); }
struct MsgPort *CreatePort(STRPTR n, LONG p) { return NULL; } void DeletePort(struct MsgPort *p) { } void PutMsg(struct MsgPort *p, struct Message *m) { } struct Message *GetMsg(struct MsgPort *p) { return NULL; }
void AddTail(struct List *l, struct Node *n) { struct MinList *m = (void *)l; struct MinNode *x = (void *)n; x->mln_Succ = (void *)&m->mlh_Tail; x->mln_Pred = m->mlh_TailPred; m->mlh_TailPred->mln_Succ = x; m->mlh_TailPred = x; }
void Remove(struct Node *n) { struct MinNode *x = (void *)n; x->mln_Pred->mln_Succ = x->mln_Succ; x->mln_Succ->mln_Pred = x->mln_Pred; }
#undef ENABLE_RT
#define ENABLE_RT 1
#define PROTO_EXEC_H
#define RT_Add(rtt, args...) RT_IntAdd(rtt, __FILE__, __LINE__, ##args)        /* as in its rt.h, which has them for programs only */
#define RT_Free(rtt, args...) RT_IntFree(rtt, __FILE__, __LINE__, ##args)
#include "aros/rt_again.h"
#define FIELD ((struct IntETask *)cur->et)->iet_RT
static int bad; static void check(const char *what, int ok, int wanted) { printf("   %-104s %s%s\n", what, ok ? "yes" : "NO", ok == wanted ? "" : "   <- NOT AS PREDICTED"); bad += ok != wanted; }
static void clean(void) { int i; for (i = 0; i < 3; i++) L[i].count = L[i].blocks = L[i].lost = L[i].under = L[i].loads = 0; for (i = 0; i < 6; i++) { T[i].et = (struct ETask *)calloc(1, sizeof(struct IntETask)); } cur = &T[0]; out = failat = 0; }
#define HAND(l) ((l)->blocks++)
/* give back what another task's account holds; the data hang on the task "so that others can reach them" (paper of 1997). RT_FreeResource() takes the account as an argument */
static void sweep(APTR account) { RTData *rtd = account; int t, i; for (t = RTT_MAX - 1; t >= 0; t--) for (i = 0; i < HASH_SIZE; i++) while (rtd->rtd_ResHash[t][i].mlh_Head->mln_Succ) RT_FreeResource(rtd, t, (RTNode *)rtd->rtd_ResHash[t][i].mlh_Head); }
#ifdef FORM
/* 0 as it was; 1 the second half of RT_Init() heeds the refusal of the first; 2 and openings of the account are counted; 3 RT_Init() puts the account it finds aside, RT_Exit() puts it back.
 * Predictions, written before the first run: does the Shell keep its library / is what the program forgot back at ITS end / all back after the Shell / the Shell keeps its library if the program's account finds no memory */
static const int P[4][4] = { { 1, 1, 0, 0 }, { 0, 1, 1, 0 }, { 1, 0, 1, 1 }, { 1, 1, 1, 0 } };
int main(int c, char **v)
{
    struct Library *a, *b; long n; const int *w = P[FORM]; loud = c > 1; clean(); setbuf(stdout, NULL);
    RT_Init(); AllocMem(100, 0); a = OpenLibrary("one", 0); HAND(a); n = out;
    RT_Init(); AllocMem(10, 0); b = OpenLibrary("two", 0); RT_Exit();
    check("a Shell keeps its library and block over a program", a->count == 1 && !a->lost, w[0]); check("what the program forgot is back when the program ends", b->count == 0 && out <= n, w[1]);   /* first written with '==': forms 0 and 1 then said NO, because more had gone back than the program's. For 0 the prediction was 0, and wrong */
    RT_Exit(); check("after the Shell everything is back", out == 0 && a->count == 0 && b->count == 0, w[2]);
    clean(); L[0].count = 0; RT_Init(); a = OpenLibrary("one", 0); HAND(a); n = out; failat = 1; RT_Init(); failat = 0; RT_Exit(); check("no memory for the program's account: the Shell keeps library and account", a->count == 1 && !a->lost && FIELD && out == n, w[3]);
    return bad;
}
#else
int main(int c, char **v)
{
    struct Library *a, *b; APTR keep, m; long n; loud = c > 1;
    printf("1. a program forgets memory and a library, and ends\n"); clean(); n = out;
    RT_Init(); AllocMem(100, 0); AllocVec(50, 0); a = OpenLibrary("one", 0); HAND(a); check("block of the library whole while the program has it open", !a->lost, 1);
    RT_Exit(); check("all memory back", out == n, 1); check("the library can be unloaded", a->count == 0, 1);

    printf("2. two programs have something of one library; the first forgets to close it and ends\n"); clean();
    cur = &T[0]; RT_Init(); a = OpenLibrary("one", 0); HAND(a); cur = &T[1]; RT_Init(); b = OpenLibrary("one", 0); cur = &T[0]; RT_Exit();
    check("block whole for the second, who still has it open", !b->lost, 1); cur = &T[1]; RT_Exit(); check("after the second everything is back, without a record of who borrowed", b->count == 0 && !b->blocks && out == 0, 1);

    printf("3. somebody else gives back what a dead task had\n"); clean(); cur = &T[0]; RT_Init(); AllocMem(100, 0); a = OpenLibrary("one", 0); keep = FIELD; cur = &T[1]; sweep(keep); x_FreeMem(keep, sizeof(RTData));
    check("all back, done in another task", out == 0 && a->count == 0, 1);

    printf("4. a Shell runs a program in its own task; both take part. As it was\n"); clean(); cur = &T[0]; RT_Init(); m = AllocMem(100, 0); a = OpenLibrary("one", 0); HAND(a);
    RT_Init(); AllocMem(10, 0); OpenLibrary("two", 0); RT_Exit(); check("the Shell still has its library", a->count == 1, 1); check("the Shell still has its account", FIELD != NULL, 0); RT_Exit(); check("after the Shell everything is back", out == 0 && a->count == 0, 0);   /* predicted first: that the library would be closed under the Shell. Wrong: its notes are only forgotten */

    printf("5. the same, and whoever runs the program sets the field aside and puts it back. No line of the tracking is changed\n"); clean(); cur = &T[0]; RT_Init(); m = AllocMem(100, 0); a = OpenLibrary("one", 0); HAND(a); n = out;
    keep = FIELD; FIELD = NULL; RT_Init(); AllocMem(10, 0); b = OpenLibrary("two", 0); RT_Exit(); FIELD = keep;
    check("the Shell has its library and its block", a->count == 1 && !a->lost, 1); check("what the program forgot is back", out == n && b->count == 0, 1); FreeMem(m, 100); RT_Exit(); check("after the Shell everything is back", out == 0 && a->count == 0, 1);

    printf("6. a library opens its C library in a call by a program. As it was: noted for the task that runs\n"); clean(); cur = &T[0]; RT_Init(); a = OpenLibrary("one", 0);
    b = OpenLibrary("crt", 0); HAND(b); cur = &T[1]; RT_Init(); OpenLibrary("one", 0); cur = &T[0]; RT_Exit(); check("the library's memory whole, a second program has it open", !b->lost, 0); cur = &T[1]; RT_Exit();

    printf("7. the same, the library puts an account of its own into the field during the call\n"); clean(); cur = &T[0]; RT_Init(); a = OpenLibrary("one", 0);
    keep = FIELD; FIELD = NULL; RT_Init(); b = OpenLibrary("crt", 0); HAND(b); m = FIELD; FIELD = keep; cur = &T[1]; RT_Init(); OpenLibrary("one", 0); cur = &T[0]; RT_Exit(); check("the library's memory whole, a second program has it open", !b->lost, 1);
    cur = &T[1]; RT_Exit(); check("nobody has the library open any more", a->count == 0, 1); cur = &T[2]; FIELD = m; RT_Exit(); check("the library's account ends, in any task: everything is back", out == 0 && b->count == 0, 1);

    printf("8. no memory for the note\n"); clean(); cur = &T[0]; RT_Init(); failat = 1; a = OpenLibrary("one", 0); check("the library is opened all the same", a != NULL, 0); failat = 0; a = OpenLibrary("one", 0); failat = 1; b = OpenLibrary("one", 0); check("a library that is loaded is opened all the same", b != NULL, 0); failat = 0; RT_Exit();
    printf("%s\n", bad ? "NOT ALL AS PREDICTED" : "all as predicted"); return bad;
}
#endif
