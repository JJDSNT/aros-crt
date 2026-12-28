/* Original project material, MIT licence. An ordinary C program for left.c. Leaves by Exit(), or with "end" as it should. With EXPLICIT it opens libraries itself as well.
 * F71: on m68k Exit() is called with a place in A2 that may be written to */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
#ifdef __mc68000
extern struct DosLibrary *DOSBase;
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#else
#define LEAVE() Exit(0)
#endif
/* cend: -DALWAYS=1, ends as it should also from Workbench, where it can not be told */
/* cbare: -DBARE, always leaves by Exit(), and its startup code makes no copy of the command line and no window: only libraries are left */
#ifdef BARE
int __nocommandline = 1, __nostdiowin = 1;
#endif
#ifndef ALWAYS
#define ALWAYS 0
#endif
int main(int argc, char **argv)
{
    char d[200]; void *volatile m = malloc(200); int end = argc > 1 && argv[1][0] == 'e' || ALWAYS; getcwd(d, 200); free(m);
#ifdef EXPLICIT
    { struct Library *volatile a = OpenLibrary("stdc.library", 0), *volatile b = OpenLibrary("posixc.library", 0); if (end) { CloseLibrary(b); CloseLibrary(a); } }
#endif
    if (argc > 1 && argv[1][0] == 'r') RemTask(NULL); if (!end) LEAVE(); return 0;
}
