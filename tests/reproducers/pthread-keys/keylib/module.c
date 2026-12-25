/* A resident library with its own copy of libpthread and one key. */
#include <exec/types.h>
#include <pthread.h>
static pthread_key_t key;
static int created;
static int create(void)
{
    if (!created && !pthread_key_create(&key, NULL)) created = 1;
    return created;
}
int KeySet(APTR value) { return create() ? pthread_setspecific(key, value) : -1; }
APTR KeyGet(void) { return create() ? pthread_getspecific(key) : (APTR)-1; }
ULONG KeySelf(void) { return pthread_self(); }
