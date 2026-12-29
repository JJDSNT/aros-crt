/* Original project material, MIT licence. After pthread_join() and a pause: has the thread left, as libpthread counts it? usage: tleft LETTERS   0 does nothing   m malloc()   o opens and closes a library of the system   l the same with givethre1.library, which has a C library   u l, then the program unloads it */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <proto/exec.h>
#include <proto/dos.h>
extern LONG _pthread_users __attribute__((weak)); static char what;
static void *work(void *a)
{
    struct Library *l; if (what == 'm') free(malloc(3000));
    if (what == 'o' && (l = OpenLibrary("locale.library", 0))) CloseLibrary(l);
    if ((what == 'l' || what == 'u') && (l = OpenLibrary("givethre1.library", 0))) CloseLibrary(l);
    return NULL;
}
int main(int argc, char **argv)
{
    char *c; int i; pthread_t t; struct Library *l;
    for (c = argc > 1 ? argv[1] : "0mol"; *c; c++) {
        what = *c; pthread_create(&t, NULL, work, NULL); pthread_join(t, NULL); for (i = 0; i < 20 && &_pthread_users && _pthread_users > 1; i++) Delay(5);
        if (*c == 'u') { Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, "givethre1.library"))) RemLibrary(l); Permit(); }
        printf("    %c: users %d after %d pauses\n", *c, &_pthread_users ? (int)_pthread_users : -1, i); fflush(stdout);
    }
    return 0;
}
