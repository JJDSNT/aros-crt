/* Original project material, MIT licence. Step 4 of part 2: an owner that ends with its last hold (TOK_HELD), in a running AROS, and the same under Forbid().
 * A task of higher priority is signalled under Forbid() before the last hold goes: it runs only if somebody waited or let others in. */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
APTR TaskResBase;
struct client { struct OwnerClient c; int end, gone, freed, order, let_in, nest; };
static volatile int others; static int turn; static struct Task *me, *rival; static APTR own; static ULONG left_bit;
static int bad; static void check(const char *what, int ok) { if (!ok) bad++; say(S("%s %s\n"), S(ok ? "ok " : "NOT"), S(what)); }
static void rival_code(void) { for (;;) { ULONG s = Wait(SIGBREAKF_CTRL_E | SIGBREAKF_CTRL_C); others++; if (s & SIGBREAKF_CTRL_C) { Forbid(); Signal(me, SIGBREAKF_CTRL_F); return; } } }
static void hears(struct OwnerClient *c, ULONG phase, ULONG how)
{
    struct client *k = (struct client *)c;
    if (phase == OCP_END) { static struct OwnerClient late; int i; k->end++; k->order = ++turn; if (AddOwnerClient(own, &late)) k->let_in++;
        for (i = 0; i < 2; i++) { HoldTaskOwner(own); HoldTaskOwner(own); EndTaskOwner(own); DropTaskOwner(own); } RemOwnerClient(c); }    /* again from inside */
    else if (phase == OCP_GONE) k->gone++; else k->freed++;
}
static void ends_only(struct OwnerClient *c, ULONG phase, ULONG how) { ((struct client *)c)->end++; ((struct client *)c)->order = ++turn; }
static void waits(struct OwnerClient *c, ULONG phase, ULONG how) { ((struct client *)c)->end++; }
static APTR make(ULONG kind, struct client *a, struct client *b, struct client *w)
{
    struct TaskContext *x = BeginTaskContext(NULL, kind); int i; UBYTE *p; if (!x) return NULL; for (i = 0, p = (UBYTE *)a; i < sizeof(*a); i++) p[i] = 0; for (i = 0, p = (UBYTE *)b; i < sizeof(*b); i++) p[i] = 0; for (i = 0, p = (UBYTE *)w; i < sizeof(*w); i++) p[i] = 0;
    a->c.oc_Function = hears; b->c.oc_Function = ends_only; b->c.oc_Flags = OCF_ENDONLY; w->c.oc_Function = waits; w->c.oc_Flags = OCF_MAYWAIT | OCF_ENDONLY; own = x->tcx_Owner; AddOwnerClient(own, &a->c); AddOwnerClient(own, &b->c); return EndTaskContext(x, TRUE);
}
static LONG run(char *args, ULONG length)
{
    static struct client a, b, w; int forbid, i; IPTR m; struct TaskContext *x; char *stack; APTR o; me = FindTask(NULL);
    TaskResBase = OpenResource("task.resource"); if (!TASKRES_HASOWNERS(TaskResBase)) { say(S("no owners here\n")); return 5; }
    SetSignal(0, SIGBREAKF_CTRL_F); rival = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)rival_code, NP_Priority, 20, NP_Name, (IPTR)"rival", NP_StackSize, 32768, TAG_DONE); if (!rival) return 20; Delay(5);
    others = 0; Signal(rival, SIGBREAKF_CTRL_E); Delay(2); check("instrument: the other task runs when it may", others == 1);
    others = 0; Forbid(); Signal(rival, SIGBREAKF_CTRL_E); i = others; Delay(1); i = i == 0 && others == 1; Permit(); check("instrument: not under Forbid(), but if somebody waits there it is seen", i);
    for (forbid = 0; forbid < 2; forbid++) {
        BYTE nest; int seen = 0; say(S(forbid ? "under Forbid():\n" : "without Forbid():\n"));
        for (i = 0; i < 3; i++) { o = make(TOK_HELD, &a, &b, &w); if (o) DropTaskOwner(o); } m = AvailMem(MEMF_ANY);
        for (i = 0; i < 200; i++) {
            if (!(o = make(TOK_HELD, &a, &b, &w))) { check("made", 0); break; }
            if (i == 0) { check("a client that may wait is refused", !AddOwnerClient(o, &w.c)); x = BeginTaskContext(o, 0); check("nobody can work in its name", !x); if (x) EndTaskContext(x, FALSE); }
            HoldTaskOwner(o); DropTaskOwner(o); if (a.end || b.end) { check("it lasts while it is held", 0); break; }
            others = 0; turn = 0; if (forbid) { Forbid(); Signal(rival, SIGBREAKF_CTRL_E); } nest = SysBase->TDNestCnt;
            DropTaskOwner(o); seen = others; if (nest != SysBase->TDNestCnt) seen = 100; if (forbid) Permit();
            if (seen || a.end != 1 || b.end != 1 || a.gone != 1 || a.freed != 1 || a.let_in || w.end || b.order != 1 || a.order != 2) break;
        }
        check("200 times: last hold, one end, in order, then gone and freed; its own end holds it, ends it and lets go; nobody enters then", i == 200);
        if (i < 200) say(S("   round %id: end %id %id, gone %id, freed %id, let in %id, others ran %id\n"), (IPTR)i, (IPTR)a.end, (IPTR)b.end, (IPTR)a.gone, (IPTR)a.freed, (IPTR)a.let_in, (IPTR)seen);
        m -= AvailMem(MEMF_ANY); check("nothing is lost", (LONG)m <= 0 || m < 200); if ((LONG)m > 0) say(S("   %id bytes\n"), m);
        o = make(TOK_HELD, &a, &b, &w); if (o) { HoldTaskOwner(o); if (forbid) Forbid(); i = EndTaskOwner(o); seen = a.end == 1 && !a.gone; DropTaskOwner(o); if (forbid) Permit(); check("ended before the last hold goes: once, and gone with that hold", i && seen && a.end == 1 && a.gone == 1 && a.freed == 1); }
    }
    say(S("the other kinds, as in part 1:\n"));
    for (i = TOK_MODULE; i <= TOK_TASK; i++) {
        o = make(i, &a, &b, &w); if (!o) { check("made", 0); continue; } x = BeginTaskContext(o, 0); check("can be joined", x != NULL); if (x) EndTaskContext(x, TRUE); check("a client that may wait can enter", AddOwnerClient(o, &w.c));
        HoldTaskOwner(o); DropTaskOwner(o); check("a hold that goes does not end it", !a.end && !b.end);
        Forbid(); { int no = !EndTaskOwner(o), told = a.end || b.end || w.end; Permit(); check("EndTaskOwner() refuses under Forbid(), and nobody was told", no && !told); }
        HoldTaskOwner(o); i += EndTaskOwner(o) ? 0 : 100; check("without it: all told once; the hold does not delay the end, but the release", a.end == 1 && b.end == 1 && w.end == 1 && !a.gone); DropTaskOwner(o); check("gone with the last hold", a.gone == 1 && a.freed == 1);
    }
    Signal(rival, SIGBREAKF_CTRL_C); Wait(SIGBREAKF_CTRL_F); Delay(5); say(S("%s\n"), S(bad ? "WRONG" : "all right")); return bad ? 10 : 0;
}
