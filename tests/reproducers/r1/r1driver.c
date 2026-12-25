/* Original project material, MIT licence.
 *
 * Drives r1child without using any C library itself, as the Shell does: same
 * task, equal stacks, code loaded beforehand.
 *
 *   r1driver sequence LIBRARY   a program that retains, then two that do not
 *   r1driver nested LIBRARY     three programs inside each other, the innermost retains
 *   r1driver latenested LIBRARY the library is expunged below its first user's successor
 *   r1driver orphan LIBRARY     retained in a nested program whose parent ends;
 *                               a later program expunges the library
 *   r1driver expunge LIBRARY    the driver itself retains the base; a command
 *                               without a C library expunges it (as Avail FLUSH)
 *   r1driver expungecrt LIBRARY the same with a command that has one
 *   r1driver pool LIBRARY       bytes missing after programs that never free;
 *                               LIBRARY "none" does not retain
 *                               After both the driver says which of its storage
 *                               slots still name a base that no longer exists.
 *   r1driver keys N             bytes lost per command that uses a resident
 *                               library with its own libpthread (keyprobe.library)
 *                               First: Run r1driver serve keyprobe.library
 *                               (that task then counts as the initial thread)
 *   r1driver exitonly none      a program that retains nothing leaves by Exit()
 *   r1driver unclosed none      a program opens posixc.library and does not close it
 *   r1driver exitmany N         bytes lost for each program that leaves by Exit()
 *   r1driver exit LIBRARY       the retaining program leaves by dos Exit()
 */
#include <aros/asmcall.h>
#include <dos/dosextens.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>

#define S(x) ((CONST_STRPTR)(x))
static int run_case(struct ExecBase *SysBase, struct DosLibrary *DOSBase, char *line);

__startup AROS_PROCH(Start, argstr, argsize, SysBase)
{
    AROS_PROCFUNC_INIT
    struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary(S("dos.library"), 0);
    char line[128];
    int rc, i;
    for (i = 0; i < 127 && i < argsize && argstr[i] && argstr[i] != '\n'; i++) line[i] = argstr[i];
    line[i] = 0;
    rc = run_case(SysBase, DOSBase, line);
    CloseLibrary((struct Library *)DOSBase);
    return rc;
    AROS_PROCFUNC_EXIT
}

static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
#define SAY(...) do { IPTR a_[] = { __VA_ARGS__ }; VPrintf(S((char *)a_[0]), (RAWARG)(a_ + 1)); Flush(Output()); } while (0)

/* The storage slots are et_Reserved[1], the capacity first. */
static IPTR *slots(struct ExecBase *SysBase) { return FindTask(NULL)->tc_UnionETask.tc_ETask->et_Reserved[1]; }

static ULONG opens(struct ExecBase *SysBase, const char *library)
{
    struct Library *l;
    ULONG n;
    Forbid(); l = (struct Library *)FindName(&SysBase->LibList, S(library)); n = l ? l->lib_OpenCnt : 0; Permit();
    return n;
}

static void flush(struct ExecBase *SysBase, const char *library)
{
    struct Library *l;
    int i;
    APTR block[64];
    Forbid();
    if ((l = (struct Library *)FindName(&SysBase->LibList, S(library))) && !l->lib_OpenCnt) RemLibrary(l);
    Permit();
    /* Freed memory may hold anything: make sure that it does. */
    for (i = 0; i < 64; i++) if ((block[i] = AllocMem(512 + 64 * i, MEMF_ANY))) {
        ULONG k; for (k = 0; k < (512 + 64 * i) / 4; k++) ((ULONG *)block[i])[k] = 0xffffffff; }
    for (i = 0; i < 64; i++) if (block[i]) FreeMem(block[i], 512 + 64 * i);
}

static LONG run(struct ExecBase *SysBase, struct DosLibrary *DOSBase, BPTR *code, const char *role, const char *library)
{
    char line[96], *p = line;
    LONG rc;
    while (*role) *p++ = *role++;
    *p++ = ' ';
    while (*library) *p++ = *library++;
    *p++ = '\n'; *p = 0;
    rc = RunCommand(*code, 65536, (STRPTR)line, p - line);
    return rc;
}

