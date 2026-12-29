/* Original project material, MIT licence. The report of 2026-12-29 on #2100: does a program's output arrive after another one had opened a library?
 * usage: shellout TEXT            says who it is, prints TEXT with printf() to its output
 * The opener has to run WITHOUT a redirection, as in the report: a redirected handle is freed, the next one gets its address, and that hides the fault
 *        shellout -o LIBRARY...   opens and closes these libraries, as their first client */
#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
int __get_default_file(int fd, long *fh);
int main(int argc, char **argv)
{
    int i; long fh = 0; struct Library *l, *p;
    if (argc > 2 && !strcmp(argv[1], "-o"))
        for (i = 2; i < argc; i++) { l = OpenLibrary(argv[i], 0); printf("    %s: %s\n", argv[i], l ? "opened" : "NOT OPENED"); if (l) CloseLibrary(l); else return 20; }
    else {
        Forbid(); p = (struct Library *)FindName(&SysBase->LibList, "posixc.library"); i = p ? p->lib_OpenCnt : 0; Permit(); __get_default_file(1, &fh);
        FPrintf(Output(), "    dos: task %lx, posixc opened %ld times, output of dos %lx, of the C library %lx: %s\n", (IPTR)FindTask(NULL), (IPTR)i, (IPTR)Output(), (IPTR)fh, (IPTR)((BPTR)fh == Output() ? "the same" : "ANOTHER")); Flush(Output());
        printf("    printf: %s\n", argc > 1 ? argv[1] : "-");
    }
    return 0;
}
