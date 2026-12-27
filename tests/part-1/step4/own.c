/* A library with a base for each task, that starts threads (docs/design-part-1.md, step 4). MIT licence. */
#include <pthread.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
#include <string.h>
#ifndef NOZ
#include <zlib.h>
#endif
extern APTR TaskResBase;
struct Library *Z1Base;         /* opened later, in the call of a client: S2 */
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
int OLazy(void) { if (!Z1Base) Z1Base = OpenLibrary("z1.library", 0); return Z1Base != NULL; }
#ifdef NOZ      /* a target without z1.library */
int OUse(void) { return -1; }
#else
/* through the base that OLazy() left: memory, then a file by way of the posixc below z1 */
int OUse(void)
{
    static char b[2000], c[3000], d[2000]; uLongf n = sizeof(c), m = sizeof(d); gzFile f; int i, ok;
    if (!Z1Base) return 0;
    for (i = 0; i < 2000; i++) b[i] = i / 3;
    ok = compress((Bytef *)c, &n, (Bytef *)b, 2000) == Z_OK && uncompress((Bytef *)d, &m, (Bytef *)c, n) == Z_OK && m == 2000 && !memcmp(b, d, 2000);
    memset(d, 0, 2000); if ((f = gzopen("SYS:out/lazy.gz", "wb"))) { gzwrite(f, b, 2000); gzclose(f); } if ((f = gzopen("SYS:out/lazy.gz", "rb"))) { gzread(f, d, 2000); gzclose(f); }
    return ok + 2 * !memcmp(b, d, 2000);
}
#endif
static int Leaves(struct Library *base) { if (Z1Base) CloseLibrary(Z1Base); Z1Base = NULL; return TRUE; }
ADD2EXPUNGELIB(Leaves, 0)
