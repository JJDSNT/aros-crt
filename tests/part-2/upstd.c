/* Original project material, MIT licence. A copy of number 1, then the program selects another output and calls updatestdio(): does the copy stay with the output it was made of? usage: upstd */
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <proto/dos.h>
int main(void)
{
    int copy, r1, r2; char b[60]; BPTR old, f; copy = dup(1); f = Open("RAM:upstd", MODE_NEWFILE); old = SelectOutput(f); updatestdio();
    r1 = write(copy, "    through the copy of the first\n", 34); r2 = write(1, "    through number 1\n", 21); SelectOutput(old); updatestdio(); Close(f);
    printf("  written %d and %d; the second output has:\n", r1, r2); f = Open("RAM:upstd", MODE_OLDFILE); while (f && FGets(f, b, 60)) printf("  %s", b); if (f) Close(f); return 0;
}
