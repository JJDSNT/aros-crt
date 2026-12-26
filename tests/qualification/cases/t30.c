/* Original project material, MIT licence.
 *
 * T30, QA-044: a block that a library gives to a program. It is valid while one
 * of the two is there that has to do with it, and comes back when neither is.
 *   t30 LIBRARY STEP...
 *     take    the library allocates BLOCK bytes and gives them to the program
 *     close   the program closes the library      unload   as the system does
 *     fill    other memory is taken from the system and written over
 *     spoil   WRONG CASE: the block is overwritten, as a new owner would
 *     whole   is it intact?     grow   realloc(), and is it still intact?
 *     free    given back        lose   WRONG CASE: as many bytes taken from the
 *                                      system, and nobody gives them back
 */
#define LOG "SYS:out/t30.log"
#include "note.h"
#include <proto/qone.h>
#include <stdlib.h>
#include <string.h>
#define BLOCK 20000
#define OTHERS 48
struct Library *QLibBase;
static struct Library *there(const char *n) { return (struct Library *)FindName(&SysBase->LibList, S(n)); }
int main(int argc, char **argv)
{
    static void *other[OTHERS];
    unsigned char *m = NULL;
    int i, k, n, ok = 1;
    if (argc < 2 || !(QLibBase = OpenLibrary(S(argv[1]), 0))) { note(F("no library\n"), 0); return 20; }
    for (i = 2; i < argc; i++) {
        char *w = argv[i];
        if (!strcmp(w, "take")) { m = QAlloc(BLOCK); note(F("taken %p\n"), m != NULL); }
        else if (!strcmp(w, "close")) { CloseLibrary(QLibBase); QLibBase = NULL; }
        else if (!strcmp(w, "unload")) {
            struct Library *l;
            Forbid(); if ((l = there(argv[1])) && !l->lib_OpenCnt) RemLibrary(l); Permit();
            Forbid(); l = there(argv[1]); Permit(); note(F("gone %p\n"), l == NULL);
        }
        else if (!strcmp(w, "fill")) {
            for (n = k = 0; k < OTHERS; k++) if ((other[k] = AllocMem(65536, MEMF_ANY))) { memset(other[k], 0x5A, 65536); n++; }
            note(F("others %p\n"), n);
        }
        else if (!strcmp(w, "spoil")) memset(m, 0x5A, BLOCK);
        else if (!strcmp(w, "whole")) { for (k = 0; k < BLOCK; k++) if (m[k] != 0xA5) ok = 0; note(F("whole %p\n"), ok); }
        else if (!strcmp(w, "grow")) {      /* not with a damaged block: that would only crash */
            if (ok) { m = realloc(m, 3 * BLOCK); for (k = 0; m && k < BLOCK; k++) if (m[k] != 0xA5) ok = 0; }
            note(F("grown %p\n"), ok && m);
        }
        else if (!strcmp(w, "free")) { if (ok) free(m); note(F("freed %p\n"), ok); }
        else if (!strcmp(w, "lose")) note(F("taken %p\n"), AllocMem(BLOCK, MEMF_ANY) != NULL);
    }
    for (k = 0; k < OTHERS; k++) if (other[k]) FreeMem(other[k], 65536);
    if (QLibBase) CloseLibrary(QLibBase);
    note(F("main ends\n"), 0);
    if (!ok) Exit(0);
    return 0;
}
