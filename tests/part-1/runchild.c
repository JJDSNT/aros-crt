/* A C program. MIT licence.  usage: runchild r|e|n ADDRESS   return, exit(), a program inside */
#include <utility/hooks.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/task.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "runshared.h"
int main(int argc, char **argv)
{
    struct shared *sh = (struct shared *)(IPTR)strtoull(argv[2], NULL, 16); APTR TaskResBase = OpenResource("task.resource");
    if (*argv[1] == 'n') {
        char args[40]; APTR mine; enter(&sh->two, sh, TaskResBase); mine = CurrentTaskContext(FALSE);
        sprintf(args, "r %lx\n", (unsigned long)(IPTR)sh); sh->inner_rc = RunCommand(sh->inner, 65536, args, strlen(args));
        return CurrentTaskContext(FALSE) == mine && sh->one.end == 1 && !sh->two.end ? 5 : 6;
    }
    enter(&sh->one, sh, TaskResBase);
    if (*argv[1] == 'e') exit(5);
    return 5;
}
