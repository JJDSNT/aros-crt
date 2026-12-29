/* Original project material, MIT licence. F113: a library keeps a copy of a client's output. The client ends, but who lent it the output, a script, goes on. docs/slice-4.md
 * usage: living FILE [CLIENT]   a script with its output in FILE runs CLIENT (muse): one that has the copy made, then one in whose call the library writes through it. Then the script is over, and the library writes once more */
#include <stdio.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
int main(int argc, char **argv)
{
    char b[200]; const char *c = argc > 2 ? argv[2] : "muse"; BPTR f = Open("T:living.s", MODE_NEWFILE), in, out; LONG rc;
    sprintf(b, "Echo begin\n%s A k\n%s B l\nEcho end\n", c, c); Write(f, b, strlen(b)); Close(f);
    in = Open("NIL:", MODE_OLDFILE); out = Open(argv[1], MODE_NEWFILE); if (!out) { printf("  no file\n"); return 20; }
    rc = SystemTags("Execute T:living.s", SYS_Input, (IPTR)in, SYS_Output, (IPTR)out, TAG_DONE); printf("  lent handle %lx\n", (long)out); Close(in); Close(out);
    printf("  rc %ld; the script's output:\n", (long)rc); fflush(stdout); f = Open(argv[1], MODE_OLDFILE); while (f && FGets(f, b, 199)) printf("    | %s", b); if (f) Close(f); fflush(stdout);
    sprintf(b, "%s C Kl", c); f = Open("T:next", MODE_NEWFILE); rc = (LONG)(IPTR)Open("T:next2", MODE_NEWFILE); /* they may get its address */ printf("  after its end:\n"); fflush(stdout); SystemTags(b, TAG_DONE);
    f = Open(argv[1], MODE_OLDFILE); rc = 0; while (f && FGets(f, b, 199)) rc++; if (f) Close(f); printf("  the file has %ld lines now\n", (long)rc); return 0;
}
