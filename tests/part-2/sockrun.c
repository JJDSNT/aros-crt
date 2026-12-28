/* Original project material, MIT licence. F102: whose is the base of bsdsocket.library? No C library, no part of ours: only dos, exec and the socket library of the system.
 * sockrun MODE
 *   f  opens, makes a socket, tells the library where its errno is, and ends WITHOUT closing
 *   g  the same, and closes
 *   t  opens, reports what it was given (a new base has no socket and count 1), makes an error, closes
 *   n  a tidy program, that runs "t" (tidy too) inside itself by RunCommand(), and looks at its own errno afterwards
 *   s  the same, but "t" is run in a process of its own (control)
 *   r  makes a process that forgets the base and ends; then others, until one has the ADDRESS of the first task: is it given the base of a dead one?
 *   w  "t", but closes twice, if what it was given was there before (cleans up after f) */
#include "probe.h"
#include <proto/bsdsocket.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <exec/ports.h>
#include <bsdsocket/socketbasetags.h>
struct place { struct MsgPort port; LONG err; char name[16]; };      /* stands for the forgetful program's own errno; public and never freed, so that looking at it is safe */
static struct place *place_of(char c, BOOL make)
{
    char n[16] = "sockrun.x"; struct place *p; n[8] = c;
    Forbid(); p = (struct place *)FindPort(n); Permit();
    if (!p && make && (p = AllocMem(sizeof *p, MEMF_PUBLIC | MEMF_CLEAR))) { CopyMem(n, p->name, 16); p->port.mp_Node.ln_Name = p->name; p->port.mp_Flags = PA_IGNORE; AddPort(&p->port); }
    return p;
}
static struct Library *open_(void) { struct Library *b = OpenLibrary("bsdsocket.library", 4); if (!b) say(S("no bsdsocket.library\n")); return b; }
static void errno_at(struct Library *SocketBase, LONG *where) { struct TagItem t[2] = { { SBTM_SETVAL(SBTC_ERRNOLONGPTR), (IPTR)where }, { TAG_DONE, 0 } }; SocketBaseTagList(t); }
static LONG alive(struct Library *SocketBase, LONG fd) { LONG type = 0; socklen_t l = sizeof type; return getsockopt(fd, SOL_SOCKET, SO_TYPE, &type, &l) ? -1 : type; }
/* the number of a stream socket that is there already, or -1. The numbers are shared with files, so the first one is not 0 */
static LONG left(struct Library *SocketBase) { LONG i; for (i = 0; i < 32; i++) if (alive(SocketBase, i) == SOCK_STREAM) return i; return -1; }
static struct Library *take(const char *who)
{
    struct Library *SocketBase = open_(); struct place *f = place_of('f', FALSE); LONG was = f ? f->err : 0, fd, mine = 0, l;
    if (!SocketBase) return NULL;
    l = left(SocketBase); say(S("%s: base %ix, count %id; "), S(who), S(SocketBase), SocketBase->lib_OpenCnt); if (l >= 0) say(S("SOCKET %id IS OPEN AND NOT MINE"), l); else say(S("no socket yet"));
    fd = socket(AF_INET, SOCK_DGRAM, 0); say(S("; my first one gets number %id"), fd);
    CloseSocket(77);                                                   /* an error, before this program has said where its errno is */
    if (f) say(S("; errno of the program that is gone: %id -> %id"), was, f->err);
    errno_at(SocketBase, &mine); CloseSocket(77); say(S("; mine %id\n"), mine);
    if (fd >= 0) CloseSocket(fd);
    return SocketBase;
}
static LONG forgetful(BOOL tidy)
{
    struct Library *SocketBase = open_(); struct place *f = place_of('f', TRUE); LONG fd; if (!SocketBase || !f) return 20;
    f->err = 0; errno_at(SocketBase, &f->err); fd = socket(AF_INET, SOCK_STREAM, 0); CloseSocket(99);
    say(S("%s: base %ix, count %id, socket %id, errno %id\n"), S(tidy ? "tidy" : "forgetful"), S(SocketBase), SocketBase->lib_OpenCnt, fd, f->err); f->err = 0;
    if (tidy) { CloseSocket(fd); CloseLibrary(SocketBase); }
    return 0;
}
static struct Task *parent, *volatile dead; static struct Library *volatile dead_base; static volatile LONG what; static volatile ULONG count; static volatile LONG sock;
static AROS_UFH3(void, child, AROS_UFHA(STRPTR, a, A0), AROS_UFHA(ULONG, l, D0), AROS_UFHA(struct ExecBase *, S, A6))
{
    AROS_USERFUNC_INIT struct Library *SocketBase = OpenLibrary("bsdsocket.library", 4);
    dead = FindTask(NULL); dead_base = SocketBase; count = SocketBase ? SocketBase->lib_OpenCnt : 0;
    if (SocketBase) { sock = left(SocketBase); if (what == 1) socket(AF_INET, SOCK_STREAM, 0); else CloseLibrary(SocketBase); }
    Forbid(); Signal(parent, SIGBREAKF_CTRL_F); AROS_USERFUNC_EXIT      /* Forbid() until the process is gone */
}
static BOOL one(LONG w) { struct TagItem t[] = { { NP_Entry, (IPTR)child }, { NP_Name, (IPTR)"sockrun child" }, { TAG_DONE, 0 } }; what = w; if (!CreateNewProc(t)) return FALSE; Wait(SIGBREAKF_CTRL_F); Delay(2); return TRUE; }
static LONG run(char *args, ULONG length)
{
    struct Library *SocketBase, *b; LONG own = 0, fd; ULONG i;
    switch (args[0]) {
    case 'f': return forgetful(FALSE);
    case 'g': return forgetful(TRUE);
    case 't': b = take("next program"); if (b) CloseLibrary(b); return 0;
    case 'w': b = take("clean up"); if (b) { if (b->lib_OpenCnt > 1) CloseLibrary(b); CloseLibrary(b); } return 0;
    case 'n': case 's':
        if (!(SocketBase = open_())) return 20;
        errno_at(SocketBase, &own); fd = socket(AF_INET, SOCK_STREAM, 0); CloseSocket(99); say(S("outer: base %ix, count %id, socket %id, errno %id\n"), S(SocketBase), SocketBase->lib_OpenCnt, fd, own);
        if (args[0] == 's') SystemTags("C:sockrun t", TAG_DONE);
        else { BPTR seg = LoadSeg("C:sockrun"); if (!seg) return 20; RunCommand(seg, 65536, "t\n", 2); UnLoadSeg(seg); }
        own = 0; CloseSocket(99); say(S("outer again: errno %id (9 is right); my socket %s\n"), own, S(alive(SocketBase, fd) == SOCK_STREAM ? "is there" : "IS GONE"));
        CloseSocket(fd); CloseLibrary(SocketBase); return 0;
    case 'r': {
        struct Task *first; struct Library *fb; parent = FindTask(NULL); SetSignal(0, SIGBREAKF_CTRL_F);
        if (!one(1)) return 20; first = dead; fb = dead_base; say(S("first process: task %ix, base %ix; it forgot the base and ended\n"), S(first), S(fb));
        for (i = 1; i <= 200; i++) { if (!one(2)) return 20; if (dead == first) break; }
        if (dead != first) { say(S("no other of 200 processes had that address: NOTHING SHOWN\n")); return 5; }
        say(S("process %id has the same address: base %ix, count %id, open socket %id (-1: none): %s\n"), i, S(dead_base), count, sock, S(dead_base == fb && count > 1 ? "IT WAS GIVEN THE BASE OF THE DEAD ONE" : "a base of its own")); return 0; }
    }
    return 20;
}
