/* Original project material, MIT licence. main() has returned, a thread of the program goes on and asks a library for a block, which it closes and unloads: is the block whole for as long as the thread needs it? usage: tafter p|n  (thread by pthread_create() or by CreateNewProc()); the answer is in RAM:tafter */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define Y "givethree.library"
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, Y); Permit(); return l; }
static void fill(void) { static const int size[] = { 66000, 21000, 5200, 1200, 400, 150 }; char *a[300]; int i; for (i = 0; i < 300; i++) if ((a[i] = AllocMem(size[i % 6], MEMF_ANY))) memset(a[i], 9, size[i % 6]); for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], size[i % 6]); }
static void work(void)
{
    struct Library *y; unsigned char *m = NULL; int i, w = 0; BPTR f; char b[120]; Delay(50);
    if ((y = OpenLibrary(Y, 0))) { m = ((unsigned char *(*)(int))__AROS_GETVECADDR(y, 7))(5000); CloseLibrary(y); }
    for (i = 0; i < 20 && there(); i++) { Forbid(); if ((y = there()) && !y->lib_OpenCnt) RemLibrary(y); Permit(); Delay(2); }
    fill(); for (i = 0; m && i < 5000; i++) w += m[i] == (unsigned char)(i * 7);
    if ((f = Open("RAM:tafter", MODE_NEWFILE))) { sprintf(b, "  thread after main(): block %s, library unloaded: %s, %d of 5000 bytes whole\n", m ? "given" : "NOT given", there() ? "NO" : "yes", w); FPuts(f, b); Close(f); }
    if (w == 5000) free(m);
}
static void *pt(void *a) { work(); return NULL; }
int main(int argc, char **argv)
{
    pthread_t t; if (argc < 2) return 20;
    if (*argv[1] == 'p') { pthread_create(&t, NULL, pt, NULL); pthread_detach(t); } else CreateNewProcTags(NP_Entry, (IPTR)work, NP_StackSize, 200000, TAG_DONE);
    return 0;
}
