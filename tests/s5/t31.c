/* Original project material, MIT licence.
 * T31: a library's worker (docs/s5-tests.md).   t31 LIBRARY STEP...
 *   disturb    umask 077, directory RAM:, a locked file of the program, 200000 bytes lost
 *   start stop  the library's worker         close      the library is closed
 *   look       is the file of "disturb" free? asked of dos.library
 *   jobs       own file, memory, error       spoil      WRONG CASE
 *   file X     opens a file whose text is X  many X     and up to 40 more
 *   read copy  the worker reads from it      hold holdcopy step drop   for later
 *   write      the worker writes to a file of this program, SYS:out/client.txt
 *   same X     files with the text X, until one has the number that is held
 *   mine       WRONG CASE of step: hands over this program's own number
 *   call       a function of this program    unload     as the system does, with time
 *   fill       other memory taken and written over      state   this program's
 *   spin spun  the worker reads the file without a pause for 3 s; what it read
 *   hand taken a block is handed over for good; is it whole?
 *   handown handcopy handgrow   the same, with a block that the library's function gave;
 *              the library copies it; the library reallocates it
 *   lose       200000 bytes are not given back
 *   printcopy  as print, with a copy that is made in this call
 *   print      the worker writes a line to number 1
 *   rest       half a second
 *   give=N await=N   signals between processes */
