/* Original project material, MIT licence. When a task ends: when is it told, when has it stopped, when is its memory gone? For AROS as it is. usage: stops ROUNDS
 * A task on one CPU counts without pause, in its own code. The records of the tasks are ours and are not freed by exec, so that they can be looked at afterwards; its stack is in tc_MemEntry, as usual.
 *   other   another task, on another CPU, removes it. A hook of task.resource (TNA_REMOVED) looks whether it still counts after the end has been told, and whether after RemTask() has come back
 *   same    control: both on one CPU. It can not count while the other one works
 *   self    it ends by itself. A third task on another CPU sees the news of the hook, and measures until the record says that no CPU uses it any more (TS_INVALID); and whether it still counted
 * stops ROUNDS c: only "other", with three more busy tasks of the same priority on every CPU but the first, so that the CPU often changes tasks while one is removed; RemTask() falls at any moment of their turns.  stops ROUNDS o: only "other", without them
 * For each: rounds, how often, longest and mean time in ticks of the CPU's clock. A round counts only if the task was seen on the CPU that it was meant for */
#include "probe.h"
#include <utility/hooks.h>
#include <proto/task.h>
#include <resources/task.h>
#include <proto/kernel.h>
APTR KernelBase, TaskResBase;
#define STACK 32768
static struct Task victim, actor; static struct MemList *mem; static UBYTE actorstack[STACK] __attribute__((aligned(16)));
static volatile IPTR count, told_at, stopped_at; static volatile ULONG told_count, later_count, after_count, end_count; static volatile int anytime, mode, go, finish, done, vcpu, acpu, hooked, state_told, state_after;
static inline IPTR now(void)
{
#if defined(__aarch64__)
    IPTR v; __asm volatile("isb\n mrs %0, cntvct_el0" : "=r"(v)); return v;
#else
    ULONG a, d; __asm volatile("rdtsc" : "=a"(a), "=d"(d)); return ((IPTR)d << 32) | a;
#endif
}
static void *on(int n) { void *m = KrnAllocCPUMask(); if (m) KrnGetCPUMask(n, m); return m; }
static void counts(struct ExecBase *S) { vcpu = KrnGetCPUNumber(); while (!finish) __atomic_add_fetch(&count, 1, __ATOMIC_SEQ_CST); }
AROS_UFH3S(IPTR, hears, AROS_UFHA(struct Hook *, hook, A0), AROS_UFHA(struct Task *, task, A2), AROS_UFHA(struct TaskNotifyMsg *, msg, A1))
{
    AROS_USERFUNC_INIT
    if (task == &victim && msg->tnm_Action == TNA_REMOVED) {
        int k; hooked++; told_count = count; state_told = victim.tc_State; __atomic_store_n(&told_at, now(), __ATOMIC_SEQ_CST);
        if (anytime) { IPTR t = now(), w = (t >> 4) * 2654435761u & 0x7FFFFFF; while (now() - t < w); later_count = count; }
        else if (mode != 2) { for (k = 0; k < 3000000 && count < told_count + 1000; k++); later_count = count; }
    }
    return 0;
    AROS_USERFUNC_EXIT
}
static struct Task busy[9]; static UBYTE busystack[9][8192] __attribute__((aligned(16))); static void works(struct ExecBase *S) { for (;;) __asm volatile(""); }
static void acts(struct ExecBase *S)
{
    IPTR c; int k; acpu = KrnGetCPUNumber();
    if (mode == 2) {        /* looks on */
        while (!told_at); while (__atomic_load_n(&victim.tc_State, __ATOMIC_ACQUIRE) != TS_INVALID); stopped_at = now(); after_count = count; for (k = 0; k < 300000; k++) __asm volatile(""); end_count = count;
    } else { RemTask(&victim); stopped_at = now(); state_after = victim.tc_State; after_count = count; for (k = 0; k < 3000000; k++) __asm volatile(""); end_count = count; }
    done = 1; Wait(0);
}
static int make(struct Task *t, const char *name, void *lower, void (*pc)(struct ExecBase *), int cpu, int pri, int frees)
{
    int i; for (i = 0; i < sizeof *t; i++) ((UBYTE *)t)[i] = 0; t->tc_Node.ln_Type = NT_TASK; t->tc_Node.ln_Name = (char *)name; t->tc_Node.ln_Pri = pri; t->tc_SPLower = lower; t->tc_SPUpper = (UBYTE *)lower + (pc == works ? 8192 : STACK); t->tc_SPReg = t->tc_SPUpper; NEWLIST(&t->tc_MemEntry); if (frees) AddHead(&t->tc_MemEntry, &mem->ml_Node);
    { struct TagItem tags[] = { { TASKTAG_AFFINITY, (IPTR)on(cpu) }, { TASKTAG_ARG1, (IPTR)SysBase }, { TAG_DONE, 0 } }; return NewAddTask(t, pc, NULL, tags) != NULL; }
}
static LONG run(char *args, ULONG length)
{
    static struct Hook hook; int rounds = 0, i, m, n; while (*args >= '0' && *args <= '9') rounds = rounds * 10 + *args++ - '0'; if (!rounds) rounds = 20;
    KernelBase = OpenResource("kernel.resource"); TaskResBase = OpenResource("task.resource"); n = KrnGetCPUCount(); say(S("%id CPUs\n"), (IPTR)n); if (n < 2) return 5;
    while (*args == ' ') args++; int only = *args == 'c' || *args == 'o'; if (*args == 'c') anytime = 1; if (*args == 'c') for (i = 0; i < 9 && i < 3 * (n - 1); i++) make(&busy[i], "busy", busystack[i], works, 1 + i / 3, 0, 0);
    hook.h_Entry = (HOOKFUNC)hears; AddTaskNotifyHook(&hook);
    for (m = 0; m < (only ? 1 : 3); m++) {
        int valid = 0, still = 0, after = 0, notyet = 0, st = 0, sa = 0, t; IPTR longest = 0, sum = 0, most = 0; mode = m;
        for (i = 0; i < rounds; i++) {
            int a = 1 + i % (n - 1), b = m == 1 ? a : 1 + (i + 1) % (n - 1); if (n == 2) { a = 1; b = m == 1 ? 1 : 0; }
            if (!(mem = AllocMem(sizeof *mem, MEMF_CLEAR)) || !(mem->ml_ME[0].me_Addr = AllocMem(STACK, MEMF_CLEAR))) return 20; mem->ml_NumEntries = 1; mem->ml_ME[0].me_Length = STACK;
            count = told_at = stopped_at = 0; finish = done = hooked = 0; vcpu = acpu = -1; told_count = later_count = after_count = end_count = 0;
            if (!make(&victim, "victim", mem->ml_ME[0].me_Addr, counts, a, 0, 1)) return 20; for (t = 0; t < 100 && count < 1000; t++) Delay(1);
            if (!make(&actor, "actor", actorstack, acts, b, 1, 0)) return 20; if (m == 2) { for (t = 0; t < 100 && acpu < 0; t++) Delay(1); finish = 1; }
            for (t = 0; t < 300 && !done; t++) Delay(1); if (!done) { IPTR c = count; Delay(5); say(S("NOT mode %id round %id: no end. Meant for %id %id, seen on %id %id; victim state %id, counts %s; actor state %id; hook %id; Forbid %id\n"), (IPTR)m, (IPTR)i, (IPTR)a, (IPTR)b, (IPTR)vcpu, (IPTR)acpu, (IPTR)victim.tc_State, S(count != c ? "on" : "no more"), (IPTR)actor.tc_State, (IPTR)hooked, (IPTR)FORBIDS()); for (t = 0; t < 1000 && !done; t++) Delay(1); say(S("   20 s later: %s\n"), S(done ? "done" : "still not")); return 20; }
            Delay(1); RemTask(&actor);
            if (hooked == 1 && vcpu == a && acpu == b) { IPTR d = stopped_at - told_at; valid++; st = state_told; sa = state_after; if (d > longest) longest = d; sum += d; if (m != 2 && later_count > told_count) { still++; if (later_count - told_count > most) most = later_count - told_count; } if (m == 2 && after_count > told_count) still++; if (end_count > after_count) after++; if (m == 2) notyet++; }
        }
        say(S("%s: %id of %id rounds valid; after the news it still ran in its own code: %id; after %s: %id; from the news to that: mean %id, longest %id; state when told %id\n"), S(m == 0 ? "other" : m == 1 ? "same " : "self "), (IPTR)valid, (IPTR)rounds, (IPTR)still, S(m == 2 ? "TS_INVALID" : "RemTask() came back"), (IPTR)after, valid ? sum / valid : 0, longest, (IPTR)st);
    }
    for (i = 0; i < 9; i++) if (busy[i].tc_State != TS_INVALID && busy[i].tc_Node.ln_Name) RemTask(&busy[i]);
    RemTaskNotifyHook(&hook); return 0;
}
