/* Original project material, MIT licence. Writes "prog" to its output, never with a
 * newline or fflush(), and ends:  plain | exit | lib (a library of it stays) |
 * sel (another Output() is selected at the end) |
 * dos (text left in the buffer of dos.library) | dossel (the same, and another Output()) |
 * doslib (the same, and a library stays) */
#include <proto/dos.h>
#include <proto/exec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int main(int argc, char **argv)
{
    const char *m = argc > 1 ? argv[1] : "";
    if (strstr(m, "lib")) { struct Library *l = OpenLibrary((CONST_STRPTR)"freetype2.library", 0); if (!l) return 20; CloseLibrary(l); }
    if (!strncmp(m, "dos", 3)) FPuts(Output(), (CONST_STRPTR)"prog"); else
    printf("prog");
    if (strstr(m, "sel")) SelectOutput(Open((CONST_STRPTR)"NIL:", MODE_OLDFILE));
    if (!strcmp(m, "exit")) exit(0);
    return 0;
}
