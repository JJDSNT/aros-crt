/* What a task storage slot number that was given back leaves behind.
 *
 *   slotprobe contract            a new slot number reads an old value, in the
 *                                 task that frees it and in another one
 *   slotprobe victim LIBRARY [clean]
 *                                 another task keeps an integer in a slot whose
 *                                 number the freshly loaded LIBRARY then gets;
 *                                 the task opens and closes the library.
 *                                 "clean": it clears the slot first (control)
 *                                 "new": WRONG CASE that does not rest on the
 *                                 defect: it stores the integer once the library
 *                                 is loaded, under the numbers now in use
 *   slotprobe pthread [clean]     the same with keyprobe.library (libpthread)
 *   slotprobe cross LIBRARY       nothing artificial: a task asks for its
 *                                 pthread_self() in keyprobe.library, which is
 *                                 expunged; LIBRARY is loaded and the same task
 *                                 opens it. The value is libpthread's own; only
 *                                 which number LIBRARY gets is arranged: its
 *                                 first new one, or with "1" its second; "clean":
 *                                 the task clears its slot first (control)
 *   slotprobe highest             the highest slot number in use
 *   slotprobe closed [own]        a task opens posixc.library, another one closes
 *                                 that base and reuses its memory, and the task
 *                                 opens the library again; "own": the task
 *                                 closes the base itself (control)
 *   slotprobe numbers LIBRARY N   slot numbers used up by N loads and expunges
 *
 * "victim", "pthread", "cross" and "closed" can crash the guest: one per run. */
#include <dos/dostags.h>
#include <exec/memory.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <proto/keyprobe.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../pthread-keys/anycpu.h"

#define LEFTOVER 0x7e4      /* what libpthread leaves: an identifier */
#define SLOTS 4
APTR TaskResBase;
struct Library *KeyProbeBase;
static struct Task *parent;
static LONG slots[SLOTS];
/* The place in a task's array. In a system that counts the uses of a place in
   the upper half of its number (docs/slots-repair.md) the numbers differ, and the
   place is what is used again. Elsewhere it is the number itself. */
#define PLACE(n) ((n) & 0xffff)
static const char *library;
static int clean, use_keys, under_new;
static LONG step;           /* from a number to the next use of its place: 0 where numbers are not counted */
static IPTR seen;

static struct Task *child(void (*entry)(void))
{
    return (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)entry, NP_Name, (IPTR)"slotprobe survivor", NP_StackSize, 65536, TAG_DONE);
}
static void done(void) { Forbid(); Signal(parent, SIGBREAKF_CTRL_E); }

static void other(void)
{
    SetTaskStorageSlot(slots[0], 0x4321);
    Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F);
    seen = GetTaskStorageSlot(slots[0]);
    done();
}
static void contract(void)
{
    LONG old;
    struct Task *t;
    slots[0] = AllocTaskStorageSlot();
    SetTaskStorageSlot(slots[0], 0x1234);
    t = child(other); Wait(SIGBREAKF_CTRL_E);
    old = slots[0];
    FreeTaskStorageSlot(old);
    slots[0] = AllocTaskStorageSlot();
    Signal(t, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E);
    printf("contract: number %ld given back, new number %ld; it reads 0x%lx here and 0x%lx in another task\n",
        (long)old, (long)slots[0], (unsigned long)GetTaskStorageSlot(slots[0]), (unsigned long)seen);
    SetTaskStorageSlot(slots[0], 0); FreeTaskStorageSlot(slots[0]);
}

/* A copy that NewStackSwap() keeps: the number is given back and handed out inside.
   "wrong": the value is stored under the new number too, which has to be seen. */
static LONG in_new; static int wrong_;
static IPTR inside(void)
{
    FreeTaskStorageSlot(slots[0]); in_new = AllocTaskStorageSlot();
    return 0;
}
static void saved(void)
{
    struct StackSwapStruct sss; struct StackSwapArgs args; UBYTE *st = AllocVec(32768, MEMF_ANY);
    memset(&args, 0, sizeof(args)); sss.stk_Lower = st; sss.stk_Upper = st + 32768; sss.stk_Pointer = sss.stk_Upper;
    slots[0] = AllocTaskStorageSlot(); SetTaskStorageSlot(slots[0], 0x1234);
    NewStackSwap(&sss, (LONG_FUNC)inside, &args);
    if (wrong_) SetTaskStorageSlot(in_new, 0x1234);
    printf("saved: same place %d; the new number reads 0x%lx\n", PLACE(in_new) == PLACE(slots[0]), (unsigned long)GetTaskStorageSlot(in_new));
    SetTaskStorageSlot(in_new, 0); FreeTaskStorageSlot(in_new); FreeVec(st);
}