static int run_case(struct ExecBase *SysBase, struct DosLibrary *DOSBase, char *line)
{
    char *mode = line, *library = line;
    BPTR code[12], self;
    struct Library *l;
    IPTR before = 0;
    int i, n = 0;

    while (*library && *library != ' ') library++;
    if (*library) *library++ = 0;
#define RUN(role) run(SysBase, DOSBase, &code[n++], role, library)
    if (same(mode, "serve")) {
        if ((l = OpenLibrary(S(library), 0))) { Delay(50 * 80); CloseLibrary(l); }
        return 0;
    }
    if (same(mode, "flush")) { flush(SysBase, library); return 0; }
    self = LoadSeg(S("C:r1driver"));
    for (i = 0; i < 12; i++) code[i] = LoadSeg(S("C:r1child"));
    if (same(mode, "sequence")) { RUN("hold"); RUN("plain"); RUN("plain"); }
    else if (same(mode, "nested")) { RUN("outer"); RUN("plain"); }
    else if (same(mode, "latenested")) { RUN("hold"); RUN("outerflush"); RUN("plain"); }
    else if (same(mode, "orphan")) { APTR gap[40]; RUN("middle");
        for (i = 0; i < 40; i++) gap[i] = AllocMem(2048 + 512 * i, MEMF_ANY);  /* so that the next bases lie elsewhere */
        RUN("flush"); for (i = 0; i < 40; i++) if (gap[i]) FreeMem(gap[i], 2048 + 512 * i); RUN("plain"); }
    else if (same(mode, "exitonly") || same(mode, "unclosed")) { RUN(mode); RUN("plain"); RUN("plain"); }
    else if (same(mode, "exit")) { RUN("exit"); RUN("plain"); RUN("plain"); }
    else if (same(mode, "expunge") || same(mode, "expungecrt")) {
        IPTR old[8], *now, k, m;
        ULONG c0 = opens(SysBase, "posixc.library"), c1, c2;
        if ((l = OpenLibrary(S(library), 0))) CloseLibrary(l);
        c1 = opens(SysBase, "posixc.library");
        /* the bases that the retention left in this task's slots */
        for (k = 1, m = 0, now = slots(SysBase); now && k < now[0] && m < 8; k++)
            if (now[k] > 65536) old[m++] = k, old[m++] = now[k];
        if (same(mode, "expunge")) run(SysBase, DOSBase, &self, "flush", library);
        else RUN("flush");
        c2 = opens(SysBase, "posixc.library");
        SAY((IPTR)"posixc opens: before %p, retained %p, after the expunge %p\n", c0, c1, c2);
        for (k = 0, now = slots(SysBase); k < m; k += 2) {
            /* aligned, because AllocAbs() rounds the address */
            ULONG *start = (ULONG *)(old[k + 1] & ~(IPTR)31), *block = AllocAbs(512, start);
            BOOL freed = block != NULL;
            if (freed) { ULONG j; for (j = 0; j < 128; j++) start[j] = 0xffffffff; FreeMem(block, 512); }
            SAY((IPTR)"slot %p named %p, whose memory is %s; the slot %s\n", old[k], old[k + 1], (IPTR)(freed ? "free now" : "in use"),
                (IPTR)(now && now[0] > old[k] && now[old[k]] == old[k + 1] ? (freed ? "STILL NAMES IT" : "still names it") : "changed"));
        }
        /* The driver now takes the memory that the slots name for itself. A
           program that writes its errno there writes into foreign memory. */
        {
            ULONG *mine[4]; int hit = 0, held = 0; ULONG j;
            for (k = 0; k < m; k += 2) {
                if ((mine[k / 2] = AllocAbs(32, (APTR)(old[k + 1] & ~(IPTR)31)))) { held++; for (j = 0; j < 8; j++) mine[k / 2][j] = 0; }
            }
            RUN("errno");
            for (k = 0; k < m; k += 2) if (mine[k / 2]) {
                for (j = 0; j < 8; j++) if (mine[k / 2][j] == 0x12345678) hit++;
                FreeMem(mine[k / 2], 32);
            }
            SAY((IPTR)(!held ? "errno test: N/A, the memory is in use\n" : hit ? "errno test: A PROGRAM WROTE ITS ERRNO INTO THE DRIVER'S MEMORY\n" : "errno test: ok\n"));
        }
        SAY((IPTR)"driver opens posixc.library\n");
        if ((l = OpenLibrary(S("posixc.library"), 0))) CloseLibrary(l);
        RUN("plain"); RUN("parent"); RUN("plain");
    } else if (same(mode, "pool")) {
        Delay(100); RUN("leak"); Delay(10); before = AvailMem(MEMF_ANY);
        RUN("holdleak");
        SAY((IPTR)"after the first: %ld KiB missing\n", (IPTR)(LONG)(before - AvailMem(MEMF_ANY)) / 1024);
        for (i = 0; i < 6; i++) { RUN(i == 3 ? "nestleak" : "leak");
            SAY((IPTR)"after %s: %ld KiB missing\n", (IPTR)(i == 3 ? "a parent with a nested command" : "a later one"), (IPTR)(LONG)(before - AvailMem(MEMF_ANY)) / 1024); }
        flush(SysBase, library); Delay(100);
        SAY((IPTR)"after the expunge: %ld KiB missing\n", (IPTR)(LONG)(before - AvailMem(MEMF_ANY)) / 1024);
    } else if (same(mode, "keys") || same(mode, "exitmany")) {
        const char *role = same(mode, "keys") ? "keyquiet" : "exitquiet";
        LONG count = 0;
        while (*library >= '0' && *library <= '9') count = count * 10 + *library++ - '0';
        Delay(100);
        for (i = 0; i < count + 5; i++) {
            if (i == 5) before = AvailMem(MEMF_ANY);
            run(SysBase, DOSBase, &code[0], same(mode, "keys") && (i < 3 || i == count + 4) ? "key" : role, "x");
        }
        SAY((IPTR)"%s: %ld bytes lost per command\n", (IPTR)mode, (IPTR)((LONG)(before - AvailMem(MEMF_ANY)) / count));
        flush(SysBase, "keyprobe.library"); Delay(50);
        SAY((IPTR)"%s: %ld bytes per command after a flush\n", (IPTR)mode, (IPTR)((LONG)(before - AvailMem(MEMF_ANY)) / count));
    }
    for (i = 0; i < 12; i++) if (code[i]) UnLoadSeg(code[i]);
    UnLoadSeg(self);
    SAY((IPTR)"driver ends\n");
    return 0;
}
