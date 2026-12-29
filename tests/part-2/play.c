/* Original project material, MIT licence. One and the same history on every system: programs open libraries, are given blocks, close, end; libraries are unloaded. By chance, from a seed.
 * It does not say what is owed. It puts each block in a class by who still lives, and says how many were lost there:
 *   open      somebody has the library open (G1)                      rest      loaded, nobody has it open
 *   loader    unloaded; who was given it lives and had loaded it (G2) opener    unloaded; who was given it lives, somebody else had loaded it (G3)
 *   byloader  unloaded; who was given it has ended, who loaded it lives   other  only a third one lives who had opened it (H1 by its words)
 *   nobody    unloaded, no opener lives: here a block that stays is kept too long (H3, H8)
 * usage: play D SEED STEPS [t][x][v]     v: say at once what is lost first      w: say each step
 *   k: programs do not free() a library's block. Without k they do, with their OWN free(). free() gives a block to the pool of who CALLS it, so on AROS as it is (and before #1809) this is sound only where
 *      program and library happen to share a pool; elsewhere the allocator traps. Such a run says nothing about the classes      t: every other opening and taking is done by a thread, which ends at once    x: every other program leaves by Exit() */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#define ACTORS 4
#define LIBS 3
#define BLOCKS 400
#define CALL(b, n, type) ((type)__AROS_GETVECADDR(b, n))
struct actor { struct Task *task; volatile int cmd, arg, size, ended; void *volatile result; struct Library *open[LIBS]; int alive, leaves; };
struct stage { struct MsgPort port; struct Task *director; ULONG sig; struct actor a[ACTORS]; } *S;
static struct actor *me;
static char *name(int k) { static char n[LIBS][20]; sprintf(n[k], "givethre%d.library", k + 1); return n[k]; }
static void *act(void *x)
{
    struct Library **l = &me->open[me->arg];
    if (me->cmd == 'O') me->result = *l = OpenLibrary(name(me->arg), 0);
    if (me->cmd == 'C') { CloseLibrary(*l); *l = NULL; }
    if (me->cmd == 'T') me->result = CALL(*l, 7, void *(*)(int))(me->size);
    if (me->cmd == 'F') free(me->result);
    return NULL;
}
static int actor(int n)
{
    S = (struct stage *)FindPort("play"); me = &S->a[n]; me->task = FindTask(NULL); Signal(S->director, S->sig);
    for (;;) {
        Wait(SIGBREAKF_CTRL_F); if (me->cmd == 'E') { if (me->leaves) Exit(0); return 0; }
        if (me->leaves & 2) { pthread_t t; pthread_create(&t, NULL, act, NULL); pthread_join(t, NULL); me->leaves &= ~2; } else act(NULL);
        Signal(S->director, S->sig);
    }
}
static void starter(void)
{
    char line[40]; int n = atoi(FindTask(NULL)->tc_Node.ln_Name + 5); BPTR in = Open("NIL:", MODE_OLDFILE), out = Open("NIL:", MODE_NEWFILE);
    struct TagItem tags[] = { { SYS_Input, (IPTR)in }, { SYS_Output, (IPTR)out }, { NP_StackSize, 65536 }, { TAG_DONE } };
    strcpy(line, "play A 0"); line[7] += n; SystemTagList(line, tags); Close(in); Close(out); Forbid(); S->a[n].ended = 1; Signal(S->director, S->sig);
}
static unsigned rnd; static unsigned r(unsigned n) { rnd = rnd * 1103515245u + 12345u; return (rnd >> 16) % n; }
static int trace, nofree;
static void tell(struct actor *a, int cmd, int arg) { if (trace) { printf("  step: program part %d does %c %d\n", (int)(a - S->a), cmd, arg); fflush(stdout); } a->cmd = cmd; a->arg = arg; a->ended = 0; Signal(a->task, SIGBREAKF_CTRL_F); if (cmd != 'E') Wait(S->sig); else while (!a->ended) Wait(S->sig); }
static struct Library *there(int k) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, name(k)); Permit(); return l; }
static int unload(int k) { struct Library *l; int i; if (trace) { printf("  step: unload %d\n", k); fflush(stdout); } for (i = 0; i < 20 && there(k); i++) { Forbid(); l = there(k); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there(k)) Delay(1); } return !there(k); }
static void churn(void) { static APTR a[300]; static const int size[] = { 66000, 21000, 5200, 1200, 400, 150 }; int i, z; for (i = 0; i < 300; i++) { z = size[i % 6]; if ((a[i] = AllocMem(z, MEMF_ANY))) memset(a[i], 0xEE, z); } for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], size[i % 6]); }
enum { OPEN, REST, LOADER, OPENER, BYLOADER, OTHER, NOBODY, CLASSES }; static const char *const cname[] = { "open", "rest", "loader", "opener", "byloader", "other", "nobody" };
static struct inc { int lib, loaded, loader; unsigned openers; } inc[300]; static int incs, cur[LIBS];
static struct block { unsigned char *m; int size, inc, holder, dead; unsigned seen; } b[BLOCKS]; static int blocks, count[CLASSES], lost[CLASSES], refused;
static int tells; static int life[ACTORS], lives;       /* the number of the program that plays this part now */
static char left_[500];
static int alive(int p) { int i; for (i = 0; i < ACTORS; i++) if (S->a[i].alive && life[i] == p) return 1; return 0; }
static unsigned openers[300][8];
static int whole(struct block *x) { int i; for (i = 0; i < x->size; i++) if (x->m[i] != (unsigned char)(i * 7)) return 0; return 1; }
static int class_(struct block *x)
{
    struct inc *i = &inc[x->inc]; int k, p;
    if (i->loaded) { for (k = 0; k < ACTORS; k++) if (S->a[k].open[i->lib]) return OPEN; return REST; }
    if (alive(x->holder)) return x->holder == i->loader ? LOADER : OPENER;
    if (alive(i->loader)) return BYLOADER;
    for (p = 0; p < lives; p++) if (openers[x->inc][p / 32] >> (p % 32) & 1 && alive(p)) return OTHER;
    return NOBODY;
}
/* Its contents are whole, but does anybody have it? A hole that nobody used again looks whole as well. exec knows: AllocAbs() has it only if it is free */
static int infact(struct block *x) { IPTR a = ((IPTR)x->m + 31) & ~(IPTR)31; APTR m = AllocAbs(32, (APTR)a); if (m) { FreeMem(m, 32); return 0; } return 1; }
static int holes;
static void look(void) { int i, c, gone; churn(); for (i = 0; i < blocks; i++) if (b[i].m && !b[i].dead) { c = class_(&b[i]); if (!(b[i].seen >> c & 1)) { b[i].seen |= 1u << c; count[c]++; } gone = !whole(&b[i]); if (!gone && !infact(&b[i])) { gone = 1; holes++; if (tells) { printf("  a hole nobody used again, block %d, class %s\n", i, cname[c]); fflush(stdout); } }
        if (tells && c == NOBODY && !gone) { printf("  KEPT for nobody: block %d of library %d (loading %d, by program %d), given to program %d of %d, which %s\n", i, inc[b[i].inc].lib, b[i].inc, inc[b[i].inc].loader, b[i].holder, lives, left_[b[i].holder % 500] ? "left by Exit()" : "returned"); fflush(stdout); }
        if (gone) { b[i].dead = 1; if (!lost[c]++ && tells) { printf("  first loss in class %s: library %d is %s, who loaded it %s\n", cname[c], inc[b[i].inc].lib, inc[b[i].inc].loaded ? "loaded" : "unloaded", alive(inc[b[i].inc].loader) ? "lives" : "has ended"); fflush(stdout); } } } }
