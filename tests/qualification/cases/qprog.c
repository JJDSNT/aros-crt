/* Original project material, MIT licence.
 *
 * An ordinary C program that does what its arguments say, in their order. It
 * reports through dos.library to SYS:out/prog.log: its own streams may be the
 * part that is damaged.
 *
 *   tag=NAME        first: name in reports
 *   use=LIBRARY     open and close a library
 *   umask=OCTAL     set the umask
 *   line=TEXT       printf() one line
 *   create=FILE     create a file with mode 0666; report umask()
 *   leave=KIB       malloc() and do not free
 *   lose=BYTES      WRONG CASE: take memory from the system, never return it
 *   fail            close(999); report errno
 *   poke=ADDRESS    WRONG CASE: write there
 *   exit            leave by dos.library Exit()
 *   quiet           no report
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <dos/dosextens.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define S(x) ((CONST_STRPTR)(x))
static const char *tag = "?";
static int quiet;
static void * volatile heap;

static void note(const char *format, IPTR a, IPTR b)
{
    IPTR args[3] = { (IPTR)tag, a, b };
    BPTR f;
    if (quiet || !(f = Open(S("SYS:out/prog.log"), MODE_READWRITE))) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}

int main(int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; i++) if (!strcmp(argv[i], "quiet")) quiet = 1;
    for (i = 1; i < argc; i++) {
        char *v = strchr(argv[i], '=');
        if (v) *v++ = 0;
        if (!strcmp(argv[i], "tag") && v) {
            struct Process *me = (struct Process *)FindTask(NULL);
            tag = v;
            note("begin %s\n", 0, 0);
            note("record %s task %p stack %p\n", (IPTR)me, (IPTR)me->pr_ReturnAddr);
        } else if (!strcmp(argv[i], "use") && v) {
            struct Library *l = OpenLibrary(S(v), 0);
            note("used %s %p\n", l != NULL, 0);
            if (l) CloseLibrary(l);
        } else if (!strcmp(argv[i], "umask") && v) umask(strtol(v, NULL, 8));
        else if (!strcmp(argv[i], "line") && v) printf("%s\n", v);
        else if (!strcmp(argv[i], "create") && v) {
            mode_t m = umask(0);
            int fd;
            umask(m);
            fd = open(v, O_CREAT | O_WRONLY | O_TRUNC, 0666);
            note("created %s ok %p umask %p\n", fd >= 0, m);
            if (fd >= 0) close(fd);
        } else if (!strcmp(argv[i], "leave") && v) {
            size_t n = (size_t)atoi(v) * 1024;
            if ((heap = malloc(n))) memset((void *)heap, 1, n);
            note("left %s %p\n", heap != NULL, 0);
        } else if (!strcmp(argv[i], "lose") && v) {
            heap = AllocMem(atoi(v), MEMF_ANY);
            note("left %s %p\n", heap != NULL, 0);
        } else if (!strcmp(argv[i], "fail")) {
            int r, e;
            errno = 0; r = close(999); e = errno;
            note("failed %s %p errno %p\n", r == -1, e);
        } else if (!strcmp(argv[i], "poke") && v) *(volatile ULONG *)strtoul(v, NULL, 16) = 0x12345678;
        else if (!strcmp(argv[i], "exit")) Exit(0);
    }
    note("end %s\n", 0, 0);
    return 0;
}
