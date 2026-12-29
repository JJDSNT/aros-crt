/* Original project material, MIT licence. What does DOS offer to somebody who was lent a file handle and wants to outlive the loan? For each kind of handle:
 *   lock   DupLockFromFH()    own   OpenFromLock() on that lock    again  Open("*") at the console of the handle
 * then something is written through both, the first handle is closed, and the second one is used. With -DCLASSIC for AmigaOS 2.0 and later, without any C library. usage: fhown */
#include <dos/dosextens.h>
#include <proto/exec.h>
#include <proto/dos.h>
#ifdef CLASSIC
#include <exec/execbase.h>
struct ExecBase *SysBase; struct DosLibrary *DOSBase; static int run(void);
__attribute__((section(".aros.startup"))) int first(void) { return run(); }
static void say(const char *f, ...) { VPrintf((STRPTR)f, (APTR)(&f + 1)); Flush(Output()); }
#else
#include <stdio.h>
#define say(...) (printf(__VA_ARGS__), fflush(stdout))
#endif
static void one(const char *kind, const char *name, LONG mode, int file)
{
    BPTR h = Open((STRPTR)name, mode), l, n = BNULL; long e, r1, r2, r3, at = -1; char b[80]; long k; struct Process *me = (struct Process *)FindTask(NULL);
    if (!h) { say("%s: not opened, %ld\n", (IPTR)kind, (long)IoErr()); return; }
    r1 = Write(h, "first\n", 6); SetIoErr(0); l = DupLockFromFH(h); e = l ? 0 : IoErr(); say("%s: lock %s (%ld)", (IPTR)kind, (IPTR)(l ? "yes" : "no"), e);
    if (l) { SetIoErr(0); if (!(n = OpenFromLock(l))) { say("; own handle no (%ld)", (long)IoErr()); UnLock(l); } else { at = Seek(n, 0, OFFSET_CURRENT); say("; own handle yes, at %ld", at); } }
    if (!n && IsInteractive(h)) { APTR old = me->pr_ConsoleTask; me->pr_ConsoleTask = ((struct FileHandle *)BADDR(h))->fh_Type; SetIoErr(0); n = Open("*", MODE_OLDFILE); say("; again %s (%ld)", (IPTR)(n ? "yes" : "no"), (long)(n ? 0 : IoErr())); me->pr_ConsoleTask = old; }
    if (!n) { say("; nothing\n"); Close(h); return; }
    if (file) Seek(n, 0, OFFSET_END); r2 = Write(n, "second\n", 7); r3 = Write(h, "third\n", 6); Close(h); if (file) Seek(n, 0, OFFSET_END); k = Write(n, "after\n", 6); Close(n);
    say("; written %ld %ld %ld, after the first was closed %ld", r1, r2, r3, k);
    if (file && (h = Open((STRPTR)name, MODE_OLDFILE))) { k = Read(h, b, 79); Close(h); b[k < 0 ? 0 : k] = 0; for (l = 0; b[(long)l]; l = (BPTR)((long)l + 1)) if (b[(long)l] == '\n') b[(long)l] = ' '; say("; file: %s", (IPTR)b); }
    say("\n");
}
static int run(void)
{
#ifdef CLASSIC
    SysBase = *(struct ExecBase **)4; if (!(DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 36))) return 20; say("exec %ld.%ld\n", (long)SysBase->LibNode.lib_Version, (long)SysBase->LibNode.lib_Revision);
#endif
    one("RAM:  MODE_NEWFILE  ", "RAM:fhown1", MODE_NEWFILE, 1); one("RAM:  MODE_READWRITE", "RAM:fhown2", MODE_READWRITE, 1); one("RAM:  MODE_OLDFILE  ", "RAM:fhown2", MODE_OLDFILE, 1);
    one("SYS:  MODE_NEWFILE  ", "SYS:fhown1", MODE_NEWFILE, 1); one("SYS:  MODE_READWRITE", "SYS:fhown2", MODE_READWRITE, 1);
    one("NIL:                ", "NIL:", MODE_NEWFILE, 0); one("CON:                ", "CON:0/0/300/80/fhown", MODE_NEWFILE, 0); say("fhown: ended\n"); return 0;
}
#ifndef CLASSIC
int main(void) { return run(); }
#endif
