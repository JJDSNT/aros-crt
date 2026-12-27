/* Original project material, MIT licence. An ordinary program with threads: main() stays
 * thread 0, keys and cancellation as before. Prints "right" and "wrong" counts. */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
static pthread_key_t key; static int destroyed, right, wrong;
static void check(const char *what, int ok) { if (ok) right++; else { wrong++; printf("wrong: %s\n", what); } }
static void gone(void *v) { destroyed += v == (void *)7; }
static void *work(void *a) { check("a new thread reads NULL", !pthread_getspecific(key)); pthread_setspecific(key, (void *)7); if (a) for (;;) { pthread_testcancel(); usleep(1000); } return (void *)5; }
int main(void)
{
    pthread_t t; void *r = NULL; int i;
    check("main is thread 0", pthread_self() == 0);
    pthread_key_create(&key, gone); pthread_setspecific(key, (void *)3);
    for (i = 0; i < 20; i++) {
        check("create", !pthread_create(&t, NULL, work, (void *)(long)(i & 1))); check("not 0", t != 0);
        if (i & 1) check("cancel", !pthread_cancel(t));
        check("join", !pthread_join(t, &r)); if (!(i & 1)) check("result", r == (void *)5);
    }
    check("destructors", destroyed >= 10 && destroyed <= 20); check("main's value", pthread_getspecific(key) == (void *)3);
    check("main is still 0", pthread_self() == 0);
    printf("right %d wrong %d\n", right, wrong);
    return wrong ? 10 : 0;
}
