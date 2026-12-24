/* Behaviour of the C runtime for tasks that did not start it.
 *
 *   ctxprobe tls    pthread keys used by tasks not created by pthread_create()
 *   ctxprobe env    getenv() through one posixc base from two processes
 *
 * The tasks below stand for clients of a resident library that contains its
 * own copy of the pthread link library, or that has one posixc base. */
#include <dos/dostags.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TASKS 200
static struct Task *parent;
static pthread_key_t key;
static int use_key, destroyed;
static void *seen;

static void destructor(void *value) { (void)value; destroyed++; }

static void client(void)
{
    if (use_key) pthread_setspecific(key, (void *)0x1234);
    Forbid();
    Signal(parent, SIGBREAKF_CTRL_E);
}
static void stale_client(void)
{
    pthread_setspecific(key, (void *)0x5678);
    pthread_key_delete(key);
    pthread_key_create(&key, destructor);
    seen = pthread_getspecific(key);
    Forbid();
    Signal(parent, SIGBREAKF_CTRL_E);
}
static void run(void (*entry)(void), int count)
{
    while (count--) {
        CreateNewProcTags(NP_Entry, (IPTR)entry, NP_Name, (IPTR)"ctxprobe client", NP_StackSize, 65536, TAG_DONE);
        Wait(SIGBREAKF_CTRL_E);
    }
    Delay(25);
}
static long lost(int with_key)
{
    IPTR before;
    use_key = with_key;
    run(client, 5);                     /* slots and tables exist now */
    before = AvailMem(MEMF_ANY);
    run(client, TASKS);
    return (long)(before - AvailMem(MEMF_ANY));
}

static char *parent_value, first[32], child_value[32];
static int same;
static void env_client(void)
{
    char *v;
    SetVar("CTXPROBE", "of-the-child", -1, GVF_LOCAL_ONLY);
    v = getenv("CTXPROBE");             /* the parent's posixc base */
    snprintf(child_value, sizeof(child_value), "%s", v ? v : "(none)");
    same = v == parent_value;
    Forbid();
    Signal(parent, SIGBREAKF_CTRL_E);
}

int main(int argc, char **argv)
{
    parent = FindTask(NULL);
    if (argc > 1 && !strcmp(argv[1], "tls")) {
        long control, with_key;
        pthread_key_create(&key, destructor);
        control = lost(0);
        with_key = lost(1);
        printf("tasks %d, bytes lost per task: control %ld, with a key %ld\n", TASKS, control / TASKS, with_key / TASKS);
        printf("destructors run: %d of %d\n", destroyed, TASKS + 5);
        run(stale_client, 1);
        printf("value of a new key after delete and create: %p\n", seen);
    } else {
        SetVar("CTXPROBE", "of-the-parent", -1, GVF_LOCAL_ONLY);
        parent_value = getenv("CTXPROBE");
        snprintf(first, sizeof(first), "%s", parent_value);
        run(env_client, 1);
        printf("parent read \"%s\", child read \"%s\", same storage %d, parent's pointer now reads \"%s\"\n",
            first, child_value, same, same ? parent_value : "(not read)");
    }
    return 0;
}
