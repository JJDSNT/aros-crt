/* Original project material, MIT licence. The tracking of 1998, taken from AROS's history and compiled UNCHANGED (rt1998.sh), as a CLIENT of identity/life.c:
 * its account is one ear of a run. Who begins a run switches the current account (iet_RT); nobody calls RT_Exit(). A toy for exec, one thread, build machine.
 * What rt.c would need for this is nothing; what is written here is what dos and the loader of libraries would do. */
#define FIELD(t) (((struct IntETask *)(t)->et)->iet_RT)
struct acc { struct Ear e; RTData *rtd; };
struct run { struct Life l; struct acc a; };
struct ctx { struct Part p; APTR before; };
static struct OwnerPlace A;
static void sweep(RTData *rtd) { int t, i; for (t = RTT_MAX - 1; t >= 0; t--) for (i = 0; i < HASH_SIZE; i++) while (rtd->rtd_ResHash[t][i].mlh_Head->mln_Succ) RT_FreeResource(rtd, t, (RTNode *)rtd->rtd_ResHash[t][i].mlh_Head); }
static void acc_hears(struct Ear *e, ULONG m, ULONG how)
{   /* may be told again if its teller is removed: it goes on where the lists are */
    struct acc *a = (struct acc *)e; if (m != LM_ENDS || !a->rtd) return;
    sweep(a->rtd); x_FreeMem(a->rtd, sizeof(RTData)); a->rtd = NULL;
}
/* RT_Init() without memory writes to address 8 (shown: the first run of this ended there). Who begins the run looks before */
static int roomy(void) { APTR m = x_AllocMem(sizeof(RTData), 0); if (m) x_FreeMem(m, sizeof(RTData)); return m != NULL; }
static void room(struct OwnerPlace *op, struct Life *l) { free(l); }
/* a run with an account of 1998, or a library; join: a participation in one that is there */
static struct run *begin(struct Task *t, struct ctx *c, struct run *join)
{
    struct Task *was = cur; struct run *r = join; memset(c, 0, sizeof *c); cur = t; c->before = FIELD(t);
    if (!join) { r = calloc(1, sizeof *r); life_Begin(&A, &r->l, 0); r->l.lf_Room = room; FIELD(t) = NULL; if (roomy()) RT_Init(); r->a.rtd = FIELD(t); r->a.e.e_Function = acc_hears; r->a.e.e_Flags = EF_RESUME; life_Listen(&A, &r->l, &r->a.e); }
    part_Begin(&A, t, &c->p, &r->l, join != NULL); FIELD(t) = r->a.rtd; cur = was; return r;
}
static struct Life *leave(struct Task *t, struct ctx *c, int keep) { struct Life *l = part_Leave(&A, t, &c->p, keep); FIELD(t) = c->before; return l; }
#define ALL_BACK (out == 0 && !L[0].count && !L[1].count && !L[2].count && !L[0].under && !L[1].under && !L[2].under)
int main(int argc, char **v)
{
    struct Library *a, *b; struct ctx s, p, q; struct run *r, *lib; struct Life *k; long n; list_New(PLACE_PARTS(&A)); loud = argc > 1;
    printf("predictions, written before the first run: all yes, but for the last two\n");
    clean(); begin(&T[0], &s, NULL); AllocMem(100, 0); a = OpenLibrary("one", 0); HAND(a); n = out;
    begin(&T[0], &p, NULL); AllocMem(10, 0); b = OpenLibrary("two", 0); leave(&T[0], &p, 0);
    check("a program in a Shell: what it forgot is back at its end, the Shell has everything", out == n && !b->count && a->count == 1 && !a->lost, 1);
    leave(&T[0], &s, 0); check("after the Shell everything is back", ALL_BACK, 1);
    clean(); begin(&T[0], &s, NULL); begin(&T[0], &p, NULL); a = OpenLibrary("one", 0); HAND(a); cur = &T[1]; part_TaskGone(&A, &T[0], T[0].id); parts_[0] = NULL; check("removed in the middle of a program: both accounts back, by another task", ALL_BACK && a->lost == 1, 1);
    clean(); r = begin(&T[0], &p, NULL); begin(&T[1], &q, r); cur = &T[1]; a = OpenLibrary("one", 0); HAND(a); leave(&T[1], &q, 0); check("a thread opens for the program and ends: the program has it", a->count == 1 && !a->lost, 1); cur = &T[0]; leave(&T[0], &p, 0); check("back with the program", ALL_BACK, 1);
    clean(); begin(&T[0], &p, NULL); a = OpenLibrary("one", 0); lib = begin(&T[0], &q, NULL); b = OpenLibrary("crt", 0); HAND(b); leave(&T[0], &q, 1);   /* its set-up */
    begin(&T[0], &q, lib); AllocMem(30, 0); leave(&T[0], &q, 0);                                                                                      /* a call */
    begin(&T[1], &s, NULL); cur = &T[1]; OpenLibrary("one", 0); cur = &T[0]; leave(&T[0], &p, 0); check("a library with an account of its own, in set-up and call: whole after the first user", !b->lost && b->count == 1 && a->count == 1, 1);
    cur = &T[1]; leave(&T[1], &s, 0); check("nobody has the library open any more", !a->count, 1); life_End(&A, &lib->l, HOW_OWN); life_Drop(&A, &lib->l); check("its account ends in any task: everything is back", ALL_BACK, 1);
    clean(); begin(&T[0], &s, NULL); a = OpenLibrary("one", 0); HAND(a); failat = 1; begin(&T[0], &p, NULL); failat = 0; leave(&T[0], &p, 0); check("no memory for the program's account: the Shell keeps library and account", a->count == 1 && !a->lost && FIELD(&T[0]), 1); leave(&T[0], &s, 0);
    clean(); begin(&T[0], &s, NULL); failat = 1; begin(&T[0], &p, NULL); failat = 0; check("   and that program can open libraries", OpenLibrary("one", 0) != NULL, 0); leave(&T[0], &p, 0); leave(&T[0], &s, 0);
    clean(); begin(&T[0], &p, NULL); failat = 1; check("no memory for the note: the library is opened all the same", OpenLibrary("one", 0) != NULL, 0); failat = 0; leave(&T[0], &p, 0); check("nothing left", ALL_BACK, 1);
    printf(bad ? "%d NOT AS PREDICTED\n" : "all as predicted\n", bad); return bad;
}
