/* Original project material, MIT licence. A client of mown.library.
 *   muse NAME        uses everything; NAME "first" also keeps memory
 *   muse cycle       loads, uses and unloads it 25 times: free memory at 5 and 25 */
#define LOG "SYS:out/muse.log"
#include "../qualification/cases/note.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/mown.h>
struct Library *MOwnBase;
static int have(void) { int r; Forbid(); r = FindName(&SysBase->LibList, S("mown.library")) != NULL; Permit(); return r; }
int main(int argc, char **argv)
{
    char *n = argc > 1 ? argv[1] : "x", t[64];
    if (!strcmp(n, "cycle")) {
        IPTR five = 0, before; int i, gone = 0;
        for (i = 1; i <= 25; i++) {
            struct Library *l;
            if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
            MKeep("first"); MErrno(); CloseLibrary(MOwnBase);
            Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, S("mown.library")))) RemLibrary(l); Permit();
            gone += !have();
            before = AvailMem(MEMF_ANY); if (i == 5) five = before;
        }
        note(F("cycle unloaded %p lost in 20 rounds %p\n"), gone, five - before);
        return 0;
    }
    note(F("loaded before %p\n"), have());
    if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
    printf("%s says\n", n); fflush(stdout);
    snprintf(t, sizeof t, "library prints for %s", n); MPrint(t);
    snprintf(t, sizeof t, "library warns %s", n); MWarn(t);
    if (!strcmp(n, "first")) MKeep(n);
    note(F("kept %p early memory %p"), MKept(), MInit());
    snprintf(t, sizeof t, "early for %s\n", n);
    note(F(" early file %p\n"), MInitWrite(t));
    errno = 0; MErrno(); note(F("errno %p\n"), errno);
    CloseLibrary(MOwnBase);
    return 0;
}