#define LOG "SYS:out/t31.log"
#include "../qualification/cases/note.h"
#include <exec/execbase.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#include <proto/qwork.h>
struct Library *QWorkBase;
static int fd = -1, out = -1;
static char tag = '?';
static int text(const char *path, char x)
{
    int f = open(path, O_CREAT | O_RDWR | O_TRUNC, 0666), i; char b[7] = { x, x, x, x, x, '\n', 0 };
    for (i = 0; i < 20; i++) write(f, b, 6);
    lseek(f, 0, SEEK_SET); return f;
}
static void got(const char *what, int r, char *b)
{
    b[r > 0 && r < 7 ? (r == 6 ? 5 : r) : 0] = 0;
    note(F("%s %s got %p text %s\n"), F(tag == 'A' ? "A" : "B"), F(what), r, F(r > 0 ? b : "none"));
}
static int mine(void *data) { void **p = data; *p = malloc(5000); if (*p) memset(*p, 0x33, 5000); return write(out, "called\n", 7); }
/* Every Wait() of this task while Forbid() is on (x86_64) */
static struct Task *me; static volatile int armed, waits; static APTR old;
static ULONG wait_(ULONG set, APTR base) { if (armed && SysBase->TDNestCnt >= 0 && FindTask(NULL) == me) waits++; return ((ULONG (*)(ULONG, APTR))old)(set, base); }
static void watch(int on) { me = FindTask(NULL); Forbid(); if (on) old = SetFunction((struct Library *)SysBase, -53 * LIB_VECTSIZE, (APTR)wait_); else SetFunction((struct Library *)SysBase, -53 * LIB_VECTSIZE, old); Permit(); armed = on; }
int main(int argc, char **argv)
{
    static char b[8]; int start = errno, i; mode_t m = umask(0); umask(m);
    if (argc < 2) return 20;
    if (strcmp(argv[1], "-") && !(QWorkBase = OpenLibrary(S(argv[1]), 0))) { note(F("no library\n"), 0); return 20; }
    for (i = 2; i < argc; i++) {
        char *w = argv[i];
        if (!strcmp(w, "disturb")) {
            int f; umask(077); chdir("RAM:"); f = open("RAM:held.txt", O_CREAT | O_RDWR, 0666);
            note(F("disturb %p\n"), f >= 0 && write(f, "x", 1) == 1); { void * volatile lost = malloc(200000); if (lost) memset(lost, 1, 200000); }
        }
        else if (!strcmp(w, "start")) note(F("start %p\n"), WStart("SYS:out/worker.txt"));
        else if (!strcmp(w, "stop")) note(F("stop %p\n"), WStop());
        else if (!strcmp(w, "same")) { char p[24] = "RAM:t31-X.txt"; int k; tag = p[8] = *argv[++i]; for (k = 0; k < 20 && (fd = text(p, tag)) != WHeld(); k++) ; note(F("record %s number %p, as held %p\n"), F(tag == 'A' ? "A" : "B"), fd, fd == WHeld()); }
        else if (!strcmp(w, "write")) { int f = open("SYS:out/client.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666), r, e; tag = 'A'; errno = 77; r = WWrite(f, "worker\n"); e = errno; note(F("write %p fail %p errno here %p\n"), r, WFail(), e); }
        else if (!strcmp(w, "close")) { CloseLibrary(QWorkBase); QWorkBase = NULL; }
        else if (!strcmp(w, "look")) { BPTR f = Lock(S("RAM:held.txt"), EXCLUSIVE_LOCK); note(F("held free %p\n"), f != BNULL); if (f) UnLock(f); }
        else if (!strcmp(w, "jobs")) {
            int o, me, f; errno = 77; o = WOwn("job\n"); me = WMemory(); f = WFail();
            { int e = errno; note(F("jobs own %p memory %p fail %p errno here %p\n"), o, me, f, e); }
        }
        else if (!strcmp(w, "spoil")) WSpoil();
        else if (!strcmp(w, "file")) { char p[24] = "RAM:t31-X.txt"; tag = p[8] = *argv[++i]; fd = text(p, tag); note(F("record %s number %p\n"), F(tag == 'A' ? "A" : "B"), fd); }
        else if (!strcmp(w, "many")) { int k, hit = 0, h = WHeld(); for (k = 0; k < 40; k++) { char p[24] = "RAM:m-XX.txt"; int f; p[6] = 'a' + k / 10; p[7] = 'a' + k % 10; f = text(p, tag); hit |= f == h; if (f < 0) break; } note(F("record files %p, one has the held number %p (held %p)\n"), k, hit || fd == h, h); }
        else if (!strcmp(w, "read")) got("read", WRead(fd, b), b);
        else if (!strcmp(w, "copy")) got("copy", WReadCopy(fd, b), b);
        else if (!strcmp(w, "hold") || !strcmp(w, "holdcopy")) note(F("hold %p, number %p\n"), WHold(fd, w[4] != 0), WHeld());
        else if (!strcmp(w, "mine")) WHold(fd, 0);
        else if (!strcmp(w, "step")) got("step", WStep(b), b);
        else if (!strcmp(w, "spin")) WSpin(fd);
        else if (!strcmp(w, "spun")) { int c[4]; WSpun(c); note(F("spun A %p B %p other %p error %p\n"), c[0], c[1], c[2], c[3]); }
        else if (!strcmp(w, "hand")) { void *p = malloc(3000); if (p) memset(p, 0x44, 3000); WTake(p, 3000); }
        else if (!strcmp(w, "handown")) { void *p = WAlloc(3000); if (p) memset(p, 0x44, 3000); WTake(p, 3000); }
        else if (!strcmp(w, "handcopy")) { void *p = malloc(3000); if (p) memset(p, 0x44, 3000); WTakeCopy(p, 3000); free(p); }
        else if (!strcmp(w, "handgrow")) { void *p = malloc(3000); if (p) memset(p, 0x44, 3000); WTakeGrow(p, 3000); }
        else if (!strcmp(w, "lose")) { void * volatile p = malloc(200000); if (p) memset(p, 1, 200000); }
        else if (!strcmp(w, "printcopy")) { WHold(1, 1); note(F("print %p\n"), WWrite(WHeld(), tag == 'B' ? "for B\n" : "for A\n")); WDrop(); }
        else if (!strcmp(w, "taken")) note(F("taken %p\n"), WTaken());
        else if (!strcmp(w, "print")) note(F("print %p\n"), WWrite(1, tag == 'B' ? "for B\n" : "for A\n"));
        else if (!strcmp(w, "rest")) Delay(25);
        else if (!strcmp(w, "drop")) { BPTR f; int r = WDrop(); f = Lock(S("RAM:t31-A.txt"), EXCLUSIVE_LOCK); note(F("drop %p, A's file free %p\n"), r, f != BNULL); if (f) UnLock(f); }
        else if (!strcmp(w, "call")) {
            unsigned char *p = NULL; int r, k, ok = 1; out = open("SYS:out/call.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
            r = WCall(mine, &p); for (k = 0; p && k < 5000; k++) ok &= p[k] == 0x33; note(F("call %p memory %p\n"), r, p && ok); free(p); r = write(out, "after\n", 6); note(F("after call %p\n"), r);
        }
        else if (!strcmp(w, "unload")) {
            struct Library *l; struct DateStamp x, y; watch(1); DateStamp(&x);
            Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, S(argv[i + 1]))) && !l->lib_OpenCnt) RemLibrary(l); l = (struct Library *)FindName(&SysBase->LibList, S(argv[i + 1])); Permit(); i++;
            DateStamp(&y); watch(0); note(F("waits under Forbid %p\n"), waits); note(F("unload: there %p after %p ticks\n"), l != NULL, (y.ds_Minute - x.ds_Minute) * 3000 + y.ds_Tick - x.ds_Tick);
        }
        else if (!strcmp(w, "fill")) { void *o[24]; int k; for (k = 0; k < 24; k++) if ((o[k] = AllocMem(65536, MEMF_ANY))) memset(o[k], 0xAA, 65536); for (k = 0; k < 24; k++) if (o[k]) FreeMem(o[k], 65536); }
        else if (!strcmp(w, "state")) { char d[64]; note(F("state errno %p umask %p directory %s\n"), start, m, F(getcwd(d, 64) ? d : "none")); }
        else if (!strncmp(w, "give=", 5)) give_signal(w + 5);
        else if (!strncmp(w, "await=", 6)) { if (!await_signal(w + 6, 20)) note(F("no signal %s\n"), F(w + 6)); }
        else { note(F("unknown step %s\n"), F(w)); return 20; }
    }
    if (QWorkBase) CloseLibrary(QWorkBase);
    note(F("%s ends\n"), F(tag == '?' ? "client" : tag == 'A' ? "A" : "B"));
    return 0;
}