static void start(int n, int x) { struct actor *a = &S->a[n]; static const char *const nm[] = { "start0", "start1", "start2", "start3" }; memset(a, 0, sizeof(*a)); a->leaves = x && r(2); left_[lives % 500] = a->leaves & 1; life[n] = lives++; CreateNewProcTags(NP_Entry, (IPTR)starter, NP_Name, (IPTR)nm[n], NP_StackSize, 40000, TAG_DONE); while (!a->task) Wait(S->sig); a->alive = 1; }
static void leave(int n) { struct actor *a = &S->a[n]; int k; for (k = 0; k < LIBS; k++) if (a->open[k]) tell(a, 'C', k); tell(a, 'E', 0); a->alive = 0; }
static IPTR play(unsigned seed, int steps, int t, int x)
{
    int i, n, k, s; IPTR before; churn(); Delay(5); before = AvailMem(MEMF_ANY); rnd = seed; blocks = incs = lives = 0; memset(b, 0, sizeof(b)); memset(openers, 0, sizeof(openers));
    for (s = 0; s < steps; s++) {
        struct actor *a; n = r(ACTORS); a = &S->a[n]; k = r(LIBS); i = r(16);
        if (!a->alive) start(n, x);
        else if (i < 1) leave(n);
        else if (i < 5) { if (!a->open[k]) { int was = there(k) != NULL; if (t && r(2)) a->leaves |= 2; tell(a, 'O', k); if (!a->open[k]) refused++; else { if (!was) { cur[k] = incs; inc[incs].lib = k; inc[incs].loaded = 1; inc[incs++].loader = life[n]; } openers[cur[k]][life[n] / 32] |= 1u << (life[n] % 32); } } }
        else if (i < 9) { if (a->open[k]) tell(a, 'C', k); }
        else if (i < 12) { if (a->open[k] && blocks < BLOCKS) { a->size = 100 + r(3000); if (t && r(2)) a->leaves |= 2; if (tells && !alive(inc[cur[k]].loader)) { printf("  library %d allocates, and who loaded it has ended\n", k); fflush(stdout); } tell(a, 'T', k); if (a->result) { b[blocks].m = a->result; b[blocks].size = a->size; b[blocks].inc = cur[k]; b[blocks++].holder = life[n]; } else refused++; } }
        else if (i < 13) { if (!nofree) for (i = 0; i < blocks; i++) if (b[i].m && !b[i].dead && b[i].holder == life[n]) { a->result = b[i].m; tell(a, 'F', 0); b[i].m = NULL; break; } }
        else { struct Library *l = there(k); if (l && !l->lib_OpenCnt) { if (unload(k)) inc[cur[k]].loaded = 0; } }
        look();
    }
    for (n = 0; n < ACTORS; n++) if (S->a[n].alive) { leave(n); look(); }
    for (k = 0; k < LIBS; k++) if (there(k)) { if (unload(k)) inc[cur[k]].loaded = 0; look(); }
    churn(); Delay(5); return before - AvailMem(MEMF_ANY);
}
int main(int argc, char **argv)
{
    int i, t, x; long missing; unsigned seed; char *o = argc > 4 ? argv[4] : "";
    if (argc < 3) return 5; if (argv[1][0] == 'A') return actor(atoi(argv[2]));
    S = calloc(1, sizeof(*S)); S->port.mp_Node.ln_Name = "play"; S->port.mp_Node.ln_Type = NT_MSGPORT; S->port.mp_Flags = PA_IGNORE; S->director = FindTask(NULL); S->sig = 1u << AllocSignal(-1); AddPort(&S->port);
    seed = atoi(argv[2]); t = !!strchr(o, 't'); x = !!strchr(o, 'x'); tells = !!strchr(o, 'v'); trace = !!strchr(o, 'w'); nofree = !!strchr(o, 'k'); play(9999, 60, t, x); memset(count, 0, sizeof(count)); memset(lost, 0, sizeof(lost)); refused = 0;
    missing = play(seed, atoi(argv[3]), t, x);
    printf("seed %u%s%s: %d programs, %d loadings, %d blocks, %d refused; lost of", seed, t ? ", threads" : "", x ? ", Exit()" : "", lives, incs, blocks, refused);
    for (i = 0; i < CLASSES; i++) if (i != NOBODY) printf(" %s %d/%d", cname[i], lost[i], count[i]); printf("; kept for nobody %d/%d; missing %ld%s\n", count[NOBODY] - lost[NOBODY], count[NOBODY], missing, holes ? "; holes that looked whole" : "");
    RemPort(&S->port); FreeSignal(__builtin_ctz(S->sig)); return 0;
}
