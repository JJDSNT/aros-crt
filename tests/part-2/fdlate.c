/* Original project material, MIT licence. The authority on file numbers is asked for again in every call. What if it is not there at first, and then is? docs/slice-4-libraries.md
 * The name of fd.library is changed on the disk and it is unloaded; after the test it is put back. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
static void hide(int yes) { if (!Rename(yes ? "LIBS:fd.library" : "LIBS:fd.off", yes ? "LIBS:fd.off" : "LIBS:fd.library")) Printf("   rename: error %ld\n", (IPTR)IoErr()); }
int main(int argc, char **argv)
{
    int n, r, i; struct Library *l;
    if (argc > 1) { hide(argv[1][0] == 'h'); for (i = 0; i < 20; i++) { Forbid(); if ((l = (struct Library *)FindName(&SysBase->LibList, "fd.library")) && !l->lib_OpenCnt) RemLibrary(l); Permit(); Delay(1); } Printf("   fd.library in memory: %s\n", (IPTR)(FindName(&SysBase->LibList, "fd.library") ? "yes" : "no")); return 0; }
    Printf("   at first in memory: %s\n", (IPTR)(FindName(&SysBase->LibList, "fd.library") ? "yes" : "no"));
    n = open("T:fdlate", O_CREAT | O_TRUNC | O_RDWR, 0666); r = write(n, "one\n", 4); Printf("   number %ld, first write %ld\n", (IPTR)n, (IPTR)r);
    hide(0); errno = 0; r = write(n, "two\n", 4); Printf("   fd.library can be found now: second write %ld, errno %ld\n", (IPTR)r, (IPTR)errno);
    errno = 0; r = close(n); Printf("   close %ld, errno %ld\n", (IPTR)r, (IPTR)errno); return 0;
}
