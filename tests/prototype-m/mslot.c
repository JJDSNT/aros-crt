/* Original project material, MIT licence. A value left in ONE slot whose number
 * mown.library (form "each") then gets. docs/slots-and-m.md, P1 to P5 and P8.
 *   mslot POSITION int|zero|clean    0: the first number the library asks for, ...
 *   mslot POSITION new              WRONG CASE: the integer under the number the library now has
 *   mslot numbers */
#define FLUSH_BY_NAME
#define main slotprobe_main
#include "../reproducers/task-slots/slotprobe.c"
#undef main
#include <proto/mown.h>
struct Library *MOwnBase;
static int position; static char what;
static UBYTE zeros[4096];
static IPTR before, after;
static void holds(void)
{
    LONG n = slots[SLOTS - 1 - position];       /* handed out last-freed first */
    SetTaskStorageSlot(n, what == 'i' ? LEFTOVER : what == 'z' ? (IPTR)zeros : 0);
    Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F);
    if (what == 'n') { n += step; SetTaskStorageSlot(n, LEFTOVER); }
    before = GetTaskStorageSlot(n);
    if ((MOwnBase = OpenLibrary(library, 0))) { seen = MErrno() == -1; CloseLibrary(MOwnBase); }
    after = GetTaskStorageSlot(n);
    done();
}
int main(int argc, char **argv)
{
    struct Library *b; struct Task *t; int i;
    TaskResBase = OpenResource("task.resource");     parent = FindTask(NULL); library = "mown.library";
    if (argc < 2) return 20;
    if (!strcmp(argv[1], "numbers")) { numbers(20); return 0; }
    position = atoi(argv[1]); what = argv[2][0];
    if (!(b = OpenLibrary(library, 0))) return 20;
    CloseLibrary(b); flush();
    if (present(library)) { printf("not unloaded\n"); return 10; }
    find_step();
    for (i = 0; i < SLOTS; i++) slots[i] = AllocTaskStorageSlot();
    t = child(holds); Wait(SIGBREAKF_CTRL_E);
    for (i = 0; i < SLOTS; i++) FreeTaskStorageSlot(slots[i]);
    b = OpenLibrary(library, 0);
    Signal(t, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E);
    printf("position %d %s: slot %lx then %lx, call as expected %d, survived\n", position, argv[2], (unsigned long)before, (unsigned long)after, (int)seen);
    CloseLibrary(b);
    return 0;
}
