/* Records of tasks that pthreads did not create: every way to end, many at
 * once, and repeated loads of a library.
 *
 *   keystress end           plain exec tasks that return
 *   keystress remove        plain exec tasks removed by another task
 *   keystress process       DOS processes that return
 *     each prints the bytes lost per task without and with a stored value
 *   keystress mix SECONDS   pthreads and foreign tasks start and end all the
 *                           time and check their own values, while keys are
 *                           created and deleted. The CPUs seen are
 *                           printed
 *   keystress first         tasks come and go while the first one is still in its
 *                           first pthread_setspecific(); needs a library built
 *                           with a delay there (widen.sh) to mean anything
 *   keystress stall         a pthread's destructor takes two seconds: how long
 *                           does RemTask() of an unrelated task take meanwhile?
 *   keystress cost          time of the key functions with 0 and with 32 other
 *                           pthreads and 32 foreign tasks alive
 *   keystress race SECONDS  one task creates and deletes keys as fast as it can
 *                           while pthreads and foreign tasks use their own
 *   keystress unload N      keyprobe.library is loaded and expunged N times
 *                           while one client survives; memory and slot numbers */
#include <dos/dostags.h>
#include <exec/memory.h>
#include <exec/tasks.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <proto/keyprobe.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include "anycpu.h"

APTR TaskResBase;
struct Library *KeyProbeBase;
static struct Task *parent;
static pthread_key_t key;
static int store;
static volatile int stop;

