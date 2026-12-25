/* Thread-specific keys: what a new key shows, and who frees the values.
 *
 *   keyprobe basic          ordinary use, has to pass everywhere
 *   keyprobe threads        delete and create a key while a pthread and the
 *                           initial task hold values for it
 *   keyprobe foreign        the same for a task pthreads did not create
 *   keyprobe leak           bytes lost per foreign task; destructors run
 *   keyprobe reload none    keyprobe.library is expunged and loaded again; a
 *   keyprobe reload value   surviving client had done nothing, stored a
 *   keyprobe reload self    value, or only called pthread_self()
 *
 * "reload self" can crash the guest: run it on its own. */
#include <dos/dostags.h>
#include <exec/memory.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/keyprobe.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include "anycpu.h"

struct Library *KeyProbeBase;
static struct Task *parent, *child;
static pthread_key_t key;
static volatile int step;
static void * volatile seen;
static void * volatile destroyed_value;
static volatile int destroyed;
static pthread_t pthread_self_of_main;

static void destructor(void *value) { destroyed_value = value; destroyed++; }
static void until(int n) { while (step < n) Delay(1); }

/* threads, foreign */
static void hold_value(void)
{
    pthread_setspecific(key, (void *)0x222);
    step = 1; until(2);
    seen = pthread_getspecific(key);
}
static void *worker(void *arg) { hold_value(); return arg; }
static void foreign(void)
{
    hold_value();
    Forbid(); step = 3;
}
static void reuse(int pthread)
{
    pthread_t t;
    pthread_key_t old;
    void *mine;
    int same;

    pthread_key_create(&key, NULL);
    old = key;
    pthread_setspecific(key, (void *)0x111);
    if (pthread) pthread_create(&t, NULL, worker, NULL);
    else CreateNewProcTags(NP_Entry, (IPTR)foreign, NP_Name, (IPTR)"keyprobe foreign", NP_StackSize, 65536, TAG_DONE);
    until(1);
    pthread_key_delete(key);
    pthread_key_create(&key, destructor);
    same = key == old;
    mine = pthread_getspecific(key);
    step = 2;
    if (pthread) pthread_join(t, NULL); else until(3);
    Delay(10);
    printf("%s: same key number %d; new key reads: initial task %p, other %p; new destructor ran %d time(s), value %p\n",
        pthread ? "pthread" : "foreign task", same, mine, seen, destroyed, destroyed_value);
}

/* basic */
static volatile int good;
static void use(void)
{
    pthread_t self = pthread_self();
    int ok = pthread_getspecific(key) == NULL;
    pthread_setspecific(key, (void *)0x1); pthread_setspecific(key, (void *)0x333);
    Delay(2);
    good = ok && pthread_getspecific(key) == (void *)0x333 && pthread_self() == self && self != pthread_self_of_main;
}
static void *basic_worker(void *arg) { use(); return arg; }
static void basic_foreign(void) { use(); Forbid(); step = 1; }
static void basic(void)
{
    pthread_t t;
    int g1, g2, d1;
    pthread_self_of_main = pthread_self();
    pthread_key_create(&key, destructor);
    pthread_setspecific(key, (void *)0x111);
    pthread_create(&t, NULL, basic_worker, NULL); pthread_join(t, NULL);
    g1 = good; good = 0; d1 = destroyed == 1 && destroyed_value == (void *)0x333;
    CreateNewProcTags(NP_Entry, (IPTR)basic_foreign, NP_Name, (IPTR)"keyprobe foreign", NP_StackSize, 65536, TAG_DONE);
    until(1); g2 = good;
    printf("basic: pthread %s, its destructor %s, foreign task %s, initial task %s\n", g1 ? "ok" : "FAIL", d1 ? "ok" : "FAIL",
        g2 ? "ok" : "FAIL", pthread_getspecific(key) == (void *)0x111 ? "ok" : "FAIL");
}

/* leak */
static int store;
static void client(void)
{
    if (store) pthread_setspecific(key, (void *)0x1234);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static long lost(int with_value, int count)
{
    IPTR before;
    int i;
    store = with_value;
    for (i = 0, before = 0; i < count + 5; i++) {
        if (i == 5) { Delay(25); before = AvailMem(MEMF_ANY); }
        CreateNewProcTags(NP_Entry, (IPTR)client, NP_Name, (IPTR)"keyprobe client", NP_StackSize, 65536, TAG_DONE);
        Wait(SIGBREAKF_CTRL_E);
    }
    Delay(25);
    return (long)(before - AvailMem(MEMF_ANY)) / count;
}

/* reload */
static int what;
/* The stubs call through the global base; the library has only one */
static struct Library *open_probe(void) { return KeyProbeBase = OpenLibrary("keyprobe.library", 0); }
static void survivor(void)
{
    struct Library *base = open_probe();
    if (what == 1) KeySet((APTR)0x7777);
    if (what == 2) seen = (void *)(IPTR)KeySelf();
    CloseLibrary(base);
    Signal(parent, SIGBREAKF_CTRL_E);
    Wait(SIGBREAKF_CTRL_F);
    base = open_probe();
    seen = KeyGet();
    CloseLibrary(base);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static void other(void)
{
    struct Library *base = open_probe();
    KeySet((APTR)0x1);
    CloseLibrary(base);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
static void reload(void)
{
    int present;
    struct Library *base = open_probe();
    if (!base) { printf("no library\n"); return; }
    child = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)survivor, NP_Name, (IPTR)"keyprobe survivor", NP_StackSize, 65536, TAG_DONE);
    Wait(SIGBREAKF_CTRL_E);
    if (what == 2) { printf("survivor's first pthread_self(): %p\n", seen); fflush(stdout); }
    CloseLibrary(base);
    FreeVec(AllocVec(~0UL >> 2, MEMF_ANY));
    Forbid(); present = FindName(&SysBase->LibList, "keyprobe.library") != NULL; Permit();
    printf("library still in memory after the flush: %d\n", present); fflush(stdout);
    base = open_probe();
    CreateNewProcTags(NP_Entry, (IPTR)other, NP_Name, (IPTR)"keyprobe other", NP_StackSize, 65536, TAG_DONE);
    Wait(SIGBREAKF_CTRL_E);
    Signal(child, SIGBREAKF_CTRL_F);
    Wait(SIGBREAKF_CTRL_E);
    printf("survivor reads from the reloaded library: %p\n", seen);
    CloseLibrary(base);
}

int main(int argc, char **argv)
{
    parent = FindTask(NULL);
    run_on_any_cpu();
    if (argc < 2) return 20;
    if (!strcmp(argv[1], "threads")) reuse(1);
    else if (!strcmp(argv[1], "foreign")) reuse(0);
    else if (!strcmp(argv[1], "basic")) basic();
    else if (!strcmp(argv[1], "leak")) {
        long control, with_value;
        pthread_key_create(&key, destructor);
        control = lost(0, 200); with_value = lost(1, 200);
        printf("bytes lost per foreign task: control %ld, with a value %ld; destructors run %d of 205\n", control, with_value, destroyed);
    } else if (argc > 2) {
        what = !strcmp(argv[2], "value") ? 1 : !strcmp(argv[2], "self") ? 2 : 0;
        reload();
    }
    return 0;
}
