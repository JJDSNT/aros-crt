/* Original project material, MIT licence.
 *
 * Where errno lies, and what is in it, when a program runs another copy of itself with RunCommand().
 *   errwho 1    runs errwho 2, and looks before and after
 * Right: after the inner program both the place and the value are those of before.
 */
#include <proto/exec.h>
#include <proto/dos.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    int me = argc > 1 ? atoi(argv[1]) : 1, *place, found;
    BPTR code = me < 2 ? LoadSeg((CONST_STRPTR)"PROGDIR:errwho") : BNULL;

    printf("%d begins: place %p value %d\n", me, (void *)&errno, errno); fflush(stdout);
    errno = 70 + me; place = &errno;
    if (me < 2) {
        if (!code) { printf("NO CODE\n"); return 20; }
        RunCommand(code, 65536, (STRPTR)"2\n", 2);
        found = errno;
        printf("1 again: place %p value %d, in the old place %d: %s\n", (void *)&errno, found, *place, &errno == place && found == 71 ? "right" : "WRONG");
        UnLoadSeg(code);
    } else printf("2 ends:   place %p value %d\n", (void *)&errno, errno);
    return 0;
}
