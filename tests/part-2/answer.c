/* Original project material, MIT licence. Answers every EasyRequestArgs() with its first choice and says so in T:answer.log. Started by Run; ends by "answer off". Hosted x86_64: arguments of a plain C function.
 * Without a screen a requester waits for ever, and that looks as if the system stood still. docs/slice-4-libraries.md */
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <intuition/intuition.h>
#include <stdio.h>
#include <string.h>
struct IntuitionBase *IntuitionBase; static char name[] = "answer.port";
/* No function of C here: it is called in the middle of others, with their base (first form: stdc.library then took this program for the caller) */
static void put(BPTR f, const char *t) { int n = 0; while (t[n] && n < 200) n++; Write(f, (APTR)t, n); }
static LONG yes(struct Window *w, struct EasyStruct *es, ULONG *idcmp, APTR args)
{
    BPTR f = Open("T:answer.log", MODE_READWRITE); const char *t = es->es_TextFormat; IPTR *a = args; if (!f) return 1;
    Seek(f, 0, OFFSET_END); put(f, "      answered: "); if (a && t[0] == '%' && t[1] == 's') t = (const char *)a[0]; put(f, t); put(f, "\n"); Close(f); return 1;
}
int main(int argc, char **argv)
{
    struct MsgPort *p; APTR old;
    if (argc > 1) { char b[300]; BPTR f; Forbid(); if ((p = FindPort(name))) Signal(p->mp_SigTask, SIGBREAKF_CTRL_C); Permit(); f = Open("T:answer.log", MODE_OLDFILE); while (f && FGets(f, b, 300)) printf("%s", b); if (f) Close(f); else printf("      no requester\n"); DeleteFile("T:answer.log"); return 0; }
    IntuitionBase = (void *)OpenLibrary("intuition.library", 0); p = CreateMsgPort(); p->mp_Node.ln_Name = name; AddPort(p);
    old = SetFunction((struct Library *)IntuitionBase, -98 * LIB_VECTSIZE, (APTR)yes); Wait(SIGBREAKF_CTRL_C); SetFunction((struct Library *)IntuitionBase, -98 * LIB_VECTSIZE, old); RemPort(p); return 0;
}
