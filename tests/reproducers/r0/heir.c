/* Original project material, MIT licence.
 *
 * What does a retained POSIXC base do to files that are not its own?
 *
 *   heir MODE LIBRARY       (LIBRARY "none" is the control)
 *     flush  the first program writes to a file and retains its base; the file
 *            is closed, and the driver opens another one, which normally gets
 *            the same FileHandle memory, and leaves 5 bytes in its buffer.
 *            Then the retaining library is expunged. Those bytes may reach
 *            the disk only when the driver says so.
 *     umask  the first program sets umask 077; the second creates a file with
 *            mode 0666. Expected: the default umask, thus group may read.
 *     vfork  the second program calls vfork(); the child ends with _exit(7)
 *            after it changed its umask and closed its descriptor, and no
 *            exec. Expected: exit code 7, the parent's descriptor and umask
 *            as before.
 *
 * The driver runs the programs as the Shell does (RunCommand(), same process,
 * equal stacks, code loaded beforehand). It uses no C library function itself.
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <exec/execbase.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <libraries/posixc.h>

#define SAY(...) do { Printf(__VA_ARGS__); Flush(Output()); } while (0)
#define S(x) ((CONST_STRPTR)(x))

static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }

static void hold(const char *library)
{
    struct Library *l;
    if (!same(library, "none") && (l = OpenLibrary(S(library), 0))) CloseLibrary(l);
}

static LONG size(const char *path, LONG *protection)
{
    struct FileInfoBlock *f = AllocDosObject(DOS_FIB, NULL);
    BPTR l = Lock(S(path), SHARED_LOCK);
    LONG n = -1;
    if (f && l && Examine(l, f)) { n = f->fib_Size; if (protection) *protection = f->fib_Protection; }
    if (l) UnLock(l);
    if (f) FreeDosObject(DOS_FIB, f);
    return n;
}

/* Every number as %p: %ld takes 32 bits from the array. */
/* The programs that the driver runs. Their results go to SYS:out/heir.log by
   dos.library: their stdout may be the damaged part. */
static void note(const char *format, IPTR a, IPTR b)
{
    BPTR f = Open(S("SYS:out/heir.log"), MODE_READWRITE);
    IPTR args[2] = { a, b };
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}

static int program(const char *role, const char *library)
{
    int fd, i, status = -1;
    pid_t pid;

    note("  program %s: posixc base %p\n", (IPTR)role, (IPTR)__aros_getbase_PosixCBase());
    if (same(role, "first")) {
        umask(077);
        write(1, "first\n", 6);
        hold(library);
    } else if (same(role, "create")) {
        fd = open("SYS:out/created.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
        note("  program create: open %p, umask %p\n", fd, (IPTR)umask(022));
        if (fd >= 0) close(fd);
    } else if (same(role, "vfork")) {
        fd = open("SYS:out/forked.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
        pid = vfork();
        if (pid == 0) { umask(0111); close(fd); _exit(7); }
        note("  program vfork: pid %p, open %p\n", pid, fd);
        pid = waitpid(pid, &status, 0);
        note("  program vfork: waitpid %p, exit code %p\n", pid, WIFEXITED(status) ? WEXITSTATUS(status) : 0xbad);
        i = write(fd, "after\n", 6);
        note("  program vfork: write %p, close %p (the child closed its copy)\n", (IPTR)i, (IPTR)close(fd));
        note("  program vfork: umask %p (the child set 49)\n", umask(022), 0);
    }
    return 0;
}

static void run(BPTR code, const char *role, const char *library, BPTR out)
{
    char line[80], *p = line;
    const char *q;
    BPTR old = SelectOutput(out);
    LONG rc;
    for (q = "program "; *q;) *p++ = *q++;
    for (q = role; *q;) *p++ = *q++;
    *p++ = ' ';
    for (q = library; *q;) *p++ = *q++;
    *p++ = '\n'; *p = 0;
    rc = RunCommand(code, 65536, (STRPTR)line, p - line);
    SelectOutput(old);
    SAY("program %s ended with %ld\n", (IPTR)role, (IPTR)rc);
}

int main(int argc, char **argv)
{
    const char *mode, *library;
    BPTR code[2], out, other[8] = { BNULL };
    LONG before, after, protection = 0;
    int i, hit = -1;

    if (argc == 4) return program(argv[2], argv[3]);
    if (argc != 3) return 20;
    mode = argv[1]; library = argv[2];
    for (i = 0; i < 2; i++) if (!(code[i] = LoadSeg(S("C:heir")))) return 20;

    if (!(out = Open(S("SYS:out/first.txt"), MODE_NEWFILE))) return 20;
    run(code[0], "first", library, out);
    Close(out);

    if (same(mode, "flush")) {
        static const char *names[8] = { "SYS:out/o0", "SYS:out/o1", "SYS:out/o2", "SYS:out/o3", "SYS:out/o4", "SYS:out/o5", "SYS:out/o6", "SYS:out/o7" };
        struct Library *l;
        for (i = 0; i < 8 && hit < 0; i++) if ((other[i] = Open(S(names[i]), MODE_NEWFILE)) == out) hit = i;
        if (hit < 0) { SAY("RESULT flush %s: N/A, the handle was not reused\n", (IPTR)library); hit = 0; }
        FPuts(other[hit], S("bytes"));
        before = size(names[hit], NULL);
        if (!same(library, "none")) {
            Forbid();
            if ((l = (struct Library *)FindName(&SysBase->LibList, S(library))) && !l->lib_OpenCnt) RemLibrary(l);
            Permit();
            Delay(25);
        }
        after = size(names[hit], NULL);
        SAY("RESULT flush %s: handle %p reused %p, %ld bytes on the disk before the expunge, %ld after: ", (IPTR)library, (IPTR)out, (IPTR)other[hit], (IPTR)before, (IPTR)after);
        SAY(after == before ? "ok\n" : "A FOREIGN HANDLE WAS FLUSHED\n");
        for (i = 0; i < 8; i++) if (other[i]) Close(other[i]);
    } else if (same(mode, "umask")) {
        if (!(out = Open(S("SYS:out/second.txt"), MODE_NEWFILE))) return 20;
        run(code[1], "create", library, out);
        Close(out);
        after = size("SYS:out/created.txt", &protection);
        SAY("RESULT umask %s: size %ld protection %08lx: group %s\n", (IPTR)library, (IPTR)after, (IPTR)protection,
            (IPTR)(protection & FIBF_GRP_READ ? "may read" : "MAY NOT READ"));
    } else {
        if (!(out = Open(S("SYS:out/second.txt"), MODE_NEWFILE))) return 20;
        run(code[1], "vfork", library, out);
        Close(out);
        SAY("RESULT vfork %s: ended, forked.txt has %ld bytes\n", (IPTR)library, (IPTR)size("SYS:out/forked.txt", NULL));
    }
    return 0;
}
