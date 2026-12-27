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
 *   muse reuse         S4: 25 times loaded and unloaded; does anything of the round before show?  "dirty": WRONG CASE
 *   muse rival         S4: the unloading task waits in Close(); meanwhile another process opens the library
 *   muse nth           S4: the n-th allocation of the C libraries fails while the library is being opened, for each n (x86_64 only)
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
#include <dos/dostags.h>
struct Library *MOwnBase;
static int have(void) { int r; Forbid(); r = FindName(&SysBase->LibList, S("mown.library")) != NULL; Permit(); return r; }
#include <aros/symbolsets.h>
#include <libraries/posixc.h>
struct PosixCBase *__aros_getbase_PosixCBase(void);
struct StdCBase *__aros_getbase_StdCBase(void);
static int stale, i_;
static void leave_stale(void) { if (stale) __aros_getbase_PosixCBase()->StdCBase = __aros_getbase_StdCBase(); }
ADD2EXIT(leave_stale, -51);     /* EXIT runs downwards: after __posixc_shutdown() */
static void unload_(void) { struct Library *l; Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, S("mown.library"))) && !l->lib_OpenCnt) RemLibrary(l); Permit(); }
/* Vectors of exec and dos that are replaced for these tests; arguments as on x86_64, the base last. */
static struct Task *me_, *loader_; static volatile int armed, count_, failed_, waits_; static APTR old_[6];
static struct { IPTR low, high; } code_[3];   /* where the functions of stdc, stdcio and posixc lie: only what THEY ask for fails */
static void find_code(int k, const char *name, IPTR size)     /* OpenLib() stands at the beginning of the code */
{
    struct Library *l; IPTR v; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, S(name)); Permit(); if (!l) return;
    v = (IPTR)__AROS_GETVECADDR(l, 1); code_[k].low = v - 4096; code_[k].high = v + size;
}
static int hit(IPTR from) { struct Task *t; int k; if (!armed) return 0; for (k = 0; k < 3 && (from < code_[k].low || from > code_[k].high); k++); if (k == 3) return 0; t = FindTask(NULL); if (t != me_ && t != loader_) return 0; if (++count_ != armed) return 0; failed_ = 1; return 1; }
static APTR a_mem(IPTR s, ULONG f, APTR b) { return hit((IPTR)__builtin_return_address(0)) ? NULL : ((APTR (*)(IPTR, ULONG, APTR))old_[0])(s, f, b); }
static APTR a_vec(IPTR s, ULONG f, APTR b) { return hit((IPTR)__builtin_return_address(0)) ? NULL : ((APTR (*)(IPTR, ULONG, APTR))old_[1])(s, f, b); }
static APTR a_pooled(APTR p, IPTR s, APTR b) { return hit((IPTR)__builtin_return_address(0)) ? NULL : ((APTR (*)(APTR, IPTR, APTR))old_[2])(p, s, b); }
static APTR a_pool(ULONG f, IPTR s, IPTR t, APTR b) { return hit((IPTR)__builtin_return_address(0)) ? NULL : ((APTR (*)(ULONG, IPTR, IPTR, APTR))old_[3])(f, s, t, b); }
static APTR a_make(APTR f, APTR i, APTR l, IPTR s, BPTR g, APTR b) { return hit((IPTR)__builtin_return_address(0)) ? NULL : ((APTR (*)(APTR, APTR, APTR, IPTR, BPTR, APTR))old_[5])(f, i, l, s, g, b); }
static LONG c_lose(BPTR f, APTR b) { if (armed && FindTask(NULL) == me_ && !waits_++) { give_signal("inside"); Delay(100); } return ((LONG (*)(BPTR, APTR))old_[4])(f, b); }
static void replace(int on)
{
    static const int lvo[5] = { 33, 114, 118, 116, 14 }, at[5] = { 0, 1, 2, 3, 5 }; static APTR f[5] = { a_mem, a_vec, a_pooled, a_pool, a_make }; int i;
    Forbid(); for (i = 0; i < 5; i++) { if (on) old_[at[i]] = SetFunction((struct Library *)SysBase, -lvo[i] * LIB_VECTSIZE, f[i]); else SetFunction((struct Library *)SysBase, -lvo[i] * LIB_VECTSIZE, old_[at[i]]); } Permit();
}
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
    if (!strcmp(n, "reuse") || !strcmp(n, "dirty")) {
        struct Library *was = NULL; int i, same = 0, fresh = 0, early = 0, wrote = 0, kept = 0, gone = 0;
        for (i = 0; i < 25; i++) {
            if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
            same += MOwnBase == was; was = MOwnBase;
            fresh += MKept() == -1; early += MInit() != 0; MKeep("first"); kept += MKept() == 1; MGive(3000); wrote += MSay(MOpen(), "x") == 1;
            CloseLibrary(MOwnBase); if (*n == 'r') { unload_(); gone += !have(); }
        }
        note(F("reuse unloaded %p same address %p fresh %p early %p"), gone, same, fresh, early); note(F(" kept %p wrote %p\n"), kept, wrote); return 0;
    }
    if (!strcmp(n, "rival2")) {
        int got = await_signal("inside", 10); struct Library *l = OpenLibrary(S("mown.library"), 0); unsigned char *m; int i, ok = 1, fd;
        if (!(MOwnBase = l)) { note(F("rival: no library\n"), 0); return 20; }
        m = MGive(5000); Delay(150);
        for (i = 0; m && i < 5000; i++) ok &= m[i] == 0x77; fd = MOpen();
        note(F("rival came in between %p listed %p block whole %p writes %p\n"), got, have(), m && ok, MSay(fd, "rival")); MClose(fd);
        CloseLibrary(l); return 0;
    }
    if (!strcmp(n, "rival")) {
        struct Library *d = OpenLibrary(S("dos.library"), 0);
        if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
        MOpen(); MKeep("first"); CloseLibrary(MOwnBase); me_ = FindTask(NULL);
        Forbid(); old_[4] = SetFunction(d, -6 * LIB_VECTSIZE, (APTR)c_lose); Permit(); armed = 1; unload_(); armed = 0;
        Forbid(); SetFunction(d, -6 * LIB_VECTSIZE, old_[4]); Permit(); note(F("unloader waited %p\n"), waits_); CloseLibrary(d); return 0;
    }
    if (!strcmp(n, "nth")) {
        int k, opened = 0, bad = 0; IPTR lost = 0, a;
        me_ = FindTask(NULL); loader_ = FindTask(S("Lib & Dev Loader Daemon"));
        for (k = 0; k < 2; k++) { if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20; MErrno(); CloseLibrary(MOwnBase); unload_(); }
        find_code(0, "stdc.library", 0x50000); find_code(1, "stdcio.library", 0x8000); find_code(2, "posixc.library", 0x2c000); replace(1); note(F("nth loader known %p\n"), loader_ != NULL);
        for (k = 1; k < 2000; k++) {
            note(F("n %p\n"), k); a = AvailMem(MEMF_ANY); count_ = failed_ = 0; armed = k; MOwnBase = OpenLibrary(S("mown.library"), 0); armed = 0;
            if (MOwnBase) { opened++; if (MErrno() != -1 || !MGive(100)) bad++; CloseLibrary(MOwnBase); }
            unload_(); if (have()) bad++; if (a > AvailMem(MEMF_ANY)) { IPTR x = a - AvailMem(MEMF_ANY); lost += x; note(F("  lost %p at %p\n"), x, k); }
            if (!failed_) break;
        }
        replace(0); note(F("nth tried %p opened all the same %p bad %p"), k - 1, opened - 1, bad); note(F(" bytes lost %p\n"), lost); return 0;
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
