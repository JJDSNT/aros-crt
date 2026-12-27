/* What loadtest and its libraries share: a named semaphore. MIT licence. */
#include <exec/semaphores.h>
#include <resources/task.h>
#define SHARED "loadtest.shared"
struct lib_seen { APTR owner; struct Task *task; int kind_new, end, expunged_at, end_at, broken; ULONG how; BOOL entered; BPTR seg; int asked, loading; ULONG *canary; };
struct load_shared { struct SignalSemaphore sem; struct lib_seen lib[6]; int count; void *parent; };
/* number of a library in lib[], and what it does while it is set up */
#define PLAIN   0       /* enters a function of its own */
#define OUTER   1       /* the same, and opens PLAIN */
#define FAILS   2       /* enters, and then refuses */
#define EMPTY   3       /* enters nothing */
#define ROM     4       /* like PLAIN; loadtest makes it a resident without segments */
#define SLOW    5       /* waits after it has become visible; refuses to go meanwhile, but counts who asks */
