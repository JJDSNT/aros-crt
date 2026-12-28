/* Original project material, MIT licence. What does way J cost in its third form, above all who opens nothing? The MODEL (host/younger3.h) runs as a program;
 * no part of it is in the system. Times in ns from DateStamp(). usage: ycost3 [s]   s: only the start of an empty program, many times */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
typedef ULONG y_u32; typedef UQUAD y_u64;
#define Y_LOCK(t) Forbid()
#define Y_UNLOCK(t) Permit()
#define Y_BETWEEN() do { } while (0)
#include "host/younger3.h"
#define ONE "giveone.library"
APTR TaskResBase; static struct ytable T; static struct Library *one; static BPTR self; struct big { struct y y; y_u32 more[4]; }; static struct big o, others[60], pool[60], extra; static struct y *mem[60]; static int nmem, waiting;
static void gone(struct y *m) { }
static ULONG ticks(void) { struct DateStamp d; DateStamp(&d); return d.ds_Minute * 3000 + d.ds_Tick; }
static void born(void) { y_u32 b = Y_BITS(y_need(&T, Y_OWNER)); y_owner(&T, &o.y, b); }
static void load(struct y *m) { y_u32 b = Y_BITS(y_need(&T, Y_LOADED)); y_load(&T, m, b); }
static void work(int what)
{
    struct TaskContext *c; struct Library *l; int i; struct y *x = &o.y; struct ytable *t = &T;
    switch (what) {
    case 0: break;
    case 1: Y_LOCK(t); x->birth = ++t->births; x->kind = Y_OWNER; y_put(&t->waiting, x); Y_UNLOCK(t); Y_LOCK(t); y_out(x); Y_UNLOCK(t); break;     /* number and link, as the system does already */
    case 2: born(); y_end(&T, &o.y, gone); break;
    case 3: born(); for (i = 0; i < waiting && i < nmem; i++) y_open(&T, &o.y, mem[i]); y_end(&T, &o.y, gone); break;
    case 4: load(&extra.y); y_drop(&T, &extra.y, 0, gone); break;
    case 5: case 6: case 7: if ((c = BeginTaskContext(NULL, TOK_TASK))) { for (i = 5; i < what; i++) { l = OpenLibrary(ONE, 0); if (l) CloseLibrary(l); } EndTaskContext(c, FALSE); } break;
    case 8: { struct DosLibrary *d = DOSBase; RunCommand(self, 65536, "C\n", 2); DOSBase = d; } break; }
}
static ULONG timed(int what, ULONG least)
{
    ULONG n = 1, t = 0, i, s; for (;;) { s = ticks(); while (ticks() == s); s = ticks(); for (i = 0; i < n; i++) work(what); t = ticks() - s; if (t >= least || n > 4000000) break; n = t < 4 ? n * 8 : n * (least + 10) / t + 1; }
    return (ULONG)((UQUAD)t * 20000000 / n);
}
static LONG run(char *args, ULONG length)
{
    static const int count[] = { 0, 3, 8, 24, 50 }; int i, k; ULONG base, a, b, c, v[15], x; if (args[0] == 'C') return 0; self = Cli()->cli_Module;
    if (args[0] == 's') { for (i = 0; i < 15; i++) v[i] = timed(8, 25); for (i = 0; i < 15; i++) for (k = i + 1; k < 15; k++) if (v[k] < v[i]) x = v[i], v[i] = v[k], v[k] = x; say(S("RunCommand() of an empty program, 15 times: least %id, middle %id, most %id ns\n"), (IPTR)v[0], (IPTR)v[7], (IPTR)v[14]); return 0; }
    TaskResBase = OpenResource("task.resource"); if (!TASKRES_HASOWNERS(TaskResBase)) TaskResBase = NULL; base = timed(0, 50); y_table(&T);
    for (i = 0; i < 22; i++) y_owner(&T, &others[i].y, 64);
    say(S("number and link, as today, %id ns; struct y %id bytes\n"), (IPTR)timed(1, 50) - base, (IPTR)sizeof(struct y));
    for (k = 0; k < 5; k++) { while (nmem < count[k]) { mem[nmem] = &pool[nmem].y; load(mem[nmem]); nmem++; } a = timed(2, 50) - base; waiting = 1; b = timed(3, 50) - base; waiting = 3; c = timed(3, 50) - base; say(S("22 owners, %id memories: an owner that opens nothing %id ns, "), (IPTR)nmem, (IPTR)a); say(S("1 opening %id, 3 openings %id ns\n"), (IPTR)b, (IPTR)c); }
    say(S("a memory loaded and unloaded, 22 owners with places %id ns\n"), (IPTR)timed(4, 50) - base);
    { ULONG s, n = 0, t0; UQUAD sum = 0; (void)sum; t0 = ticks(); while (ticks() == t0); s = ticks(); while (ticks() - s < 100) { for (i = 22; i < 42; i++) y_owner(&T, &others[i].y, 64); load(&extra.y); y_drop(&T, &extra.y, 0, gone); for (i = 22; i < 42; i++) y_end(&T, &others[i].y, gone); n++; } a = (ULONG)((UQUAD)(ticks() - s) * 20000000 / n); say(S("the same with 20 owners that came since, and their birth and end: %id ns; at most %id entries in one hold\n"), (IPTR)a, (IPTR)y_most); }
    if (TaskResBase && (one = OpenLibrary(ONE, 0))) { a = timed(5, 50) - base; b = timed(6, 50) - base; c = timed(7, 50) - base; say(S("today: an owner made and ended %id ns; the first opening by an owner %id ns more than another\n"), (IPTR)a, (IPTR)(b - a) - (c - b)); CloseLibrary(one); }
    return 0;
}
