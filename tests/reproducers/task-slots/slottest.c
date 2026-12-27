/* Original project material, MIT licence. task.resource's storage slots by themselves: what
 * the documentation promises, and what must hold when numbers are used again.
 *   slottest         every line "ok NAME" or "NOT NAME"; the last one counts
 *   slottest wrong   WRONG CASE: before each reading of a new number a value is stored under it */
#include <dos/dostags.h>
#include <exec/memory.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <stdio.h>
#include <string.h>
APTR TaskResBase;
#define PLACE(n) ((n) & 0xffff)
static struct Task *parent; static int wrong, bad, all, holds; static LONG a, b, c, kept[24]; static IPTR r1, r2, r3; static BOOL old_set;
static void check(const char *name, int ok) { all++; bad += !ok; printf("%s %s\n", ok ? "ok" : "NOT", name); fflush(stdout); }
static LONG again(LONG n) { FreeTaskStorageSlot(n); return AllocTaskStorageSlot(); }
static IPTR fresh(LONG n) { if (wrong) SetTaskStorageSlot(n, 0x666); return GetTaskStorageSlot(n); }
static void run(void (*f)(void)) { CreateNewProcTags(NP_Entry, (IPTR)f, NP_Name, (IPTR)"slottest child", NP_StackSize, 65536, TAG_DONE); }
static void tell(void) { Signal(parent, SIGBREAKF_CTRL_E); }
static struct Task *other;
static void lives(void) { other = FindTask(NULL); SetTaskStorageSlot(a, 0x222); tell(); Wait(SIGBREAKF_CTRL_F); r1 = fresh(b); Forbid(); tell(); }
static void born(void) { r1 = GetTaskStorageSlot(b); r2 = GetParentTaskStorageSlot(b); r3 = GetParentTaskStorageSlot(a); Forbid(); tell(); }
static IPTR inside(void)
{
    r1 = GetTaskStorageSlot(a);             /* what the caller had */
    SetTaskStorageSlot(a, 0x999);           /* is put back afterwards */
    c = again(b); return 0;                 /* b is given back and handed out in here */
}
int main(int argc, char **argv)
{
    struct StackSwapStruct sss; struct StackSwapArgs args; UBYTE *st = AllocVec(65536, MEMF_ANY); int i, n, twice = 0, changed = 0; LONG old, first; ULONG before;
    TaskResBase = OpenResource("task.resource"); parent = FindTask(NULL); wrong = argc > 1;
    a = AllocTaskStorageSlot();
    check("a number never used reads NULL", !fresh(a));
    check("a value comes back", SetTaskStorageSlot(a, 0x111) && GetTaskStorageSlot(a) == 0x111);
    run(lives); Wait(SIGBREAKF_CTRL_E);
    check("another task's value does not change mine", GetTaskStorageSlot(a) == 0x111);
    b = again(a); check("(the place is used again)", PLACE(b) == PLACE(a));
    check("a new number reads NULL here", !fresh(b));
    Signal(other, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E); check("a new number reads NULL in a task that lives on", !r1);
    SetTaskStorageSlot(b, 0x333);
    if (a != b) {
        old_set = SetTaskStorageSlot(a, 0x444);
        check("an old number does not replace a newer value", !old_set && GetTaskStorageSlot(b) == 0x333);
        check("an old number reads NULL", !GetTaskStorageSlot(a));
    }
    run(born); Wait(SIGBREAKF_CTRL_E);
    check("a new task reads NULL, and its parent's value", !r1 && r2 == 0x333); if (a != b) check("a parent's old number reads NULL", !r3);
    /* a longer array keeps what was there */
    for (i = 0; i < 24; i++) { kept[i] = AllocTaskStorageSlot(); SetTaskStorageSlot(kept[i], 0x1000 + i); }
    for (i = n = 0; i < 24; i++) n += GetTaskStorageSlot(kept[i]) == 0x1000 + i;
    check("values survive a longer array", n == 24 && GetTaskStorageSlot(b) == 0x333);
    for (i = 24; i--;) FreeTaskStorageSlot(kept[i]);
    check("invalid numbers: refused, read NULL", !SetTaskStorageSlot(0, 1) && !SetTaskStorageSlot(-1, 1) && !GetTaskStorageSlot(-1) && GetTaskStorageSlot(b) == 0x333);
    /* the copy that NewStackSwap() keeps */
    a = AllocTaskStorageSlot(); SetTaskStorageSlot(a, 0x555); SetTaskStorageSlot(b, 0x333);
    memset(&args, 0, sizeof(args)); sss.stk_Lower = st; sss.stk_Upper = st + 65536; sss.stk_Pointer = sss.stk_Upper;
    NewStackSwap(&sss, (LONG_FUNC)inside, &args);
    check("a nested run sees the value, and its change is undone", r1 == 0x555 && GetTaskStorageSlot(a) == 0x555);
    check("a number handed out inside reads NULL afterwards", PLACE(c) == PLACE(b) && !fresh(c));
    /* one place, given back until its uses are counted out */
    first = old = AllocTaskStorageSlot(); before = AvailMem(MEMF_ANY);
    for (n = 0; n < 40000; n++) {
        LONG x; SetTaskStorageSlot(old, 0x777); x = again(old);
        if (x == old) twice++;
        if (PLACE(x) != PLACE(first)) { changed++; first = x; }
        holds += fresh(x) != 0; if (x < 1) break; old = x;
    }
    before -= AvailMem(MEMF_ANY);
    printf("record 40000 uses: the same number %d times, another place %d time(s), read an old value %d times, bytes %ld\n", twice, changed, holds, (long)before);
    check("no number twice in 40000 uses", !twice && n == 40000); check("none of them reads an old value", !holds);
    FreeTaskStorageSlot(old); FreeTaskStorageSlot(a); FreeTaskStorageSlot(c); FreeVec(st);
    printf("%d of %d\n", all - bad, all); return 0;
}
