/* Original project material, MIT licence. Four processes, each on a CPU of its own, open, close and unload the same library again and again, as S4 j of loadtest.
 * Needs no owners: the same on an unchanged system. usage: loadmany ROUNDS MODE...   p  plain    x  opening and unloading exclude each other, by a semaphore of this test
 * An opening may not be refused, for the file is there; nothing may crash. */
#include "probe.h"
#include <proto/kernel.h>
#include <exec/semaphores.h>
APTR KernelBase; static struct SignalSemaphore apart; static volatile int left, mode, rounds, refused, stood[4], went[4], cpus_seen; static struct Library *std;
#define ONE "giveone.library"
static void *on(int n) { void *m = KrnAllocCPUMask(); if (m) KrnGetCPUMask(n, m); return m; }
static void unload(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, ONE); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); }
static void loads(void)
{
    int who = FindTask(NULL)->tc_Node.ln_Name[5] - '0', i; struct Library *l;
    __sync_fetch_and_or(&cpus_seen, 1 << KrnGetCPUNumber());
    for (i = 0; i < rounds; i++) {
        stood[who] = i; if (mode == 'x') ObtainSemaphore(&apart); l = OpenLibrary(ONE, 0); if (mode == 'x') ReleaseSemaphore(&apart);
        if (l) CloseLibrary(l); else __sync_fetch_and_add(&refused, 1);
        if (i % 7 == 0) Delay(1);
        if (mode == 'x') ObtainSemaphore(&apart); unload(); if (mode == 'x') ReleaseSemaphore(&apart);
    }
    went[who] = 1; Forbid(); __sync_fetch_and_sub(&left, 1);
}
static LONG run(char *args, ULONG length)
{
    static const char *const name[4] = { "load 0", "load 1", "load 2", "load 3" }; int i, cpus; KernelBase = OpenResource("kernel.resource"); cpus = KrnGetCPUCount(); InitSemaphore(&apart); std = OpenLibrary("stdc.library", 0);
    while (*args >= '0' && *args <= '9') rounds = rounds * 10 + *args++ - '0'; while (*args == ' ') args++;
    for (; *args > ' '; args++) {
        char m[2] = { *args, 0 }; mode = *args; refused = cpus_seen = 0; left = 4;
        for (i = 0; i < 4; i++) CreateNewProcTags(NP_Entry, (IPTR)loads, NP_Name, (IPTR)name[i], NP_StackSize, 65536, cpus < 4 ? TAG_IGNORE : NP_Affinity, cpus < 4 ? 0 : (IPTR)on(i), TAG_DONE);
        for (i = 0; i < 3000 && left; i++) Delay(1);
        say(S("%s: %id CPUs, used (bits) %id; %s; openings refused %id of %id; rounds reached %id %id %id %id\n"), S(m), (IPTR)cpus, (IPTR)cpus_seen, S(left ? "NOT ALL CAME BACK" : "all came back"), (IPTR)refused, (IPTR)(4 * rounds), (IPTR)stood[0], (IPTR)stood[1], (IPTR)stood[2], (IPTR)stood[3]);
        if (left) return 20;
    }
    Delay(20); unload(); CloseLibrary(std); return 0;
}
