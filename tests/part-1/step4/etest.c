/* Whose errno is it? docs/design-part-1.md, step 5. MIT licence.   usage: etest; with an argument it is the program inside */
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <dos/dos.h>
#include <exec/memory.h>
#include <resources/task.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <proto/stdc.h>
#if defined(__mc68000) && !defined(RAW_EXIT)
/* F71: Exit() on m68k writes A1 to A2 - 168, whatever A2 is. Here it is given a place for that; -DRAW_EXIT: as an ordinary program */
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#else
#define LEAVE() Exit(0)
#endif
APTR TaskResBase; extern struct Library *StdCBase;
static int bad;
static void check(const char *t, int ok, long a, long b) { bad += !ok; printf("%s %s: %ld %ld\n", ok ? "ok" : "NOT", t, a, b); fflush(stdout); }
static int *seen[3], value[3];
static void *thread(void *a) { int i = (IPTR)a; value[i] = errno; errno = 100 + i; Delay(10); seen[i] = &errno; if (errno != 100 + i) value[i] = -1; return NULL; }
static struct Task *me; static int *foreign; static volatile int fvalue;
static void plain(void) { foreign = &errno; errno = 66; fvalue = errno; Signal(me, SIGBREAKF_CTRL_E); Wait(0); }
static void run(const char *how, LONG n) { BPTR seg = LoadSeg("C:etest"); if (!seg) { check("cannot load", 0, 0, 0); return; } RunCommand(seg, 65536, (STRPTR)how, n); UnLoadSeg(seg); }
int main(int argc, char **argv)
{
    FILE *f; int *p, inner = -1, i; pthread_t t[2]; struct Library *l;
    if (argc > 1) { i = errno; if ((f = fopen("T:etest", "w"))) { fprintf(f, "%d", i); fclose(f); } errno = 33; if (argv[1][0] == 'e') { fflush(stdout); LEAVE(); } return 0; }
    TaskResBase = OpenResource("task.resource"); p = &errno;
    for (i = 0; i < 2; i++) {
        errno = 77; run(i ? "exit\n" : "return\n", i ? 5 : 7); { int now = errno; int *q = &errno; inner = -1;
        check(i ? "E2 value and address afterwards, inner one left by Exit()" : "E2 value and address afterwards", now == 77 && q == p, now, q == p); }
        if ((f = fopen("T:etest", "r"))) { if (fscanf(f, "%d", &inner) != 1) inner = -2; fclose(f); }
        check("E1 a program inside begins with 0", inner == 0, inner, 0); }
    remove("T:etest");
    errno = 5; if ((l = OpenLibrary("stdc.library", 0))) { struct Library *mine = StdCBase; int *q; StdCBase = l; q = &errno; StdCBase = mine; check("E3 the same through another base", q == p && errno == 5, q == p, errno); CloseLibrary(l); }
    for (i = 0; i < 2; i++) pthread_create(&t[i], NULL, thread, (void *)(IPTR)i);
    for (i = 0; i < 2; i++) pthread_join(t[i], NULL);
    check("E4 two threads, each its own, from 0", !value[0] && !value[1] && seen[0] != seen[1] && seen[0] != p && seen[1] != p && errno == 5, value[0], value[1]);
    if (TASKRES_HASOWNERS(TaskResBase)) { struct TaskContext *c = CurrentTaskContext(FALSE), *n = c ? BeginTaskContext(c->tcx_Owner, 0) : NULL; int in = -1; if (n) { in = errno; errno = 6; EndTaskContext(n, FALSE); } check("E5 a context on top has its own", in == 0 && errno == 5, in, errno); }
    { struct Task *task; int k; IPTR before = 0, after = 0; me = FindTask(NULL); errno = 5;
      for (k = 0; k < 12; k++) {
        if (k == 4) { Delay(20); before = AvailMem(MEMF_ANY); }
        task = NewCreateTask(TASKTAG_NAME, "etest plain", TASKTAG_PC, plain, TASKTAG_STACKSIZE, 32768, TAG_DONE); if (!task) break;
        Wait(SIGBREAKF_CTRL_E); Delay(2); RemTask(task); }
      Delay(20); after = AvailMem(MEMF_ANY);
      check("E6 a plain task has its own; nothing is left of 8", k == 12 && foreign != p && fvalue == 66 && errno == 5 && before == after, fvalue, (long)(before - after)); }
    errno = 5;
    if ((l = OpenLibrary("own.library", 0))) { check("E7 a library that is loaded leaves it alone", errno == 5, errno, 0); CloseLibrary(l); } else check("no own.library", 0, 0, 0);
    { struct DateStamp a, b; volatile int *q; LONG ticks; long n = sizeof(APTR) == 4 ? 100000 : 5000000;      /* an emulated 68030 is slow */ int j; for (j = 0; j < 2; j++) { DateStamp(&a); for (i = 0; i < n; i++) q = &errno; DateStamp(&b); (void)q; }
      ticks = (b.ds_Minute - a.ds_Minute) * 3000 + b.ds_Tick - a.ds_Tick; printf("E9 %ld ns for each errno\n", (long)(ticks * 20000000LL / n)); }
    printf("%d wrong\n", bad); return bad ? 10 : 0;
}
