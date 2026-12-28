/* Original project material, MIT licence. Who else takes memory while a test counts it?
 * usage: others SECONDS. Opens and allocates nothing itself. Notes each AllocMem() and FreeMem() of other tasks, reads AvailMem() all the time,
 * and whenever it differs from the first value says which blocks of other tasks are out at that moment.
 * A block that was there before the start is not known: its FreeMem() is counted apart. */
#include "probe.h"
#define OUT 64
#define KINDS 40
static struct { APTR at; ULONG size; char task[24]; } out[OUT];
static struct { ULONG size, taken, given; char task[24]; } kind[KINDS];
static struct Task *me; static APTR old, oldfree; static volatile ULONG full, unknown, unknownbytes;
static void name(char *to) { const char *n = FindTask(NULL)->tc_Node.ln_Name; int i; for (i = 0; n && n[i] && i < 23; i++) to[i] = n[i]; to[i] = 0; }
static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static void count(const char *n, ULONG size, int given)
{ int i; for (i = 0; i < KINDS && kind[i].size && !(kind[i].size == size && same(kind[i].task, n)); i++); if (i == KINDS) { full++; return; } if (!kind[i].size) { int k; kind[i].size = size; for (k = 0; k < 24; k++) kind[i].task[k] = n[k]; } if (given) kind[i].given++; else kind[i].taken++; }
static AROS_LH2(APTR, noted, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT APTR p; int i; Forbid(); p = AROS_CALL2(APTR, old, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase);
  if (p && FindTask(NULL) != me) { char n[24]; name(n); count(n, size, 0); for (i = 0; i < OUT && out[i].at; i++); if (i < OUT) { int k; out[i].at = p; out[i].size = size; for (k = 0; k < 24; k++) out[i].task[k] = n[k]; } else full++; } Permit(); return p; AROS_LIBFUNC_EXIT }
static AROS_LH2(void, gone, AROS_LHA(APTR, p, A1), AROS_LHA(IPTR, size, D0), struct ExecBase *, SysBase, 35, Exec)
{ AROS_LIBFUNC_INIT int i; Forbid();
  if (p && FindTask(NULL) != me) { char n[24]; name(n); count(n, size, 1); for (i = 0; i < OUT && out[i].at != p; i++); if (i < OUT) out[i].at = NULL; else { unknown++; unknownbytes += size; } }
  AROS_CALL2NR(void, oldfree, AROS_LCA(APTR, p, A1), AROS_LCA(IPTR, size, D0), struct ExecBase *, SysBase); Permit(); AROS_LIBFUNC_EXIT }
static struct { SIPTR less; ULONG when, blocks, size[12]; char task[12][24]; } seen[12];
static LONG run(char *args, ULONG length)
{
    int i, k, n = 0, secs = 0, differ = 0; ULONG reads = 0; IPTR first, was, now; struct DateStamp s, t; ULONG tick;
    for (i = 0; args[i] >= '0' && args[i] <= '9'; i++) secs = secs * 10 + args[i] - '0'; if (!secs) secs = 20;
    me = FindTask(NULL); Forbid(); old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(noted, Exec, 33)); oldfree = SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, AROS_SLIB_ENTRY(gone, Exec, 35)); first = was = AvailMem(MEMF_ANY); Permit();
    DateStamp(&s);
    do { Forbid(); now = AvailMem(MEMF_ANY); reads++;
        if (now != was) { differ++; if (n < 12) { seen[n].less = first - now; seen[n].when = reads; for (i = k = 0; i < OUT; i++) if (out[i].at) { if (k < 12) { int c; seen[n].size[k] = out[i].size; for (c = 0; c < 24; c++) seen[n].task[k][c] = out[i].task[c]; } k++; } seen[n].blocks = k; n++; } was = now; }
        Permit(); if (!(reads & 63)) Delay(1); DateStamp(&t); tick = (t.ds_Minute - s.ds_Minute) * 3000 + t.ds_Tick - s.ds_Tick; } while (tick < secs * 50);
    Forbid(); SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, oldfree); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); Permit(); Delay(10);
    say(S("   %id seconds, %id readings, the free memory changed %id times\n"), (IPTR)secs, (IPTR)reads, (IPTR)differ);
    for (i = 0; i < n; i++) { say(S("   reading %id: %id bytes less than at first, %id blocks of others out:"), (IPTR)seen[i].when, seen[i].less, (IPTR)seen[i].blocks); for (k = 0; k < 12 && k < seen[i].blocks; k++) say(S(" %id (%s)"), (IPTR)seen[i].size[k], S(seen[i].task[k])); say(S("\n")); }
    for (i = 0; i < KINDS && kind[i].size; i++) say(S("   %s: %id bytes, taken %id, given back %id\n"), S(kind[i].task), (IPTR)kind[i].size, (IPTR)kind[i].taken, (IPTR)kind[i].given);
    say(S("   given back from before the start: %id, %id bytes; not noted: %id\n"), (IPTR)unknown, (IPTR)unknownbytes, (IPTR)full); return 0;
}
