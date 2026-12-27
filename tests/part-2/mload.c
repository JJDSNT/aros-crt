/* Original project material, MIT licence. Two forms for the memory of a library, under load, without a C library.
 * mload FORM OWNERS TASKS [x]   FORM p: a pool for each owner; s: single blocks in a list, one semaphore for each owner
 *   2 seconds of mixed work: 60 % 16 to 127 bytes, 30 % to 1 KB, 10 % to 8 KB; each 16th step the system itself takes or gives 1 to 32 KB
 *   prints pairs of malloc and free for each second, the time of one, bytes held for the bytes in use, the largest free block and, where memory is a list, the number of free pieces
 *   FORM n: the same steps without memory, to see how far the system itself scales
 *   x: shortage. All but about 600 KB is taken away. How many blocks of 100 bytes fit; does 4 KB fit when every second one is freed; is everything back */
#include "probe.h"
#include <devices/timer.h>
#ifndef MEMF_MANAGED
#define MEMF_MANAGED (1L << 15)      /* private to exec */
#endif
#define SLOTS 32
struct owner { APTR pool; struct SignalSemaphore sem; struct MinList list; };
struct head { struct MinNode node; ULONG size; ULONG pad; };
#define HEAD ((sizeof(struct head) + 15) & ~15)
static int form, owners, tasks; static struct owner own[64]; static volatile int left; static volatile ULONG total; static struct Task *boss; static volatile ULONG failed; static volatile IPTR used, held, big[2], pieces[2];
static ULONG next(ULONG *r) { *r = *r * 1103515245 + 12345; return *r >> 8; }
static APTR get(struct owner *o, ULONG n)
{ struct head *h; static struct head none; if (form == 'n') { none.size = HEAD; return &none; } if (form == 'p') h = AllocPooled(o->pool, n + HEAD); else { h = AllocMem(n + HEAD, MEMF_ANY); if (h) { ObtainSemaphore(&o->sem); ADDTAIL((struct List *)&o->list, (struct Node *)h); ReleaseSemaphore(&o->sem); } } if (h) h->size = n + HEAD; return h; }
static void put(struct owner *o, APTR p)
{ struct head *h = p; if (form == 'n') return; if (form == 'p') FreePooled(o->pool, h, h->size); else { ObtainSemaphore(&o->sem); REMOVE((struct Node *)h); ReleaseSemaphore(&o->sem); FreeMem(h, h->size); } }
static ULONG ticks(void) { struct DateStamp d; DateStamp(&d); return d.ds_Minute * 3000 + d.ds_Tick; }
static IPTR count(void)
{ IPTR n = 0; struct MemHeader *m; Forbid(); ForeachNode(&SysBase->MemList, m) if (!(m->mh_Attributes & MEMF_MANAGED)) { struct MemChunk *c; for (c = m->mh_First; c; c = c->mc_Next) n++; } Permit(); return n; }
static void work(void)
{
    ULONG r = (ULONG)(IPTR)FindTask(NULL) | 1, n = 0, end, now, half = 0; static ULONG number; ULONG me; APTR *slot, sys[16]; ULONG ssz[16]; int i, k, first;
    Forbid(); me = number++; Permit(); for (i = 0; i < 16; i++) sys[i] = NULL;
    /* the tasks share the owners evenly; with fewer owners than tasks they use the same */
    slot = AllocMem(owners * SLOTS * sizeof(APTR), MEMF_ANY | MEMF_CLEAR); end = ticks() + 100;
    if (slot) for (;;) {
        for (k = 0; k < 50; k++) {
            ULONG v = next(&r); int o = tasks > 1 ? (owners >= tasks ? me % owners : v % owners) : v % owners, s = (v >> 6) % SLOTS; APTR *p = &slot[o * SLOTS + s];
            if (*p) { put(&own[o], *p); *p = NULL; n++; }
            else { ULONG w = next(&r) % 10, z = next(&r); z = w < 6 ? 16 + z % 112 : w < 9 ? 128 + z % 896 : 1024 + z % 7168; if (!(*p = get(&own[o], z))) failed++; }
            if (form != 'n' && !(v & 0xf000)) { i = (v >> 2) & 15; if (sys[i]) { FreeMem(sys[i], ssz[i]); sys[i] = NULL; } else { ssz[i] = 1024 + next(&r) % 31744; sys[i] = AllocMem(ssz[i], MEMF_ANY); } } }
        now = ticks(); if (!half && now >= end - 50) { half = 1; if (!me) { big[0] = AvailMem(MEMF_ANY | MEMF_LARGEST); pieces[0] = count(); } }
        if (now >= end) break; }
    if (!me) { big[1] = AvailMem(MEMF_ANY | MEMF_LARGEST); pieces[1] = count(); }
    for (i = 0; i < 16; i++) if (sys[i]) FreeMem(sys[i], ssz[i]);
    if (!me) { IPTR a, u = 0; for (i = 0; i < owners * SLOTS; i++) if (slot[i]) u += ((struct head *)slot[i])->size - HEAD; used = u; }
    if (slot) { for (i = 0; i < owners * SLOTS; i++) if (slot[i]) put(&own[i / SLOTS], slot[i]); FreeMem(slot, owners * SLOTS * sizeof(APTR)); }
    Forbid(); total += n; if (!--left) Signal(boss, SIGBREAKF_CTRL_E);
}
static LONG run(char *args, ULONG length)
{
    int i, x = 0; IPTR a0, a1, a2; char *p = args; boss = FindTask(NULL); form = *p++; while (*p == ' ') p++; while (*p >= '0' && *p <= '9') owners = owners * 10 + *p++ - '0'; while (*p == ' ') p++; while (*p >= '0' && *p <= '9') tasks = tasks * 10 + *p++ - '0'; while (*p == ' ') p++; x = *p == 'x';
    if (owners < 1 || owners > 64 || tasks < 1 || tasks > 8) return 20; a0 = AvailMem(MEMF_ANY);
    for (i = 0; i < owners; i++) { InitSemaphore(&own[i].sem); NEWLIST((struct List *)&own[i].list); if (form == 'p' && !(own[i].pool = CreatePool(MEMF_ANY | MEMF_SEM_PROTECTED, 4096, 1024))) return 20; }
    a1 = AvailMem(MEMF_ANY); say(S("%s, %id owners, %id tasks: empty %id bytes each\n"), S(form == 'p' ? "pool" : form == 'n' ? "no memory at all" : "single"), owners, tasks, (a0 - a1) / owners);
    if (x) {
        struct eat { struct eat *n; IPTR z; } *eaten = NULL, *e; { int f; for (f = 0; f < 3; f++) { APTR z = AllocMem(0x7ffffff0, MEMF_ANY); if (z) FreeMem(z, 0x7ffffff0); Delay(25); } } struct cell { struct cell *n; } ; static APTR blk[12000]; IPTR l; int n = 0, back; APTR four; IPTR before, ok;
        while (AvailMem(MEMF_ANY) > 600000) { IPTR all = AvailMem(MEMF_ANY) - 600000; l = AvailMem(MEMF_ANY | MEMF_LARGEST) & ~4095; if (l > all) l = (all & ~4095) ; if (l < 4096) break; if (l > 4096) l -= 0; while (l >= 4096 && !(e = AllocMem(l, MEMF_ANY))) l >>= 1; if (l < 4096) break; e->n = eaten; e->z = l; eaten = e; }
        { APTR z = AllocMem(0x7ffffff0, MEMF_ANY); if (z) FreeMem(z, 0x7ffffff0); } Delay(50); before = AvailMem(MEMF_ANY); while (n < 12000 && (blk[n] = get(&own[0], 100))) n++;
        for (i = 0; i < n; i += 2) { put(&own[0], blk[i]); blk[i] = NULL; } four = get(&own[0], 4000); ok = four != NULL; if (four) put(&own[0], four); { APTR s4 = AllocMem(4096, MEMF_ANY); a2 = s4 != NULL; if (s4) FreeMem(s4, 4096); }
        for (i = 1; i < n; i += 2) put(&own[0], blk[i]); l = AvailMem(MEMF_ANY); while (eaten) { e = eaten; eaten = e->n; FreeMem(e, e->z); }
        say(S("  shortage: %id free, %id blocks of 100 fitted; every second freed: 4 KB for the library %s, for the system %s; %id bytes not back\n"), before, n, S(ok ? "yes" : "NO"), S(a2 ? "yes" : "NO"), before - l);
    } else {
        left = tasks; if (tasks == 1) { left = 2; work(); Permit(); }
        else { int made = 0; for (i = 0; i < tasks; i++) if (CreateNewProcTags(NP_Entry, (IPTR)work, NP_Name, (IPTR)"mload", NP_StackSize, 16384, TAG_DONE)) made++; if (made < tasks) return 20; Wait(SIGBREAKF_CTRL_E); Delay(5); }
        say(S("  %id pairs a second, %id ns each; %id failed; largest free %id KB, then %id KB; free pieces %id, then %id\n"), total / 2, total ? (ULONG)(2000000000UL / total) * tasks : 0, failed, big[0] >> 10, big[1] >> 10, pieces[0], pieces[1]); }
    { IPTR n = 100, h; APTR q[100]; a1 = AvailMem(MEMF_ANY); for (i = 0; i < 100; i++) q[i] = get(&own[0], 100); h = a1 - AvailMem(MEMF_ANY); for (i = 0; i < 100; i++) if (q[i]) put(&own[0], q[i]); if (!x) say(S("  100 blocks of 100 bytes take %id\n"), h); }
    if (form == 'p') for (i = 0; i < owners; i++) DeletePool(own[i].pool); return 0;
}
