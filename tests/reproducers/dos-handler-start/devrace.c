/* Original project material, MIT licence.
 *
 * What do tasks get that use a DOS device for the first time at the same
 * moment? Only dos.library and exec.library calls in the tasks: no pthread,
 * no C library.
 *
 *   devrace DEVICES TASKS [cold|loaded|warm]
 *
 * Each trial adds a device of its own (pipe-handler, not started yet). The
 * tasks then all look it up, open a name of their own for writing and open the
 * same name for reading. The handler's code is
 *   cold    not loaded yet: tasks may each load a copy
 *   loaded  loaded, not started: handlers started twice share one copy and
 *           its variables
 *   warm    started before the tasks are let go: the control
 *
 * Expected: one handler, thus one port for every task, and no failed Open().
 */
#include <dos/dostags.h>
#include <dos/filehandler.h>
#include <exec/memory.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 16
static struct SignalSemaphore gate;
static struct { char name[32]; struct MsgPort *port; LONG werr, rerr; volatile int step; } t[MAX];
static volatile int next, done;

static void child(void)
{
    struct DevProc *dp;
    BPTR w, r;
    int i;

    Forbid(); i = next++; Permit();
    ObtainSemaphoreShared(&gate);
    ReleaseSemaphore(&gate);
    t[i].step = 1;
    if ((dp = GetDeviceProc((CONST_STRPTR)t[i].name, NULL))) {
        t[i].port = dp->dvp_Port;
        FreeDeviceProc(dp);
    }
    t[i].step = 2;
    if (!(w = Open((CONST_STRPTR)t[i].name, MODE_NEWFILE)))
        t[i].werr = IoErr();
    else {
        t[i].step = 3;
        if (!(r = Open((CONST_STRPTR)t[i].name, MODE_OLDFILE)))
            t[i].rerr = IoErr();
        t[i].step = 4;
        if (r) Close(r);
        Close(w);
    }
    t[i].step = 5;
    Forbid(); done++;   /* until the task has ended */
}

static BSTR bstr(const char *s)
{
    int i, n = strlen(s);
    BSTR b = MKBADDR(AllocVec(AROS_BSTR_MEMSIZE4LEN(n), MEMF_PUBLIC | MEMF_CLEAR));

    for (i = 0; i < n; i++) AROS_BSTR_putchar(b, i, s[i]);
    AROS_BSTR_setstrlen(b, n);
    return b;
}

int main(int argc, char **argv)
{
    int devices = argc > 1 ? atoi(argv[1]) : 10, tasks = argc > 2 ? atoi(argv[2]) : 4;
    const char *how = argc > 3 ? argv[3] : "cold";
    int d, i, j, several = 0, failed = 0;

    if (tasks > MAX) tasks = MAX;
    InitSemaphore(&gate);
    for (d = 0; d < devices; d++) {
        struct DeviceNode *dn;
        struct DevProc *dp;
        char dev[16];
        int ports = 0, bad = 0, none = 0, wait;

        snprintf(dev, sizeof dev, "FH%d", d);
        if (!(dn = (struct DeviceNode *)MakeDosEntry((CONST_STRPTR)dev, DLT_DEVICE))) return 20;
        dn->dn_Handler = bstr("L:pipe-handler");
        if (!strcmp(how, "loaded") && !(dn->dn_SegList = LoadSeg((CONST_STRPTR)"L:pipe-handler"))) { printf("no handler\n"); return 20; }
        dn->dn_StackSize = 65536;
        dn->dn_Priority = 5;
        dn->dn_GlobalVec = (BPTR)-1;
        if (!AddDosEntry((struct DosList *)dn)) { printf("AddDosEntry failed\n"); return 20; }

        memset(t, 0, sizeof t);
        next = done = 0;
        for (i = 0; i < tasks; i++) snprintf(t[i].name, sizeof t[i].name, "%s:n%d", dev, i);
        if (!strcmp(how, "warm") && (dp = GetDeviceProc((CONST_STRPTR)t[0].name, NULL))) FreeDeviceProc(dp);
        ObtainSemaphore(&gate);
        for (i = 0; i < tasks; i++)
            if (!CreateNewProcTags(NP_Entry, (IPTR)child, NP_Name, (IPTR)"devrace child", NP_StackSize, 65536, TAG_DONE))
                { printf("no process\n"); fflush(stdout); Wait(0); }
        while (next < tasks) Delay(1);
        Delay(2);
        ReleaseSemaphore(&gate);
        for (wait = 0; done < tasks && wait < 250; wait++) Delay(1);

        for (i = 0; i < tasks; i++) {
            if (!t[i].port) none++;
            else {
                for (j = 0; j < i && t[j].port != t[i].port; j++) ;
                if (j == i) ports++;
            }
            if (t[i].werr || t[i].rerr) {
                bad++;
                printf("  device %d task %d: Open to write %ld, to read %ld\n", d, i, (long)t[i].werr, (long)t[i].rerr);
            }
        }
        printf("device %d: %d handlers for %d tasks, %d without one, %d with a failed Open()\n", d, ports, tasks, none, bad);
        several += ports != 1; failed += bad;
        if (done < tasks) {
            for (i = 0; i < tasks; i++) printf("  task %d is at step %d, its port %p %s\n", i, t[i].step, t[i].port,
                t[i].port && !IsListEmpty(&t[i].port->mp_MsgList) ? "HOLDS A PACKET NOBODY TAKES" : "is empty");
            printf("devrace: STUCK at device %d\n", d); fflush(stdout);
            Wait(0);    /* the tasks still run this program's code */
        }
        fflush(stdout);
    }
    printf("devrace: %d of %d devices without exactly one handler, %d tasks with a failed Open()\n", several, devices, failed);
    return several || failed ? 5 : 0;
}
