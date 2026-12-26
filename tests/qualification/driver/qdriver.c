/* Original project material, MIT licence.
 *
 * Carries out a script of steps. It uses no C library itself, so that nothing
 * it does depends on what is tested. It runs programs as the Shell does: same
 * process, equal stacks, code loaded beforehand.
 *
 *   qdriver SCRIPT          log: SYS:out/driver.log
 *
 * Steps, one in a line; paths have no spaces:
 *   log NAME                log to SYS:out/NAME.log instead; first line
 *   keep FILE PROG ARGS     run, output to FILE, which stays open to the end
 *   shut FILE PROG ARGS     run, output to FILE, closed when the program ends
 *   into FILE PROG ARGS     run, output to a FILE that "keep" has opened
 *   loop N WARM PROG ARGS   WARM runs, then N runs; bytes missing after the N
 *   mem LABEL               free memory
 *   loaded LIBRARY LABEL    is it in memory?
 *   unload LIBRARY          as the system does when memory is short
 *   pending FILE            open FILE, leave 5 bytes in its buffer
 *   psize LABEL             size of that file on the disk
 *   pflush                  its owner writes the bytes
 *   prot FILE LABEL         protection bits
 *   serve LIBRARY TICKS     keep LIBRARY open so long
 *   wait TICKS
 *   signal NAME, await NAME a file SYS:out/sig-NAME; waits 20 s at most
 *   openclose LIBRARY       this process uses a library
 *   cd PATH, dir LABEL      this process's directory: set (never undone), tell
 *   outp LABEL              its standard output
 *   own KIB, check          own memory, blocks of 512 bytes, all zero; count
 *                           the bytes that somebody has changed. In ARGS,
 *                           @own is the address of one block
 *   third PROG ARGS         run, output to the file of "pending"
 *
 * Numbers are written with %p, hexadecimal: %ld takes only 32 bits of an
 * argument of dos.library's formats on a 64-bit system.
 * Results are facts, never verdicts. Lines that begin with "record" describe
 * internal circumstances; the judge must not use them for a verdict.
 */
#include <aros/asmcall.h>
#include <dos/dosextens.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/dos.h>

#define S(x) ((CONST_STRPTR)(x))
#define MAXSTEPS 40
#define LINE 240       /* a longer step is an unknown step, and stops the run */
#define STACK 65536
#define LOG(...) do { IPTR a_[] = { __VA_ARGS__ }; \
    VFPrintf(d->log, S((char *)a_[0]), (RAWARG)(a_ + 1)); Flush(d->log); } while (0)

struct data {
    char line[MAXSTEPS][LINE];
    BPTR code[MAXSTEPS], kept[MAXSTEPS];
    char *keptname[MAXSTEPS];
    BPTR log, pending, last;      /* last: address of the last closed output */
    char *pendingname;
    UBYTE **own;
    UBYTE *place;                 /* where the library of the last "loaded" was */
    LONG blocks;
};

static int perform(struct ExecBase *SysBase, struct DosLibrary *DOSBase, char *script);

__startup AROS_PROCH(Start, argstr, argsize, SysBase)
{
    AROS_PROCFUNC_INIT
    struct DosLibrary *DOSBase = (struct DosLibrary *)OpenLibrary(S("dos.library"), 0);
    char script[128];
    int rc, i;
    for (i = 0; i < 127 && i < argsize && argstr[i] && argstr[i] != '\n' && argstr[i] != ' '; i++) script[i] = argstr[i];
    script[i] = 0;
    rc = perform(SysBase, DOSBase, script);
    CloseLibrary((struct Library *)DOSBase);
    return rc;
    AROS_PROCFUNC_EXIT
}

static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static LONG number(const char *s) { LONG n = 0; while (*s >= '0' && *s <= '9') n = n * 10 + *s++ - '0'; return n; }

/* Cuts the first word off *rest. */
static char *word(char **rest)
{
    char *w = *rest, *p = w;
    while (*p && *p != ' ') p++;
    if (*p) *p++ = 0;
    *rest = p;
    return w;
}

static BPTR load(struct DosLibrary *DOSBase, const char *program)
{
    char path[48], *p = path;
    const char *q;
    for (q = "C:"; *q;) *p++ = *q++;
    while (*program && p < path + 46) *p++ = *program++;
    *p = 0;
    return LoadSeg(S(path));
}

static LONG run(struct ExecBase *SysBase, struct DosLibrary *DOSBase, struct data *d, BPTR code, const char *args)
{
    char line[LINE + 20], *p = line;
    while (*args) {
        if (d->own && args[0] == '@' && args[1] == 'o' && args[2] == 'w' && args[3] == 'n') {
            IPTR a = (IPTR)d->own[d->blocks / 2], k;
            for (k = 0; k < 2 * sizeof a; k++) *p++ = "0123456789abcdef"[(a >> (8 * sizeof a - 4 - 4 * k)) & 15];
            args += 4;
        } else *p++ = *args++;
    }
    *p++ = '\n'; *p = 0;
    return RunCommand(code, STACK, (STRPTR)line, p - line);
}

