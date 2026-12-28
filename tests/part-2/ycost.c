/* Original project material, MIT licence. What would way J cost on this machine? The MODEL (host/younger.h) runs as a program, beside what the system does today.
 * ycost r: 22 owners and up to 24 memories, as the census found, instead of 40 and up to 200
 * No part of it is in the system. Times in ns from DateStamp(), each loop about a second. A system without owners gives the model only */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
typedef ULONG y_u32; typedef UQUAD y_u64;
#define Y_LOCK(t) Forbid()
#define Y_UNLOCK(t) Permit()
#define Y_BETWEEN() do { } while (0)
#include "host/younger.h"
#define ONE "giveone.library"
APTR TaskResBase; static struct ytable T; static struct Library *one; static BPTR self; static struct { struct y mark, y; y_u32 more[40]; } o, others[40]; static struct y *mem[210]; static int nmem; static struct { struct y y; y_u32 more[4]; } pool[210];
static void gone(struct y *m) { }
static ULONG ticks(void) { struct DateStamp d; DateStamp(&d); return d.ds_Minute * 3000 + d.ds_Tick; }
static void born(void) { y_u32 b = Y_BITS(y_need(&T, Y_OWNER)); y_enter(&T, &o.y, Y_OWNER, b); }
static void end(void) { y_end(&T, &o.y, gone, &o.mark); }
static void work(int what)
{
    APTR p; struct TaskContext *c; struct Library *l; int i;
    switch (what) {
    case 0: break;
    case 1: p = AllocMem(80, MEMF_PUBLIC | MEMF_CLEAR); FreeMem(p, 80); break;
    case 2: born(); end(); break;
    case 3: born(); for (i = 0; i < 3 && i < nmem; i++) y_open(&T, &o.y, mem[i]); end(); break;
    case 4: y_open(&T, &others[0].y, mem[0]); break;
    case 5: case 6: case 7: if ((c = BeginTaskContext(NULL, TOK_TASK))) { for (i = 5; i < what; i++) { l = OpenLibrary(ONE, 0); if (l) CloseLibrary(l); } EndTaskContext(c, FALSE); } break;
    case 8: { struct DosLibrary *d = DOSBase; RunCommand(self, 65536, "C\n", 2); DOSBase = d; } break; }
}
static ULONG timed(int what)
{
    ULONG n = 1, t = 0, i, s; for (;;) { s = ticks(); while (ticks() == s); s = ticks(); for (i = 0; i < n; i++) work(what); t = ticks() - s; if (t >= 40 || n > 4000000) break; n = t < 4 ? n * 8 : n * 50 / t + 1; }
    return (ULONG)((UQUAD)t * 20000000 / n);
}
static LONG run(char *args, ULONG length)
{
    static const int count[] = { 0, 3, 10, 50, 200 }, real[] = { 0, 3, 8, 16, 24 }; int i, k, no = args[0] == 'r' ? 22 : 40; ULONG base, a, b, c, d; if (args[0] == 'C') return 0; self = Cli()->cli_Module;
    TaskResBase = OpenResource("task.resource"); if (!TASKRES_HASOWNERS(TaskResBase)) TaskResBase = NULL; base = timed(0); y_table(&T);
    say(S("AllocMem() and FreeMem() %id ns; sizes: struct y %id, with 32 bits\n"), (IPTR)timed(1) - base, (IPTR)sizeof(struct y));
    for (i = 0; i < no; i++) y_enter(&T, &others[i].y, Y_OWNER, 32);
    for (k = 0; k < 5; k++) { while (nmem < (no == 22 ? real : count)[k]) { mem[nmem] = &pool[nmem].y; y_enter(&T, mem[nmem], Y_LOADED, 64); nmem++; } y_most = 0; a = timed(2) - base; b = timed(3) - base; say(S("J, %id owners, %id memories: "), (IPTR)no, (IPTR)nmem); say(S("an owner made and ended %id ns, "), (IPTR)a); say(S("with 3 openings %id ns; at most %id in one hold\n"), (IPTR)b, (IPTR)y_most); }
    say(S("J, an opening that is noted already %id ns\n"), (IPTR)timed(4) - base);
    if (TaskResBase && (one = OpenLibrary(ONE, 0))) { a = timed(5) - base; b = timed(6) - base; c = timed(7) - base; say(S("today: an owner made and ended %id ns; "), (IPTR)a); say(S("an opening %id ns, "), (IPTR)c - b); say(S("the first by an owner %id ns more (two records)\n"), (IPTR)(b - a) - (c - b)); CloseLibrary(one); }
    say(S("RunCommand() of an empty program %id ns\n"), (IPTR)timed(8) - base); return 0;
}
