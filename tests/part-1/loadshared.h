/* What loadtest and its libraries share: a named semaphore. MIT licence. */
#include <exec/semaphores.h>
#include <resources/task.h>
#define SHARED "loadtest.shared"
struct lib_seen { APTR owner; struct Task *task; int kind_new, end, expunged_at, end_at, broken; ULONG how; BOOL entered; BPTR seg; int asked, loading; ULONG *canary; };
struct load_shared { struct SignalSemaphore sem; volatile int go;        /* a set-up that was stopped may go on. Not a signal alone: on m68k it runs in lddemon, whose port uses Ctrl-F, so every request for a library would let it go */
    struct lib_seen lib[10]; int count; void *parent; int inits, ends; void (*during)(int kind); void (*opening)(int kind); int refuse, denied; };   /* refuse: 1 + the kind whose set-up fails after during(); denied: OUTER did not get PLAIN */   /* during: called while a module is set up */
/* number of a library in lib[], and what it does while it is set up */
#define PLAIN   0       /* enters a function of its own */
#define OUTER   1       /* the same, and opens PLAIN */
#define FAILS   2       /* enters, and then refuses */
#define EMPTY   3       /* enters nothing */
#define ROM     4       /* like PLAIN; loadtest makes it a resident without segments */
#define SLOW    5       /* waits after it has become visible; refuses to go meanwhile, but counts who asks */
#define DEV     6       /* like PLAIN, a device */
#define RES     7       /* like PLAIN, a resource */
#define HOLDS   9       /* has a device in its own code, made with MakeLibrary(), as USB classes do; removes it and is unloaded next */
#define HELD    "held.device"
#define LEAVES  8       /* enters, begins a context that it does not end, and refuses */