#ifdef FLUSH_BY_NAME      /* the qualification: see cases/t22.c */
static void flush_one(const char *name)
{
    struct Library *l;
    Forbid(); l = (struct Library *)FindName(&SysBase->LibList, name); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit();
}
static void flush(void) { flush_one(library); flush_one("keyprobe.library"); }
#else
static void flush(void) { FreeVec(AllocVec(~0UL >> 2, MEMF_ANY)); }
#endif
static int present(const char *name)
{
    int p;
    Forbid(); p = FindName(&SysBase->LibList, name) != NULL; Permit();
    return p;
}
/* Not the task that loaded the library: that one is libpthread's initial thread */
static void first_user(void) { KeySet((APTR)1); done(); }
static void survivor(void)
{
    struct Library *b;
    int i;
    for (i = 0; i < SLOTS; i++) SetTaskStorageSlot(slots[i], LEFTOVER);
    if (clean) for (i = 0; i < SLOTS; i++) SetTaskStorageSlot(slots[i], 0);
    Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F);
    if (under_new) for (i = 0; i < SLOTS; i++) SetTaskStorageSlot(slots[i] + step, LEFTOVER);
    b = OpenLibrary(library, 0);
    if (b && use_keys) seen = (IPTR)KeyGet();
    if (b) CloseLibrary(b);
    done();
}
static void find_step(void)
{
    LONG a = AllocTaskStorageSlot(), b;
    FreeTaskStorageSlot(a); b = AllocTaskStorageSlot(); step = b - a; FreeTaskStorageSlot(b);
}
static void victim(void)
{
    struct Library *b;
    struct Task *t;
    int i;
    /* load once, so that what the library itself needs is in memory */
    if (!(b = OpenLibrary(library, 0))) { printf("no %s\n", library); return; }
    CloseLibrary(b); flush();
    if (present(library)) { printf("%s was not expunged: case not reached\n", library); return; }
    find_step();
    for (i = 0; i < SLOTS; i++) slots[i] = AllocTaskStorageSlot();
    t = child(survivor); Wait(SIGBREAKF_CTRL_E);
    for (i = 0; i < SLOTS; i++) FreeTaskStorageSlot(slots[i]);
    KeyProbeBase = b = OpenLibrary(library, 0);
    if (use_keys) { child(first_user); Wait(SIGBREAKF_CTRL_E); }
    printf("%s loaded; the other task (%s) opens it\n", library, under_new ? "integers under the new numbers" : clean ? "slots cleared" : "leftovers in its slots"); fflush(stdout);
    Signal(t, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E);
    if (use_keys) printf("its key reads 0x%lx\n", (unsigned long)seen);
    printf("survived\n");
    CloseLibrary(b);
}

