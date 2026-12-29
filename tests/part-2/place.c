/* Original project material, MIT licence. The problem of #2100 in one program.  place NAME [LIBRARY...]: notes in RAM:place who it is and at which place it was started (pr_ReturnAddr), opens and closes the libraries, prints one line with printf().
 * A run says something only if those after the opener have its place: docs/issue-2100-revisited.md */
#include <stdio.h>
#include <dos/dosextens.h>
#include <proto/exec.h>
#include <proto/dos.h>
int main(int argc, char **argv)
{
    int i; BPTR f = Open("RAM:place", MODE_READWRITE); struct Library *l;
    if (f) { Seek(f, 0, OFFSET_END); FPrintf(f, "%s at %lx\n", (IPTR)argv[1], (IPTR)((struct Process *)FindTask(NULL))->pr_ReturnAddr); Close(f); }
    for (i = 2; i < argc; i++) if ((l = OpenLibrary(argv[i], 0))) CloseLibrary(l); else return 20;
    printf("%s printed\n", argv[1]); return 0;
}
