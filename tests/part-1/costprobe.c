/* What the start and end of an owner consist of, in one guest, the parts by turns, so that neither the
 * load of the machine nor another kernel decides. MIT licence.   usage: costprobe */
#include <exec/memory.h>
#include <exec/execbase.h>
#include <utility/hooks.h>
#include <resources/task.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <proto/timer.h>
#include <devices/timer.h>
#include <stdio.h>
#include <string.h>
#if defined(__mc68000__) || defined(__aarch64__)     /* both only emulated here */
#define N 200
#define ROUNDS 25
#else
#define N 20000
#define ROUNDS 25
#endif
APTR TaskResBase; struct Device *TimerBase; static struct OwnerClient c;
static void none(struct OwnerClient *a, ULONG p, ULONG h) { }
static double now(void) { struct timeval t; GetSysTime(&t); return t.tv_secs * 1e6 + t.tv_micro; }
int main(void)
{
    static const char *name[] = { "empty loop", "Forbid(), Permit()", "AllocMem(), FreeMem() of 64, cleared", "the same twice: record and context", "FindTask()", "begin and end of an owner", "the same with one client", "begin and end of a second context, same owner", "a program without a C library" };
    static double sum[9], best[9]; double t; int r, k, i; struct timerequest io; BPTR raw = LoadSeg("C:runraw"); struct TaskContext *x; APTR m, n;
    TaskResBase = OpenResource("task.resource"); memset(&io, 0, sizeof(io)); OpenDevice("timer.device", UNIT_VBLANK, (struct IORequest *)&io, 0); TimerBase = io.tr_node.io_Device;
    int owners = TASKRES_HASOWNERS(TaskResBase);     /* a control has none: only the other parts */
    if (!raw || !TimerBase) return 20;
    c.oc_Function = none;
    for (r = 0; r < ROUNDS; r++) for (k = 0; k < 9; k++) {
        if (!owners && k >= 5 && k <= 7) continue;
        t = now();
        switch (k) {
        case 0: for (i = 0; i < N; i++) asm volatile (""); break;
        case 1: for (i = 0; i < N; i++) { Forbid(); Permit(); } break;
        case 2: for (i = 0; i < N; i++) { m = AllocMem(64, MEMF_PUBLIC | MEMF_CLEAR); FreeMem(m, 64); } break;
        case 3: for (i = 0; i < N; i++) { m = AllocMem(64, MEMF_PUBLIC | MEMF_CLEAR); n = AllocMem(64, MEMF_PUBLIC | MEMF_CLEAR); FreeMem(m, 64); FreeMem(n, 64); } break;
        case 4: for (i = 0; i < N; i++) FindTask(NULL); break;
        case 5: for (i = 0; i < N; i++) EndTaskContext(BeginTaskContext(NULL, TOK_RUN), FALSE); break;
        case 6: for (i = 0; i < N; i++) { x = BeginTaskContext(NULL, TOK_RUN); AddOwnerClient(x->tcx_Owner, &c); EndTaskContext(x, FALSE); } break;
        case 7: x = CurrentTaskContext(TRUE); for (i = 0; i < N; i++) EndTaskContext(BeginTaskContext(x->tcx_Owner, 0), FALSE); break;
        case 8: for (i = 0; i < N / 4; i++) RunCommand(raw, 65536, "\n", 1); break; }
        t = (now() - t) / (k == 8 ? N / 4 : N); sum[k] += t; if (!r || t < best[k]) best[k] = t;
    }
    for (k = 0; k < 9; k++) if (owners || k < 5 || k > 7) printf("%-46s least %8d ns, mean %8d ns\n", name[k], (int)(best[k] * 1000), (int)(sum[k] / ROUNDS * 1000));
    CloseDevice((struct IORequest *)&io); return 0;
}