static int inmemory(struct ExecBase *SysBase, const char *library, BOOL unload)
{
    struct Library *l;
    int found;
    Forbid();
    l = (struct Library *)FindName(&SysBase->LibList, S(library));
    found = l != NULL;
    if (l && unload && !l->lib_OpenCnt) RemLibrary(l);
    Permit();
    return found;
}

static LONG examine(struct DosLibrary *DOSBase, const char *path, LONG *protection)
{
    struct FileInfoBlock *f = AllocDosObject(DOS_FIB, NULL);
    BPTR l = Lock(S(path), SHARED_LOCK);
    LONG n = -1;
    if (f && l && Examine(l, f)) { n = f->fib_Size; if (protection) *protection = f->fib_Protection; }
    if (l) UnLock(l);
    if (f) FreeDosObject(DOS_FIB, f);
    return n;
}

static int perform(struct ExecBase *SysBase, struct DosLibrary *DOSBase, char *script)
{
    struct data *d = AllocVec(sizeof *d, MEMF_ANY | MEMF_CLEAR);
    BPTR f = Open(S(script), MODE_OLDFILE);
    int i, steps = 0, kept = 0;
    char logname[48] = "SYS:out/driver.log";

    if (!d || !f) return 20;
    while (steps < MAXSTEPS && FGets(f, (STRPTR)d->line[steps], LINE - 2)) {
        char *p = d->line[steps];
        while (*p && *p != '\n') p++;
        *p = 0;
        if (d->line[steps][0] && d->line[steps][0] != '#') steps++;
    }
    Close(f);
    if (d->line[0][0] == 'l' && d->line[0][1] == 'o' && d->line[0][2] == 'g' && d->line[0][3] == ' ') {
        char *p = logname + 8;
        const char *q;
        for (q = d->line[0] + 4; *q && p < logname + 40; ) *p++ = *q++;
        for (q = ".log"; (*p++ = *q++); ) ;
    }
    if (!(d->log = Open(S(logname), MODE_NEWFILE))) return 20;

    /* All code first: equal stacks then lie at equal places. */
    for (i = 0; i < steps; i++) {
        char copy[LINE], *p = copy, *q = d->line[i], *verb;
        while ((*p++ = *q++));
        p = copy; verb = word(&p);
        if (same(verb, "loop")) { word(&p); word(&p); }
        else if (same(verb, "keep") || same(verb, "shut") || same(verb, "into")) word(&p);
        else if (!same(verb, "third")) continue;
        if (!(d->code[i] = load(DOSBase, word(&p)))) { LOG((IPTR)"error no program in step %p\n", (IPTR)i); goto end; }
    }

    for (i = 0; i < steps; i++) {
        char *rest = d->line[i], *verb = word(&rest);
        if (same(verb, "log")) continue;
        else if (same(verb, "keep") || same(verb, "shut") || same(verb, "into")) {
            char *name = word(&rest), *program = word(&rest);
            BPTR out = BNULL, old;
            int k;
            LONG rc;
            if (same(verb, "into")) { for (k = 0; k < kept; k++) if (same(d->keptname[k], name)) out = d->kept[k]; }
            else out = Open(S(name), MODE_NEWFILE);
            if (!out) { LOG((IPTR)"error no output in step %p\n", (IPTR)i); goto end; }
            old = SelectOutput(out);
            rc = run(SysBase, DOSBase, d, d->code[i], rest);
            SelectOutput(old);
            if (same(verb, "keep")) { d->kept[kept] = out; d->keptname[kept++] = name; }
            if (same(verb, "shut")) { d->last = out; Close(out); }
            LOG((IPTR)"ran %s rc %p\n", (IPTR)program, (IPTR)rc);
        } else if (same(verb, "loop")) {
            LONG n = number(word(&rest)), warm = number(word(&rest)), k;
            IPTR before = 0, after, failed = 0;
            word(&rest);
            Delay(100);
            for (k = 0; k < n + warm; k++) {
                if (k == warm) before = AvailMem(MEMF_ANY);
                if (run(SysBase, DOSBase, d, d->code[i], rest)) failed++;
            }
            after = AvailMem(MEMF_ANY);
            LOG((IPTR)"loop runs %p missing %p\n", (IPTR)n, (IPTR)(before - after));
            LOG((IPTR)"loop failed %p\n", failed);
        } else if (same(verb, "mem")) { Delay(10); LOG((IPTR)"mem %s %p\n", (IPTR)rest, (IPTR)AvailMem(MEMF_ANY)); }
        else if (same(verb, "loaded")) { char *l = word(&rest); UBYTE *p; Forbid(); p = (UBYTE *)FindName(&SysBase->LibList, S(l)); Permit(); if (p) d->place = p; LOG((IPTR)"loaded %s %p\n", (IPTR)rest, inmemory(SysBase, l, FALSE)); }
        else if (same(verb, "unload")) inmemory(SysBase, rest, TRUE);
        else if (same(verb, "cd")) { BPTR l = Lock(S(rest), SHARED_LOCK); if (l) CurrentDir(l); }
        else if (same(verb, "outp")) LOG((IPTR)"output %s %p\n", (IPTR)rest, (IPTR)Output());
        else if (same(verb, "dir")) {
            char where[100] = "none";
            BPTR here = CurrentDir(BNULL); CurrentDir(here);
            if (here) NameFromLock(here, (STRPTR)where, 100);
            LOG((IPTR)"dir %s %s\n", (IPTR)rest, (IPTR)where);
        }
        else if (same(verb, "pending")) {
            /* Tries to get the memory of the handle that was closed last. */
            BPTR other[8] = { BNULL };
            char name[8][48];
            int k, hit = -1;
            for (k = 0; k < 8 && hit < 0; k++) {
                char *p = name[k]; const char *q = rest;
                while (*q && p < name[k] + 45) *p++ = *q++;
                *p++ = '0' + k; *p = 0;
                if ((other[k] = Open(S(name[k]), MODE_NEWFILE)) && other[k] == d->last) hit = k;
            }
            LOG((IPTR)"record handle used again %p\n", hit >= 0);
            if (hit < 0) hit = 0;
            d->pending = other[hit];
            d->pendingname = AllocVec(48, MEMF_ANY);
            for (k = 0; k < 48; k++) d->pendingname[k] = name[hit][k];
            for (k = 0; k < 8; k++) if (other[k] && k != hit) Close(other[k]);
            FPuts(d->pending, S("bytes"));
        } else if (same(verb, "psize")) LOG((IPTR)"psize %s %p\n", (IPTR)rest, (IPTR)examine(DOSBase, d->pendingname, NULL));
        else if (same(verb, "pflush")) Flush(d->pending);
        else if (same(verb, "prot")) {
            char *file = word(&rest);
            LONG protection = 0, size = examine(DOSBase, file, &protection);
            LOG((IPTR)"prot %s size %p bits %p\n", (IPTR)rest, (IPTR)size, (IPTR)(ULONG)protection);
        } else if (same(verb, "serve")) {
            struct Library *l = OpenLibrary(S(word(&rest)), 0);
            LOG((IPTR)"serving %p\n", l != NULL);
            if (l) { Delay(number(rest)); CloseLibrary(l); }
        } else if (same(verb, "third")) {
            BPTR old = SelectOutput(d->pending);
            char *program = word(&rest);
            LONG rc = run(SysBase, DOSBase, d, d->code[i], rest);
            SelectOutput(old);
            LOG((IPTR)"ran %s rc %p\n", (IPTR)program, (IPTR)rc);
        } else if (same(verb, "signal") || same(verb, "await")) {
            char name[48], *p = name;
            const char *q;
            BPTR l = BNULL;
            int k;
            for (q = "SYS:out/sig-"; *q; ) *p++ = *q++;
            for (q = rest; *q && p < name + 46; ) *p++ = *q++;
            *p = 0;
            if (verb[0] == 's') { if ((l = Open(S(name), MODE_NEWFILE))) Close(l); }
            else for (k = 0; k < 200 && !l; k++) if ((l = Lock(S(name), SHARED_LOCK))) UnLock(l); else Delay(5);
            if (!l) { LOG((IPTR)"error %s %s\n", (IPTR)verb, (IPTR)rest); goto end; }
        } else if (same(verb, "openclose")) {
            struct Library *l = OpenLibrary(S(rest), 0);
            LOG((IPTR)"opened %s %p\n", (IPTR)rest, l != NULL);
            if (l) CloseLibrary(l);
        } else if (same(verb, "own")) {
            LONG n = number(rest) * 2, k = 0;
            if ((d->own = AllocVec(n * sizeof(UBYTE *), MEMF_ANY)))
                while (k < n && (d->own[k] = AllocMem(512, MEMF_ANY | MEMF_CLEAR))) k++;
            d->blocks = k;
            LOG((IPTR)"owns %p\n", (IPTR)k);
            for (k = n = 0; k < d->blocks; k++) if (d->place && d->place >= d->own[k] && d->place < d->own[k] + 512) n = 1;
            LOG((IPTR)"owns the place of the library %p\n", (IPTR)n);
        } else if (same(verb, "check")) {
            LONG k, j, changed = 0;
            for (k = 0; k < d->blocks; k++) for (j = 0; j < 512; j++) if (d->own[k][j]) {
                if (!changed++) LOG((IPTR)"record first change: block %p offset %p value %p\n", (IPTR)k, (IPTR)j, (IPTR)d->own[k][j]);
            }
            LOG((IPTR)"changed %p\n", (IPTR)changed);
        } else if (same(verb, "wait")) Delay(number(rest));
        else { LOG((IPTR)"error unknown step %s\n", (IPTR)verb); goto end; }
    }
    LOG((IPTR)"driver ends\n");
end:
    if (d->own) { for (i = 0; i < d->blocks; i++) FreeMem(d->own[i], 512); FreeVec(d->own); }
    if (d->pending) Close(d->pending);
    if (d->pendingname) FreeVec(d->pendingname);
    for (i = 0; i < kept; i++) Close(d->kept[i]);
    for (i = 0; i < steps; i++) if (d->code[i]) UnLoadSeg(d->code[i]);
    Close(d->log);
    FreeVec(d);
    return 0;
}
