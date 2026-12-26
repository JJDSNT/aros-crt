/* Original project material, MIT licence.
 *
 * Tests of the core of the prototype R.1 itself (docs/prototype-r.md), not of
 * a guarantee: does every start of a run have one end, in the right order, and
 * do files and memory last as long as a thread of the program does?
 * It listens to the same notices as the C libraries, as one more hook.
 *   core             all; report in SYS:out/core.log
 *   core inner N     itself, nested N times more
 *   core thread      a thread outlives main(), which leaves with Exit()
 *   core join       threads end while main() goes on: is its memory still there?
 *   core leave how   "exit": exit(); "Exit": Exit(); "fall": return
 */
#define LOG "SYS:out/core.log"
#include "../qualification/cases/note.h"
#include <dos/dostags.h>
#include <exec/semaphores.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct RunHook;
struct Saved { struct MinNode node; struct RunHook *hook; IPTR value[3]; };
struct RunHook { struct MinNode node; void (*enter)(struct Saved *); void (*leave)(struct Saved *); };
struct RunHooks { struct SignalSemaphore sem; struct MinList hooks; };

static struct Task *me;
static int starts, ends, depth, deepest, wrong, processes, unknown;
static IPTR open_[16];
static void enter(struct Saved *s)
{
    if (FindTask(NULL) != me) return;
    s->value[0] = ++starts;
    if (depth < 16) open_[depth] = starts;
    if (++depth > deepest) deepest = depth;
}
static void leave(struct Saved *s)
{
    if (FindTask(NULL) != me) { if (!s) { Forbid(); processes++; Permit(); } return; }
    if (!s) { unknown++; return; }
    ends++; depth--;
    if (depth < 0 || depth > 15 || open_[depth] != s->value[0]) wrong++;
}
static struct RunHook hook = { .enter = enter, .leave = leave };

static int run(const char *path, const char *args)
{
    char line[80];
    LONG r = -1;
    BPTR seg = LoadSeg(S(path));
    if (!seg) return -1;
    snprintf(line, sizeof line, "%s\n", args);
    r = RunCommand(seg, 65536, (STRPTR)line, strlen(line));
    UnLoadSeg(seg);
    return r;
}
static void clear(void) { starts = ends = depth = deepest = wrong = processes = unknown = 0; }
static void tell(const char *name, IPTR lost)
{
    note(F("%s starts %p ends %p"), F(name), starts, ends);
    note(F(" order wrong %p unknown %p deepest %p lost %p\n"), wrong, unknown, deepest, lost);
}
static void many(const char *name, const char *args, int n)
{
    IPTR before;
    int i;
    for (i = 0; i < 5; i++) run("C:core", args);
    clear(); before = AvailMem(MEMF_ANY);
    for (i = 0; i < n; i++) run("C:core", args);
    {
        IPTR after = AvailMem(MEMF_ANY);
        tell(name, after < before ? (before - after) / n : 0);     /* more free than before: 0 */
    }
}

static int fd; static char *block;
static void *late(void *arg)
{
    int i, ok;
    (void)arg;
    ok = await_signal("main-gone", 10);
    for (i = 0; i < 5000 && block[i] == 0x55; i++) ;
    ok = ok && write(fd, "thread\n", 7) == 7;
    note(F("thread wrote %p its memory whole %p\n"), ok, i == 5000);
    return NULL;
}
static void *brief(void *arg) { return arg; }
static void join(void)
{
    pthread_t t;
    char *taken[8], *more;
    int i, k, whole = 1;
    block = malloc(5000); memset(block, 0x55, 5000);
    for (i = 0; i < 3; i++) if (pthread_create(&t, NULL, brief, NULL) || pthread_join(t, NULL)) return;
    Delay(25);
    /* whoever gets memory that was given back too early writes over it */
    for (i = 0; i < 8; i++) if ((taken[i] = AllocMem(65536, MEMF_ANY))) memset(taken[i], 0xAA, 65536);
    for (k = 0; k < 5000; k++) whole &= block[k] == 0x55;
    for (i = 0; i < 8; i++) if (taken[i]) FreeMem(taken[i], 65536);
    more = whole ? malloc(100) : NULL;
    note(F("joined, memory whole %p malloc works %p\n"), whole, more != NULL);
    if (!whole) Exit(0);
}
static int locked(void)
{
    BPTR l = Lock(S("RAM:core.txt"), EXCLUSIVE_LOCK);
    if (l) UnLock(l);
    return !l;
}

int main(int argc, char **argv)
{
    struct RunHooks *reg;
    char *w = argc > 1 ? argv[1] : "";
    if (!strcmp(w, "leave")) {
        char *p = malloc(3000);
        if (p) memset(p, 1, 3000);
        if (!strcmp(argv[2], "exit")) exit(0);
        if (!strcmp(argv[2], "Exit")) Exit(0);
        return 0;
    }
    if (!strcmp(w, "inner")) {
        char a[24]; int n = atoi(argv[2]);
        snprintf(a, sizeof a, "inner %d", n - 1);
        return n ? run("C:core", a) + 1 : 0;
    }
    if (!strcmp(w, "join")) { join(); return 0; }
    if (!strcmp(w, "thread")) {
        pthread_t t;
        fd = open("RAM:core.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666); write(fd, "main\n", 5);
        block = malloc(5000); memset(block, 0x55, 5000);
        if (pthread_create(&t, NULL, late, NULL)) return 20;
        pthread_detach(t); Delay(25); Exit(0);
    }
    me = FindTask(NULL);
    Forbid(); reg = (struct RunHooks *)FindSemaphore((STRPTR)"crt.run-hooks.v1"); Permit();
    if (!reg) { note(F("no notices here\n"), 0); return 5; }
    ObtainSemaphore(&reg->sem); AddTail((struct List *)&reg->hooks, (struct Node *)&hook.node); ReleaseSemaphore(&reg->sem);

    many("return", "leave fall", 100); many("exit()", "leave exit", 100); many("Exit()", "leave Exit", 100);
    run("C:core", "join");
    clear(); note(F("nested returned %p\n"), run("C:core", "inner 5")); tell("nested", 0);
    clear();
    {
        BPTR seg = LoadSeg(S("C:core"));
        struct Process *p = seg ? CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_Arguments, (IPTR)"leave Exit\n", NP_Cli, TRUE, NP_Name, (IPTR)"core child", TAG_DONE) : NULL;
        Delay(100); note(F("process made %p ends told %p\n"), p != NULL, processes);
    }
    clear();
    {
        BPTR seg = LoadSeg(S("C:core")); LONG r;
        r = RunCommand(seg, 65536, (STRPTR)"thread\n", 7);
        note(F("thread main gone %p file still open %p\n"), r == 0, locked());
        give_signal("main-gone"); Delay(150);
        note(F("thread gone, file still open %p\n"), locked());
        UnLoadSeg(seg);
    }
    tell("thread", 0);
    ObtainSemaphore(&reg->sem); Remove((struct Node *)&hook.node); ReleaseSemaphore(&reg->sem);
    note(F("done\n"), 0);
    return 0;
}
