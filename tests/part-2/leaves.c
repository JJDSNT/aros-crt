/* Original project material, MIT licence. An ordinary C program, linked as usual. Opens stdc and posixc once more itself, and leaves by Exit() */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
int main(int argc, char **argv)
{
    char b[100]; struct Library *volatile a, *volatile c; getcwd(b, 100); printf("%s\n", b);
    a = OpenLibrary("stdc.library", 0); c = OpenLibrary("posixc.library", 0); if (!a || !c) return 20;
    Exit(0); return 0;
}
