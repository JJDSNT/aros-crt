/* Original project material, MIT licence. Unloading without waiting under Forbid():
 * docs/unloading-without-waiting.md.
 *   munload w KIND   unload while a stream has unflushed data; KIND as in MStream()
 *   munload n        25 times unloaded and opened again at once; the new copy reads the file
 *   munload m        unloaded by the low-memory handler
 *   munload d        asked to go while it is open: the last CloseLibrary() unloads it
 *   munload h        this program is the file system on which the file lies, and unloads the library itself */
#define LOG "SYS:out/munload.log"
#include "../qualification/cases/note.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exec/execbase.h>
#include <dos/dosextens.h>
#include <dos/dostags.h>
#include <proto/mown.h>
struct Library *MOwnBase;
#define FULL (strcmp(FORM_, "one") ? 1800 : 1805)      /* 200 lines, and the destructor's */
static struct Library *find(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, S("mown.library")); Permit(); return l; }
static void unload(void) { struct Library *l; Forbid(); if ((l = find()) && !l->lib_OpenCnt) RemLibrary(l); Permit(); }
/* Every Wait() of this task while Forbid() is on. x86_64: arguments, then the base. */
static struct Task *me; static volatile int armed, waits; static APTR old;
static ULONG wait_(ULONG set, APTR base) { if (armed && SysBase->TDNestCnt >= 0 && FindTask(NULL) == me) waits++; return ((ULONG (*)(ULONG, APTR))old)(set, base); }
static void watch(int on) { me = FindTask(NULL); Forbid(); if (on) old = SetFunction((struct Library *)SysBase, -53 * LIB_VECTSIZE, (APTR)wait_); else SetFunction((struct Library *)SysBase, -53 * LIB_VECTSIZE, old); Permit(); armed = on; }
static int size(const char *path, const char *last)     /* by dos.library alone; -2: the text is wrong */
{
    static char b[4096]; BPTR f = Open(S(path), MODE_OLDFILE); int n, i; char want[16];
    if (!f) return -1;
    n = Read(f, b, sizeof b); Close(f);
    for (i = 0; i < 200 && 9 * i + 9 <= n; i++) { snprintf(want, sizeof want, "line %03d\n", i); if (memcmp(b + 9 * i, want, 9)) return -2; }
    return n > 1800 && memcmp(b + 1800, last, n - 1800) ? -2 : n;
}
static int until_full(const char *path, int *ticks) { int n = 0; for (*ticks = 0; *ticks < 250; ++*ticks) { if ((n = size(path, "last\n")) == FULL) break; Delay(1); } return n; }
/* the small file system */
static IPTR types[8]; static int ntypes, served, opens, last, got; static char data[8192]; static struct MsgPort *port;
static void serve(int ticks)
{
    struct DosPacket *p; struct Message *m;
    for (; ticks > 0 && !(last && !opens); ticks--) {
        while ((m = GetMsg(port))) {
            p = (struct DosPacket *)m->mn_Node.ln_Name; served++;
            switch (p->dp_Type) {
            case ACTION_FINDOUTPUT: case ACTION_FINDINPUT: case ACTION_FINDUPDATE: ((struct FileHandle *)BADDR(p->dp_Arg1))->fh_Arg1 = 1; opens++; ReplyPkt(p, DOSTRUE, 0); break;
            case ACTION_WRITE: if (got + p->dp_Arg3 <= sizeof data) memcpy(data + got, (APTR)p->dp_Arg2, p->dp_Arg3); got += p->dp_Arg3; ReplyPkt(p, p->dp_Arg3, 0); break;
            case ACTION_END: opens--; ReplyPkt(p, DOSTRUE, 0); break;
            case ACTION_IS_FILESYSTEM: ReplyPkt(p, DOSTRUE, 0); break;
            case ACTION_LOCATE_OBJECT: ReplyPkt(p, DOSFALSE, ERROR_OBJECT_NOT_FOUND); break;
            default: types[ntypes++ & 7] = p->dp_Type; ReplyPkt(p, DOSFALSE, ERROR_ACTION_NOT_KNOWN);
            }
        }
        Delay(1);
    }
}
int main(int argc, char **argv)
{
    char *n = argc > 1 ? argv[1] : "x"; int kind = argc > 2 ? atoi(argv[2]) : 0, i, t, full = 0, bad = 0; struct Library *l;
    if (!strcmp(n, "h2")) {
        if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
        note(F("stream on the small file system %p\n"), MStream("HND:file", 0)); CloseLibrary(MOwnBase); give_signal("ready"); return 0;
    }
    if (!strcmp(n, "h")) {
        struct DosList *d = MakeDosEntry(S("HND"), DLT_DEVICE); BPTR sig = BNULL;
        port = CreateMsgPort(); if (!d || !port) return 20;
        d->dol_Task = port; if (!AddDosEntry(d)) return 20;
        SystemTags(S("munload h2"), SYS_Asynch, TRUE, SYS_Input, Open(S("NIL:"), MODE_OLDFILE), SYS_Output, Open(S("NIL:"), MODE_NEWFILE), TAG_DONE);
        for (i = 0; i < 200 && !sig; i++) { serve(5); sig = Lock(S("SYS:out/sig-ready"), SHARED_LOCK); }
        if (sig) UnLock(sig); serve(25);
        note(F("client gone %p, packets %p, bytes so far %p\n"), sig != BNULL, served, got);
        for (i = 0; i < ntypes && i < 8; i++) note(F("other packet %p\n"), types[i]);
        watch(1); unload(); watch(0);
        note(F("the file system goes on, waits under Forbid %p\n"), waits); last = 1; serve(500);
        note(F("bytes %p of %p, still open %p"), got, FULL, opens); note(F(", listed %p\n"), find() != NULL);
        return 0;       /* the entry stays: the guest ends here */
    }
    if (!strcmp(n, "n")) {
        for (i = 0; i < 25; i++) {
            if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
            if (MStream("SYS:out/n.txt", i % 3) != 1) bad++;
            l = MOwnBase; CloseLibrary(MOwnBase); unload(); if (find()) bad++;
            if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
            t = MSize("SYS:out/n.txt"); if (t == FULL) full++; else note(F("round %p size %p\n"), i, t);
            CloseLibrary(MOwnBase); unload(); Delay(5); DeleteFile(S("SYS:out/n.txt"));
        }
        note(F("again at once: complete %p of 19, bad %p\n"), full, bad); return 0;
    }
    if (!(MOwnBase = OpenLibrary(S("mown.library"), 0))) return 20;
    note(F("stream %p"), MStream("SYS:out/s.txt", kind)); note(F(" with buffer %p\n"), kind);
    if (!strcmp(n, "d")) { l = find(); RemLibrary(l); note(F("asked to go, listed %p\n"), find() != NULL); watch(1); CloseLibrary(MOwnBase); watch(0); }
    else {
        CloseLibrary(MOwnBase);
        if (!strcmp(n, "m")) { watch(1); for (i = 0; i < 20 && find(); i++) FreeVec(AllocVec((IPTR)1 << 40, MEMF_ANY)); watch(0); }
        else { watch(1); unload(); watch(0); }
    }
    i = find() != NULL; t = 0; full = until_full("SYS:out/s.txt", &t);
    note(F("waits under Forbid %p, listed %p"), waits, i); note(F(", size %p of %p after ticks %p\n"), full, FULL, t);
    return 0;
}
