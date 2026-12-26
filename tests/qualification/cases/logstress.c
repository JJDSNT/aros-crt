/* Original project material, MIT licence.
 * Checks the instrument, not AROS: logstress NAME LINES writes numbered records
 * to SYS:out/prog.log. Several are started at once. See log.h. */
#include <proto/dos.h>
#include <stdlib.h>
#include "log.h"
int main(int argc, char **argv)
{
    int i, n = argc > 2 ? atoi(argv[2]) : 0;
    char path[48] = "SYS:out/sig-"; char *q = path + 12, *p = argv[1]; BPTR f;
    for (i = 0; i < n; i++) { IPTR a[2] = { (IPTR)argv[1], i }; append_("SYS:out/prog.log", "line %s %p end\n", a); }
    while ((*q++ = *p++)) ;
    if ((f = Open((CONST_STRPTR)path, MODE_NEWFILE))) Close(f);
    return 0;
}
