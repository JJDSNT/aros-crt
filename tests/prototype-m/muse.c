/* Original project material, MIT licence. A client of mown.library.
 *   muse NAME        uses everything; NAME "first" also keeps memory
 *   muse outlive     a block that the library gave is used after the library has gone
 *   muse stale       WRONG CASE of release: leaves its C library bases entered in
 *                    the posixc base, as programs did before random_state_release
 *   muse leave       leaves by Exit() with this library and z1.library open
 *   muse exit        only leaves by Exit()
 *   muse store       the library allocates a block and keeps it for a later client
 *   muse fetch       a later client takes it;  fetchgone: and the library is unloaded
 *   muse clash        the client asks with dup2() for the number of the library's file; opens 20 files of its own
 *   muse select      select() for a file of the library's own
 *   muse tidy        as cycle, but the library first gives back what it keeps
 *   muse aside       lives long and never opens it; 25 times a child loads it, uses it, forgets memory
 *   muse opens       the same, and it opens the library each time as well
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
#include <aros/symbolsets.h>
#include <libraries/posixc.h>
struct PosixCBase *__aros_getbase_PosixCBase(void);
struct StdCBase *__aros_getbase_StdCBase(void);
static int stale, i_;
static void leave_stale(void) { if (stale) __aros_getbase_PosixCBase()->StdCBase = __aros_getbase_StdCBase(); }
ADD2EXIT(leave_stale, -51);     /* EXIT runs downwards: after __posixc_shutdown() */
int main(int argc, char **argv)
{
    char *n = argc > 1 ? argv[1] : "x", t[64];
    if (!strcmp(n, "cycle") || !strcmp(n, "tidy")) {
        IPTR five = 0, before; int i, gone = 0;
        for (i = 1; i <= 25; i++) {
            struct Library *l;
            if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
            MKeep("first"); MErrno(); if (*n == 't') MTidy(); CloseLibrary(MOwnBase);
            Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, S("mown.library")))) RemLibrary(l); Permit();
            gone += !have();
            before = AvailMem(MEMF_ANY); if (i == 5) five = before;
        }
        note(*n == 't' ? F("tidy unloaded %p lost in 20 rounds %p\n") : F("cycle unloaded %p lost in 20 rounds %p\n"), gone, five - before);
        return 0;
    }
    if (!strcmp(n, "aside") || !strcmp(n, "opens")) {     /* M5: a client that lives long */
        IPTR five = 0, now = 0; int i, gone = 0;
        for (i = 1; i <= 25; i++) {
            struct Library *l;
            if (*n == 'o' && !(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
            system("muse round"); if (*n == 'o') CloseLibrary(MOwnBase);
            Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, S("mown.library")))) RemLibrary(l); Permit();
            gone += !have(); now = AvailMem(MEMF_ANY); if (i == 5) five = now;
        }
        note(*n == 'o' ? F("opens unloaded %p held after 20 rounds %p\n") : F("aside unloaded %p held after 20 rounds %p\n"), gone, five - now);
        return 0;
    }
    if (!strcmp(n, "round")) { if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20; MKeep("first"); CloseLibrary(MOwnBase); return 0; }
    if (!strcmp(n, "exit")) { if (malloc(100)) Exit(0); return 20; }
    if (!strcmp(n, "outlive")) {
        struct Library *l; unsigned char *m, *o[24]; int i, ok = 1;
        if (!(MOwnBase = OpenLibrary(S("mown.library"), 0)) || !(m = MGive(5000))) return 20;
        CloseLibrary(MOwnBase);
        Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, S("mown.library")))) RemLibrary(l); Permit();
        for (i = 0; i < 24; i++) if ((o[i] = AllocMem(65536, MEMF_ANY))) memset(o[i], 0xAA, 65536);
        for (i = 0; i < 5000; i++) ok &= m[i] == 0x77;
        note(F("outlive unloaded %p block whole %p\n"), !have(), ok);
        for (i = 0; i < 24; i++) if (o[i]) FreeMem(o[i], 65536);
        if (!ok) Exit(0);
        free(m); note(F("outlive freed\n"), 0);
        return 0;
    }
    if (!strcmp(n, "store")) {
        if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
        i_ = MStore(5000); note(F("stored %p\n"), i_); CloseLibrary(MOwnBase); return 0;
    }
    if (!strncmp(n, "fetch", 5)) {
        struct Library *l; unsigned char *m, *o[24]; int i, ok = 1;
        if (!(MOwnBase = OpenLibrary(S("mown.library"), 0)) || !(m = MFetch())) { note(F("nothing to fetch\n"), 0); return 20; }
        if (n[5]) {
            CloseLibrary(MOwnBase);
            Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, S("mown.library")))) RemLibrary(l); Permit();
        }
        for (i = 0; i < 24; i++) if ((o[i] = AllocMem(65536, MEMF_ANY))) memset(o[i], 0xAA, 65536);
        for (i = 0; i < 5000; i++) ok &= m[i] == 0x77;
        note(F("fetched, library there %p block whole %p\n"), have(), ok);
        for (i = 0; i < 24; i++) if (o[i]) FreeMem(o[i], 65536);
        Exit(0);
    }
    if (!strcmp(n, "clash")) {
        int own, lib, i, got, e, same = 0, f[20], a, b;
        if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
        lib = MOpen(); own = open("SYS:out/own.txt", O_CREAT | O_RDWR | O_TRUNC, 0666);
        errno = 0; got = dup2(own, lib); e = errno; for (i = 0; i < 20; i++) { f[i] = open("SYS:out/own.txt", O_RDONLY); same += f[i] == lib; }
        a = MSay(lib, "library\n"); b = MSay(own, "client\n");      /* the library writes to its own and to the client's */
        note(F("clash library %p own %p dup2 %p errno %p\n"), lib, own, got, e); note(F("clash same %p wrote %p %p closes %p\n"), same, a, b, MClose(lib));
        errno = 0; got = dup2(own, lib); note(F("clash number free again: dup2 %p errno %p\n"), got, errno);
        CloseLibrary(MOwnBase); return 0;
    }
    if (!strcmp(n, "select")) {
        int number = -1, size = 0, r;
        if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
        r = MSelect(&number, &size); note(F("number %p set for %p"), number, size); note(F(" select says %p\n"), r);
        CloseLibrary(MOwnBase); return 0;
    }
    if (!strcmp(n, "stale")) stale = 1;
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
    if (!strcmp(n, "leave")) {      /* the libraries stay open, as Exit() leaves them */
        note(F("z1 open %p\n"), OpenLibrary(S("z1.library"), 0) != NULL);
        Exit(0);
    }
    CloseLibrary(MOwnBase);
    return 0;
}