static LONG found;
static int cross_clean;
static void self_then_open(void)
{
    struct Library *b = OpenLibrary("keyprobe.library", 0);
    seen = (IPTR)KeySelf();
    CloseLibrary(b);
    for (found = 1; PLACE(found) < 64 && GetTaskStorageSlot(found) != seen; found++)
        if (PLACE(found) == 63 && found < 0x400000) found += 0x10000 - 63;
    if (cross_clean && PLACE(found) < 64) SetTaskStorageSlot(found, 0);
    Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F);
    if ((b = OpenLibrary(library, 0))) CloseLibrary(b);
    done();
}
static void cross(int second)
{
    LONG n, spare;
    int i;
    struct Library *b;
    struct Task *t;
    if (!(b = OpenLibrary(library, 0))) { printf("no %s\n", library); return; }
    CloseLibrary(b);
    KeyProbeBase = OpenLibrary("keyprobe.library", 0);
    t = child(self_then_open); Wait(SIGBREAKF_CTRL_E);
    CloseLibrary(KeyProbeBase); flush();
    if (present(library) || present("keyprobe.library")) { printf("not expunged: case not reached\n"); return; }
    if (PLACE(found) == 64 || !seen) { printf("no slot of the task holds the identifier: case not reached\n"); return; }
    n = AllocTaskStorageSlot(); spare = PLACE(n) == PLACE(found) ? AllocTaskStorageSlot() : n;
    for (i = 0; i < 64 && PLACE(n) != PLACE(found); i++) n = AllocTaskStorageSlot();
    if (PLACE(n) != PLACE(found)) { printf("slot %ld was not given back\n", (long)found); return; }
    /* handed out last-freed first */
    FreeTaskStorageSlot(n);
    if (second) FreeTaskStorageSlot(spare);
    b = OpenLibrary(library, 0);
    printf("pthread_self() was 0x%lx, in slot %ld; keyprobe.library is gone, %s loaded; the task opens it\n", (unsigned long)seen, (long)found, library); fflush(stdout);
    Signal(t, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E);
    printf("survived\n");
    CloseLibrary(b);
}

static LONG highest(void)
{
    LONG s[24], last = 0;
    int k;
    for (k = 0; k < 24; k++) if ((s[k] = AllocTaskStorageSlot()) && PLACE(s[k]) > last) last = PLACE(s[k]);
    while (k--) FreeTaskStorageSlot(s[k]);
    return last;
}
static void numbers(int n)
{
    struct Library *b;
    LONG first = 0;
    int i, stuck = 0;
    for (i = -2; i < n; i++) {
        if (!i) first = highest();
        if (!(b = OpenLibrary(library, 0))) { printf("no %s\n", library); return; }
        CloseLibrary(b); flush(); stuck += present(library);
    }
    printf("numbers: %s, %d loads, not expunged %d, slot numbers used up %ld (highest %ld)\n", library, n, stuck, (long)(highest() - first), (long)highest());
}

/* closed */
static struct Library *volatile opened;
static void opener(void)
{
    opened = OpenLibrary("posixc.library", 0);
    if (clean) CloseLibrary(opened);
    Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F);
    opened = OpenLibrary("posixc.library", 0);
    if (opened) CloseLibrary(opened);
    done();
}
static void closed(void)
{
    struct Task *t = child(opener);
    ULONG size;
    Wait(SIGBREAKF_CTRL_E);
    if (!opened) { printf("no library\n"); return; }
    if (!clean) CloseLibrary(opened);
    /* Other owners take the memory; it is never given back */
    for (size = 64; size <= 8192; size += 32) {
        int i;
        for (i = 0; i < 4; i++) { APTR m = AllocMem(size, MEMF_ANY); if (m) memset(m, 0x58, size); }
    }
    printf("closed by %s; the task opens it again\n", clean ? "its opener" : "another task"); fflush(stdout);
    Delay(25);
    Signal(t, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E);
    printf("survived, second open %s\n", opened ? "ok" : "failed");
}

int main(int argc, char **argv)
{
    parent = FindTask(NULL);
    run_on_any_cpu();
    TaskResBase = OpenResource("task.resource");
    if (argc < 2) return 20;
    if (!strcmp(argv[1], "contract")) contract();
    else if (!strcmp(argv[1], "saved")) { wrong_ = argc > 2; saved(); }
    else if (!strcmp(argv[1], "cross") && argc > 2) { library = argv[2]; cross_clean = argc > 3 && !strcmp(argv[argc - 1], "clean"); cross(argc > 3 ? atoi(argv[3]) : 0); }
    else if (!strcmp(argv[1], "closed")) { clean = argc > 2; closed(); }
    else if (!strcmp(argv[1], "highest")) printf("highest slot number: %ld\n", (long)highest());
    else if (!strcmp(argv[1], "victim") && argc > 2) { library = argv[2]; under_new = argc > 3 && !strcmp(argv[3], "new"); clean = argc > 3 && !under_new; victim(); }
    else if (!strcmp(argv[1], "pthread")) { library = "keyprobe.library"; use_keys = 1; clean = argc > 2; victim(); }
    else if (!strcmp(argv[1], "numbers") && argc > 3) { library = argv[2]; numbers(atoi(argv[3])); }
    return 0;
}
