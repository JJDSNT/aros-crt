/* Original project material, MIT licence. A library that uses libpthread and starts threads.
 * No malloc, no stream: only libpthread and what it needs is looked at. */
#include <pthread.h>
#include <errno.h>
#include <setjmp.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
static pthread_key_t key;
static int have, destroyed, foreign;
static pthread_t th;
static struct { void *task; int self, value, jump, ready; } volatile seen;
static void gone(void *value) { destroyed++; if (value != (void *)0x77) foreign++; }
static void need(void) { if (!have) { pthread_key_create(&key, gone); have = 1; } }
int PSelf(void) { return (int)pthread_self(); }
int PSet(void *value) { need(); return pthread_setspecific(key, value); }
void *PGet(void) { need(); return pthread_getspecific(key); }
/* the old key goes, a new one may get its number: reads what? */
int PNewKey(void) { int r; pthread_key_t old; need(); old = key; pthread_key_delete(key); pthread_key_create(&key, gone); r = pthread_getspecific(key) != NULL; return old == key ? r : -1; }
static void *work(void *arg)
{
    jmp_buf j; volatile int back = 0;
    seen.task = FindTask(NULL); seen.self = (int)pthread_self(); seen.value = pthread_getspecific(key) != NULL;
    pthread_setspecific(key, (void *)0x77);
    if (!setjmp(j)) { back = 1; longjmp(j, 1); }
    seen.jump = back; seen.ready = 1;
    if (arg) for (;;) { pthread_testcancel(); Delay(1); }
    return NULL;
}
/* kind 1: until it is cancelled; 0: ends by itself */
int PStart(int kind)
{
    int i;
    need(); memset((void *)&seen, 0, sizeof seen); destroyed = foreign = 0;
    if (pthread_create(&th, NULL, work, (void *)(long)kind)) return 0;
    for (i = 0; i < 100 && !seen.ready; i++) Delay(1);
    return seen.ready;
}
void *PTask(void) { return seen.task; }
int PSeen(int what) { switch (what) { case 0: return seen.self == (int)th; case 1: return seen.value; case 2: return seen.jump; case 3: return destroyed; case 4: return foreign; } return -1; }
int PStop(void) { int r = pthread_cancel(th); return r ? r : pthread_join(th, NULL); }
