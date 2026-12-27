/* A library with a base for each task, that starts threads (docs/design-part-1.md, step 4). MIT licence. */
#include <pthread.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
extern APTR TaskResBase;
static int made, live; static void *owner; static void *volatile in_thread; static volatile int ran;
static void *whose(void) { struct TaskContext *c = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(FALSE) : NULL; return c ? c->tcx_Owner : NULL; }
static int Loaded(struct Library *base) { if (!TaskResBase) TaskResBase = OpenResource("task.resource"); owner = whose(); return TRUE; }
static int Opened(struct Library *base) { made++; live++; return TRUE; }
static int Closed(struct Library *base) { live--; return TRUE; }
ADD2INITLIB(Loaded, 0)
ADD2OPENLIB(Opened, 0)
ADD2CLOSELIB(Closed, 0)
void *__aros_getoffsettable(void);
void *OBase(void) { return __aros_getoffsettable(); }
int OMade(void) { return made; }
int OLive(void) { return live; }
void *OOwner(void) { return owner; }
static void *work(void *a) { in_thread = whose(); ran = 1; return NULL; }
int OThread(void **seen) { pthread_t t; ran = 0; if (pthread_create(&t, NULL, work, NULL)) return 0; pthread_join(t, NULL); *seen = in_thread; return ran; }
