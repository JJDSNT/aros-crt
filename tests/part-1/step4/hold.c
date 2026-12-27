/* Why upstream's random_state_release says FAIL with step 4: whose base of posixc does a library keep, and to what is it bound?
 * Uses randomhold.library of that test, unchanged.   MIT licence.   usage: hold in | after   ("in" opens it, "after" looks when that program has gone) */
#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <exec/execbase.h>
#include <libraries/stdc.h>
#include <libraries/stdcio.h>
#include "randomhold.h"
#include <proto/stdc.h>
extern struct Library *PosixCBase, *StdCBase, *StdCIOBase;
#include <unistd.h>
#include <fcntl.h>
int main(int argc, char **argv)
{
    struct RandomholdBase *h; struct Library *l = NULL; int bad, fd = open("SYS:S", O_RDONLY);     /* so that this program uses posixc */
    if (fd >= 0) close(fd);
    if (argc < 2) return 20;
    if (argv[1][0] == 'i') { l = OpenLibrary("SYS:Developer/Debug/Tests/crt/posix/Libs/randomhold.library", 0); if (!l) { printf("no randomhold.library\n"); return 20; } }
    Forbid(); h = (struct RandomholdBase *)FindName(&SysBase->LibList, "randomhold.library"); Permit(); if (!h) { printf("not loaded\n"); return 20; }
    printf("program: posixc %p stdc %p stdcio %p\n", PosixCBase, StdCBase, StdCIOBase);
    printf("library: posixc %p, bound to stdc %p stdcio %p; when it was set up %p %p\n", h->posixc, h->posixc->StdCBase, h->posixc->StdCIOBase, h->stdc, h->stdcio);
    printf("the library's posixc is %s; its binding %s since\n", (void *)h->posixc == (void *)PosixCBase ? "THE PROGRAM'S" : "its own", h->posixc->StdCBase == h->stdc ? "has not changed" : "has changed");
    /* a base that is open names its library, and has its function table intact */
    bad = strcmp(((struct Library *)h->posixc->StdCBase)->lib_Node.ln_Name, "stdc.library") || strcmp(((struct Library *)h->posixc->StdCIOBase)->lib_Node.ln_Name, "stdcio.library");
    printf("%s what it is bound to is there\n", bad ? "NOT" : "ok"); if (l) CloseLibrary(l); return bad ? 10 : 0;
}
