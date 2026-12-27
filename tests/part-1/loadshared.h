/* What loadtest and its libraries share: a named semaphore. MIT licence. */
#include <exec/semaphores.h>
#include <resources/task.h>
#define SHARED "loadtest.shared"
struct lib_seen { APTR owner; struct Task *task; int kind_new, end, expunged_at, end_at, broken; ULONG how; BOOL entered; };
struct load_shared { struct SignalSemaphore sem; struct lib_seen lib[4]; int count; };
/* number of a library in lib[], and what it does while it is set up */
#define PLAIN   0       /* enters a function of its own */
#define OUTER   1       /* the same, and opens PLAIN */
#define FAILS   2       /* enters, and then refuses */
#define EMPTY   3       /* enters nothing */
