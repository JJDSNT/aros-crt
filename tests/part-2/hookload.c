/* Original project material, MIT licence. Are a hook's code and record good as long as a call may use them? With hears.library, which has a hook.   hookload MODE
 *   u  two processes make and end tasks all the time, so that the hook is called without a pause, and each call waits inside; meanwhile the library is loaded and unloaded 40 times, and all free memory is written over
 *   c  a program forgets the library; the hook hears of the program's end and closes the library itself, which is to be unloaded: from its own hook
 *   k  60 times a bare task is removed by another while it is inside a hook; then the hook is taken out, and its record written over; tasks are made all the while */
#include "probe.h"
#include <proto/task.h>
#include <resources/task.h>
#define TaskResBase (SysBase->lb_TaskResBase)
void *volatile LT_base, *volatile LT_code; void light(void);
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#define What(b, w, v) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, 5), ((int (*)(int, int))(void *)light)(w, v))
#define LIB "hears.library"
static struct Task *me; static volatile int stop, busy, made, inside; static struct Task *volatile victim;
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, LIB); Permit(); return l; }
static void churn(void) { static APTR a[150]; int i, k; for (i = 0; i < 150; i++) if ((a[i] = AllocMem(i % 2 ? 4200 : 24000, MEMF_ANY))) for (k = 0; k < (i % 2 ? 1050 : 6000); k++) ((ULONG *)a[i])[k] = 0xDEADBEEF; for (i = 0; i < 150; i++) if (a[i]) FreeMem(a[i], i % 2 ? 4200 : 24000); }
static void nothing(void) { }
static struct Task *task(void (*f)(void)) { struct TagItem t[] = { { TASKTAG_NAME, (IPTR)"hookload" }, { TASKTAG_PC, (IPTR)f }, { TASKTAG_STACKSIZE, 32768 }, { TAG_DONE, 0 } }; return NewCreateTaskA(t); }
static void maker(void) { while (!stop) { task(nothing); made++; Delay(1); } Forbid(); busy--; }
static void makers(int n) { while (n--) { struct TagItem t[] = { { NP_Entry, (IPTR)maker }, { NP_Name, (IPTR)"maker" }, { NP_StackSize, 65536 }, { TAG_DONE, 0 } }; busy++; if (!CreateNewProc(t)) busy--; } }
static void unload(void) { struct Library *l; Forbid(); l = there(); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); }
static AROS_UFH3(IPTR, holds, AROS_UFHA(struct Hook *, h, A0), AROS_UFHA(struct Task *, t, A2), AROS_UFHA(struct TaskNotifyMsg *, msg, A1))
{ AROS_USERFUNC_INIT if (msg->tnm_Action == TNA_REMOVED && t == victim && FindTask(NULL) == t) { inside = 1; Signal(me, SIGBREAKF_CTRL_E); Wait(0); } return 0; AROS_USERFUNC_EXIT }
static void dies(void) { victim = FindTask(NULL); }
static LONG run(char *args, ULONG length)
{
    struct Library *l; int i, n = 0, still = 0, in = 0; me = FindTask(NULL);
    if (args[0] == 'u')
    {
        makers(2);
        for (i = 0; i < 40; i++) { if (!(l = OpenLibrary(LIB, 0))) { say(S("no library\n")); break; } What(l, 1, 1 + i % 3); Delay(4 + i % 4); n += What(l, 0, 0); in += What(l, 3, 0) != 0; CloseLibrary(l); unload(); if (there()) still++; churn(); }
        say(S("%id loadings, hook called %id times, %id times somebody was in it just before the unloading; still there %id times\n"), i, n, in, still); stop = 1; while (busy) Delay(2); return 0;
    }
    if (args[0] == 'z') { if (!(l = OpenLibrary(LIB, 0))) return 20; What(l, 2, 1); Forbid(); RemLibrary(l); Permit(); return 0; }      /* the program that forgets. It is marked: unload it when it can be */
    if (args[0] == 'c')
    {
        BPTR seg = LoadSeg("C:hookload"); if (!seg) return 20; if (!(l = OpenLibrary(LIB, 0))) { say(S("NO LIBRARY\n")); return 20; } CloseLibrary(l); unload(); say(S("a program forgets the library; the end of the program closes it, from its own hook ...\n")); RunCommand(seg, 65536, "z\n", 2); UnLoadSeg(seg);
        churn(); l = there(); say(S("... and came back; the library is %s, count %id\n"), S(l ? "still there" : "gone"), l ? l->lib_OpenCnt : 0); task(nothing); Delay(5); unload(); churn(); task(nothing); Delay(5);
        say(S("asked again: %s; tasks can still be made\n"), S(there() ? "STILL THERE" : "gone")); return 0;
    }
    makers(1);
    for (i = 0; i < 60; i++)
    {
        struct Hook *h = AllocMem(sizeof *h, MEMF_CLEAR); h->h_Entry = (HOOKFUNC)holds; AddTaskNotifyHook(h); SetSignal(0, SIGBREAKF_CTRL_E); task(dies); Wait(SIGBREAKF_CTRL_E); RemTask(victim); victim = NULL;
        if (!i) say(S("a task was removed inside a hook; the hook is taken out ...\n")); RemTaskNotifyHook(h); if (!i) say(S("... it is\n")); { int k; for (k = 0; k < sizeof *h; k++) ((UBYTE *)h)[k] = 0x99; } FreeMem(h, sizeof *h);
    }
    stop = 1; while (busy) Delay(2); say(S("%id times; %id tasks were made meanwhile\n"), i, made); return 0;
}
