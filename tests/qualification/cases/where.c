/* Original project material, MIT licence.
 *
 * Diagnostic, never judged. For the line dw2: where is the state?
 * Prints the base of the C library that this program uses, the one that
 * another opening gets, and the address of errno in the program, in two
 * threads, and in the other opening.
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <errno.h>
#include <pthread.h>

extern struct Library *CrtBase;
static int *place[2];
static void *worker(void *arg) { place[(IPTR)arg] = &errno; return NULL; }

int main(void)
{
    pthread_t t[2];
    struct Library *mine = CrtBase, *other = OpenLibrary("crt.library", 0);
    IPTR i;
    int *here = &errno, *there;
    CrtBase = other; there = &errno; CrtBase = mine;
    for (i = 0; i < 2; i++) { pthread_create(&t[i], NULL, worker, (void *)i); pthread_join(t[i], NULL); }
    Printf("base of the program %p, of another opening %p\n", (IPTR)mine, (IPTR)other);
    Printf("errno in the program %p, in the other opening %p\n", (IPTR)here, (IPTR)there);
    Printf("errno in thread 1 %p, in thread 2 %p\n", (IPTR)place[0], (IPTR)place[1]);
    CloseLibrary(other);
    return 0;
}