/* end, remove, process */
static void finish(void)
{
    if (store) pthread_setspecific(key, (void *)0x1234);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static void linger(void)
{
    if (store) pthread_setspecific(key, (void *)0x1234);
    Signal(parent, SIGBREAKF_CTRL_E); Wait(0);
}
static struct Task *plain(void (*entry)(void))
{
    return NewCreateTask(TASKTAG_PC, (IPTR)entry, TASKTAG_NAME, (IPTR)"keystress task", TASKTAG_STACKSIZE, 32768, TAG_DONE);
}
static long lost(int how, int with_value, int count)
{
    IPTR before = 0;
    int i;
    store = with_value;
    for (i = 0; i < count + 5; i++) {
        struct Task *t = NULL;
        if (i == 5) { Delay(25); before = AvailMem(MEMF_ANY); }
        if (how == 2) CreateNewProcTags(NP_Entry, (IPTR)finish, NP_Name, (IPTR)"keystress process", NP_StackSize, 32768, TAG_DONE);
        else if (!(t = plain(how ? linger : finish))) { printf("no task\n"); return -1; }
        Wait(SIGBREAKF_CTRL_E);
        if (how == 1) { Delay(1); RemTask(t); }
    }
    Delay(25);
    return (long)(before - AvailMem(MEMF_ANY)) / count;
}

/* mix: lanes below LANES / 2 are pthreads, the others foreign processes */
#define LANES 6
#define MARK() ((void *)(((IPTR)FindTask(NULL) << 1) | 1))
static struct SignalSemaphore count_sem;
static int errors, rounds[LANES];
static unsigned cpus;
static volatile int lane_done[LANES];   /* 0 running, 1 ended, 2 not started */

static void bad(int n) { ObtainSemaphore(&count_sem); errors |= n; ReleaseSemaphore(&count_sem); }
static void use(int lane)
{
    int i;
    void *mine = MARK();
    if (pthread_getspecific(key) != NULL) bad(1);
    pthread_setspecific(key, mine);
    for (i = 0; i < 2000; i++)
        if (pthread_getspecific(key) != mine) { bad(2); break; }
    Delay(lane & 1);
    if (pthread_getspecific(key) != mine) bad(4);
    ObtainSemaphore(&count_sem);
    cpus |= 1u << sched_getcpu();
    rounds[lane]++;
    ReleaseSemaphore(&count_sem);
}
static void foreign_lane(void)
{
    int lane = FindTask(NULL)->tc_Node.ln_Name[1] - '0';
    use(lane);
    Forbid(); lane_done[lane] = 1;
}
static void *pthread_lane(void *arg) { use((int)(IPTR)arg); return NULL; }
static void destructor(void *v) { if (v != MARK()) bad(8); }
static LONG ticks(void)
{
    struct DateStamp d;
    DateStamp(&d);
    return (d.ds_Days & 7) * 24 * 60 * 3000 + d.ds_Minute * 3000 + d.ds_Tick;
}
static void mix(int seconds)
{
    static char names[LANES][8];
    pthread_t t[LANES];
    int i, reused = 0, total[2] = { 0, 0 };
    IPTR before = 0;
    LONG start;

    InitSemaphore(&count_sem);
    pthread_key_create(&key, destructor);
    for (i = 0; i < LANES; i++) { snprintf(names[i], 8, "L%d", i); lane_done[i] = 2; }
    start = ticks();
    while (ticks() - start < seconds * 50) {
        /* a round in which every lane has ended is the reference */
        if (!before && ticks() - start > 100) {
            for (i = LANES / 2; i < LANES; i++) while (!lane_done[i]) Delay(1);
            Delay(25);
            before = AvailMem(MEMF_ANY);
        }
        for (i = 0; i < LANES; i++) {
            if (!lane_done[i]) continue;
            lane_done[i] = 0;
            if (i < LANES / 2) {
                if (pthread_create(&t[i], NULL, pthread_lane, (void *)(IPTR)i)) { bad(16); lane_done[i] = 2; }
            } else if (!CreateNewProcTags(NP_Entry, (IPTR)foreign_lane, NP_Name, (IPTR)names[i], NP_StackSize, 65536, TAG_DONE)) {
                bad(32); lane_done[i] = 2;
            }
        }
        /* another key comes and goes: always NULL when new */
        for (i = 0; i < 20; i++) {
            pthread_key_t k;
            if (pthread_key_create(&k, NULL)) { bad(64); break; }
            if (pthread_getspecific(k) != NULL) reused++;
            pthread_setspecific(k, (void *)0x9);
            pthread_key_delete(k);
        }
        for (i = 0; i < LANES / 2; i++) if (!lane_done[i]) { pthread_join(t[i], NULL); lane_done[i] = 1; }
    }
    for (i = LANES / 2; i < LANES; i++) while (!lane_done[i]) Delay(1);
    Delay(25);
    for (i = 0; i < LANES; i++) total[i >= LANES / 2] += rounds[i];
    printf("mix: %d pthreads, %d foreign tasks, CPUs seen 0x%x, errors 0x%x, new keys with an old value %d, bytes lost %ld\n",
        total[0], total[1], cpus, errors, reused, (long)(before - AvailMem(MEMF_ANY)));
}

/* first */
static pthread_key_t second;
static int inherited;
static void first_one(void) { pthread_setspecific(key, (void *)1); Forbid(); Signal(parent, SIGBREAKF_CTRL_D); }
static void next_one(void)
{
    pthread_setspecific(key, (void *)2);
    if (pthread_getspecific(second) != NULL) inherited++;
    pthread_setspecific(second, (void *)3);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static void first(void)
{
    int i, inside;
    pthread_key_create(&key, NULL); pthread_key_create(&second, NULL);
    plain(first_one); Delay(2);
    for (i = 0; i < 10; i++) { plain(next_one); Wait(SIGBREAKF_CTRL_E); }
    inside = !(SetSignal(0, 0) & SIGBREAKF_CTRL_D);
    Wait(SIGBREAKF_CTRL_D);
    for (i = 0; i < 10; i++) { plain(next_one); Wait(SIGBREAKF_CTRL_E); }
    printf("first: the first task was still busy: %d; new tasks that found another's value: %d of 20\n", inside, inherited);
}

/* stall */
static volatile int in_destructor;
static void slow_destructor(void *v) { in_destructor = 1; Delay(100); in_destructor = 2; }
static void *stall_thread(void *arg) { pthread_setspecific(key, (void *)1); return NULL; }
static void idle(void) { Signal(parent, SIGBREAKF_CTRL_E); Wait(0); }
static void stall(void)
{
    pthread_t t;
    struct Task *victim;
    LONG start, took;
    pthread_key_create(&key, slow_destructor);
    store = 1;
    plain(finish); Wait(SIGBREAKF_CTRL_E); Delay(5);      /* a foreign task was seen */
    victim = plain(idle); Wait(SIGBREAKF_CTRL_E);
    pthread_create(&t, NULL, stall_thread, NULL);
    while (!in_destructor) Delay(1);
    start = ticks(); RemTask(victim); took = ticks() - start;
    printf("stall: RemTask() took %ld ms, destructor %s\n", (long)took * 20, in_destructor == 1 ? "still running" : "over");
    pthread_join(t, NULL);
}

/* cost */
static double now(void) { struct timeval tv; gettimeofday(&tv, NULL); return tv.tv_sec + tv.tv_usec / 1e6; }
#define TIME(what, body) do { long n_ = 0, i_; double t0 = now(), t1; \
    do { for (i_ = 0; i_ < 200; i_++) { body; } n_ += 200; } while ((t1 = now()) - t0 < 1.0); \
    printf("  %-34s %8ld ns\n", what, (long)((t1 - t0) / n_ * 1e9)); } while (0)
#define OTHERS 32
static volatile int others_ready;
static void *live_thread(void *arg) { pthread_setspecific(key, (void *)2); Forbid(); others_ready++; Permit(); while (!stop) Delay(5); return NULL; }
static void live_task(void)
{
    pthread_setspecific(key, (void *)3); Forbid(); others_ready++; Permit();
    while (!stop) Delay(5);
    Forbid(); others_ready--;
}
static void measure(void)
{
    pthread_key_t k;
    void *volatile v;
    TIME("create and delete a key", pthread_key_create(&k, NULL); pthread_key_delete(k));
    TIME("getspecific", v = pthread_getspecific(key));
    TIME("setspecific", pthread_setspecific(key, (void *)4));
    TIME("pthread_self", pthread_self());
}
static void measure_foreign(void) { pthread_setspecific(key, (void *)5); measure(); Forbid(); Signal(parent, SIGBREAKF_CTRL_E); }
static void cost(void)
{
    static pthread_t t[OTHERS];
    int i, round;
    pthread_key_create(&key, NULL);
    pthread_setspecific(key, (void *)1);
    for (round = 0; round < 2; round++) {
        printf("cost: %d other pthreads and foreign tasks; initial task:\n", round * OTHERS);
        measure();
        printf(" foreign task:\n"); fflush(stdout);
        CreateNewProcTags(NP_Entry, (IPTR)measure_foreign, NP_Name, (IPTR)"cost", NP_StackSize, 65536, NP_Output, (IPTR)Output(), NP_CloseOutput, FALSE, TAG_DONE);
        Wait(SIGBREAKF_CTRL_E);
        if (round) break;
        for (i = 0; i < OTHERS; i++) {
            if (pthread_create(&t[i], NULL, live_thread, NULL)) printf("no pthread\n");
            CreateNewProcTags(NP_Entry, (IPTR)live_task, NP_Name, (IPTR)"live", NP_StackSize, 32768, TAG_DONE);
        }
        while (others_ready < 2 * OTHERS) Delay(5);
    }
    stop = 1;
    for (i = 0; i < OTHERS; i++) pthread_join(t[i], NULL);
    while (others_ready > OTHERS) Delay(5);
}

/* race */
static volatile long race_uses[8];
static volatile int race_bad, race_running;
static void race_use(int lane)
{
    pthread_key_t own;
    unsigned long n = 0;
    if (pthread_key_create(&own, NULL)) { race_bad |= 1; return; }
    if (pthread_getspecific(own) != NULL) race_bad |= 2;
    while (!stop) {
        void *mine = (void *)(IPTR)(++n * 8 + lane + 1);
        pthread_setspecific(own, mine);
        if (pthread_getspecific(own) != mine) race_bad |= 4;
        if (pthread_getspecific(key) != NULL && pthread_getspecific(key) != (void *)0x77) race_bad |= 8;
        if (!(n & 1023)) cpus |= 1u << sched_getcpu();
        race_uses[lane]++;
    }
    pthread_key_delete(own);
}
static void *race_thread(void *arg) { race_use((int)(IPTR)arg); return NULL; }
static void race_task(void) { race_use(FindTask(NULL)->tc_Node.ln_Name[1] - '0'); Forbid(); race_running--; }
static void race(int seconds)
{
    static char names[8][4];
    pthread_t t[4];
    long keys = 0, old = 0, uses = 0;
    LONG start;
    int i;
    pthread_key_create(&key, NULL);
    race_running = 4;
    for (i = 0; i < 4; i++) {
        pthread_create(&t[i], NULL, race_thread, (void *)(IPTR)i);
        snprintf(names[i], 4, "L%d", i + 4);
        CreateNewProcTags(NP_Entry, (IPTR)race_task, NP_Name, (IPTR)names[i], NP_StackSize, 65536, TAG_DONE);
    }
    start = ticks();
    while (ticks() - start < seconds * 50) {
        pthread_key_t k[4];
        for (i = 0; i < 4; i++) {
            if (pthread_key_create(&k[i], NULL)) { race_bad |= 16; k[i] = PTHREAD_KEYS_MAX; continue; }
            if (pthread_getspecific(k[i]) != NULL) old++;
            pthread_setspecific(k[i], (void *)0x55);
            keys++;
        }
        for (i = 0; i < 4; i++) if (k[i] < PTHREAD_KEYS_MAX) pthread_key_delete(k[i]);
        if (!(keys & 1023)) Delay(1);
    }
    stop = 1;
    for (i = 0; i < 4; i++) pthread_join(t[i], NULL);
    while (race_running) Delay(1);
    for (i = 0; i < 8; i++) uses += race_uses[i];
    printf("race: %ld keys created, %ld with an old value, %ld uses by 8 tasks, CPUs seen 0x%x, errors 0x%x\n", keys, old, uses, cpus, race_bad);
}

/* unload */
static struct Task *survivor_task;
static volatile int wrong;
static void survivor(void)
{
    struct Library *b;
    IPTR n;
    for (n = 1;; n++) {
        Wait(SIGBREAKF_CTRL_F);
        if (stop) break;
        b = OpenLibrary("keyprobe.library", 0);
        if (KeyGet() != NULL) wrong++;
        KeySet((APTR)(n | 0x70000)); KeySelf();
        if (KeyGet() != (APTR)(n | 0x70000)) wrong++;
        CloseLibrary(b);
        Signal(parent, SIGBREAKF_CTRL_E);
    }
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static void shortlived(void) { KeySelf(); KeySet((APTR)0x5); Forbid(); Signal(parent, SIGBREAKF_CTRL_E); }
/* The highest number in use: numbers that were given back come first */
static LONG highest_slot(void)
{
    LONG s[16], last = 0;
    int k;
    for (k = 0; k < 16; k++) if ((s[k] = AllocTaskStorageSlot()) > last) last = s[k];
    while (k--) FreeTaskStorageSlot(s[k]);
    return last;
}
static void unload(int times)
{
    int i, j, stuck = 0;
    LONG first = 0;
    IPTR before = 0;
    long bytes;

    TaskResBase = OpenResource("task.resource");
    survivor_task = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)survivor, NP_Name, (IPTR)"keystress survivor", NP_StackSize, 65536, TAG_DONE);
    for (i = 0; i < times + 2; i++) {
        if (i == 2) { first = highest_slot(); before = AvailMem(MEMF_ANY); }
        if (!(KeyProbeBase = OpenLibrary("keyprobe.library", 0))) { printf("no library\n"); return; }
        for (j = 0; j < 3; j++) {
            CreateNewProcTags(NP_Entry, (IPTR)shortlived, NP_Name, (IPTR)"keystress short", NP_StackSize, 65536, TAG_DONE);
            Wait(SIGBREAKF_CTRL_E);
        }
        Signal(survivor_task, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E);
        Delay(5);
        CloseLibrary(KeyProbeBase);
        FreeVec(AllocVec(~0UL >> 2, MEMF_ANY));
        Forbid(); if (FindName(&SysBase->LibList, "keyprobe.library")) stuck++; Permit();
    }
    bytes = (long)(before - AvailMem(MEMF_ANY)) / times;
    printf("unload: %d cycles, not expunged %d, survivor's wrong values %d, bytes lost per cycle %ld, slot numbers used up %ld\n",
        times, stuck, wrong, bytes, (long)(highest_slot() - first));
    stop = 1; Signal(survivor_task, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E); Delay(10);
}

int main(int argc, char **argv)
{
    parent = FindTask(NULL);
    run_on_any_cpu();
    if (argc < 2) return 20;
    if (!strcmp(argv[1], "mix")) mix(argc > 2 ? atoi(argv[2]) : 10);
    else if (!strcmp(argv[1], "first")) first();
    else if (!strcmp(argv[1], "stall")) stall();
    else if (!strcmp(argv[1], "cost")) cost();
    else if (!strcmp(argv[1], "race")) race(argc > 2 ? atoi(argv[2]) : 10);
    else if (!strcmp(argv[1], "unload")) unload(argc > 2 ? atoi(argv[2]) : 10);
    else {
        int how = !strcmp(argv[1], "end") ? 0 : !strcmp(argv[1], "remove") ? 1 : 2;
        long control, with_value;
        pthread_key_create(&key, NULL);
        control = lost(how, 0, 100); with_value = lost(how, 1, 100);
        printf("%s: bytes lost per task: control %ld, with a value %ld\n", argv[1], control, with_value);
    }
    return 0;
}
