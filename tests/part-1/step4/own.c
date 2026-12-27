/* A library with a base for each task, that starts threads (docs/design-part-1.md, step 4). MIT licence. */
#include <pthread.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <resources/task.h>
#include <string.h>
#include <errno.h>
#ifndef NOZ
#include <zlib.h>
#endif
extern APTR TaskResBase;
struct Library *Z1Base;         /* opened later, in the call of a client: S2 */
static int made, live; static void *owner; static void *volatile in_thread; static volatile int ran;
static void *whose(void) { struct TaskContext *c = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(FALSE) : NULL; return c ? c->tcx_Owner : NULL; }
static int Loaded(struct Library *base) { if (!TaskResBase) TaskResBase = OpenResource("task.resource"); owner = whose(); errno = 55; return TRUE; }
/* A witness for each base, a client of the run that opened it: it is told when nobody is left who works for that run.
 * A base that is still open then is an orphan. One of a run that goes on, or of its threads, is not. Static: the witness takes no memory. */
#define WITNESSES 256
static struct witness { struct OwnerClient client; void *base; volatile int state; } witness[WITNESSES];      /* 0 free, 1 run is there, 2 run has gone, 3 closed */
static int unseen;
static void Tells(struct OwnerClient *c, ULONG phase, ULONG how)
{
    struct witness *w = (struct witness *)c;
    if (phase == OCP_GONE && w->state == 1) w->state = 2;
    if (phase == OCP_FREE) w->state = 0;
}
static int Opened(struct Library *base)
{
    void *run = whose(); int i; made++; live++;
    Forbid(); for (i = 0; i < WITNESSES && witness[i].state; i++) ; if (i < WITNESSES) witness[i].state = 1; Permit();
    if (i == WITNESSES) { unseen++; return TRUE; }
    memset(&witness[i].client, 0, sizeof(struct OwnerClient)); witness[i].base = base; witness[i].client.oc_Key = witness; witness[i].client.oc_Key2 = &witness[i]; witness[i].client.oc_Function = Tells;
    if (!run || !AddOwnerClient(run, &witness[i].client)) { witness[i].state = 0; unseen++; }
    return TRUE;
}
static int Closed(struct Library *base)
{
    int i; live--;
    for (i = 0; i < WITNESSES; i++) if (witness[i].base == base && (witness[i].state == 1 || witness[i].state == 2)) {
        witness[i].state = 3; if (RemOwnerClient(&witness[i].client)) witness[i].state = 0; break; }
    return TRUE;
}
ADD2INITLIB(Loaded, 0)
ADD2OPENLIB(Opened, 0)
ADD2CLOSELIB(Closed, 0)
void *__aros_getoffsettable(void);
void *OBase(void) { return __aros_getoffsettable(); }
int OMade(void) { return made; }
int OLive(void) { return live; }
/* Bases still open whose run has ended; -1 if that is not known for all */
int OOrphans(void) { int i, n = 0; if (unseen) return -1; for (i = 0; i < WITNESSES; i++) n += witness[i].state == 2; return n; }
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
/* One thread of the library that serves one client after the other. Three roles, kept apart:
 *   creator      the run in whose call it was made. It is told nothing, and may end
 *   responsible  the library: the thread's lowest context, for all its life
 *   beneficiary  the client of the present job: a context on top, only while the job lasts */
static struct { void *client; void *seen[8]; volatile int state; } job;         /* 0 idle, 1 to do, 2 done, 3 quit */
static pthread_t server; static int serving; static void *first_client;
static void *sub(void *a) { *(void **)a = whose(); return NULL; }
static void *serve(void *a)
{
    for (;;) {
        struct TaskContext *c; struct Library *l; pthread_t t;
        while (job.state != 1) { if (job.state == 3) return NULL; Delay(1); }
        memset(job.seen, 0, sizeof(job.seen)); job.seen[0] = whose();
        if ((l = OpenLibrary("own.library", 0))) { job.seen[1] = l; }
        if (TASKRES_HASOWNERS(TaskResBase) && job.client && (c = BeginTaskContext(job.client, 0))) {
            struct Library *m = OpenLibrary("own.library", 0);
            job.seen[2] = whose(); job.seen[3] = m; if (m) CloseLibrary(m);
            if (!pthread_create(&t, NULL, sub, &job.seen[4])) pthread_join(t, NULL);     /* made while it works for a client */
            EndTaskContext(c, FALSE); }
        job.seen[5] = whose();
        { struct Library *m = OpenLibrary("own.library", 0); job.seen[6] = m; if (m) CloseLibrary(m); } if (l) CloseLibrary(l);
        job.state = 2; }
}
/* whom 0: for the caller. 1: for the client of the first call, whose record was kept; it may have ended */
int OWork(int whom, void **seen)
{
    void *me = whose(); int i;
    if (!serving) { if (pthread_create(&server, NULL, serve, NULL)) return 0; serving = 1; first_client = me; if (me) HoldTaskOwner(me); }
    job.client = whom ? first_client : me; job.state = 1; while (job.state != 2) Delay(1);
    for (i = 0; i < 8; i++) seen[i] = job.seen[i]; job.state = 0; return 1;
}
void OStop(void) { if (!serving) return; job.state = 3; pthread_join(server, NULL); serving = 0; job.state = 0; if (first_client) DropTaskOwner(first_client); first_client = NULL; }
