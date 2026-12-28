/* Original project material, MIT licence. Step 3 of part 2: a program leaves by Exit() with text in the buffers of its files.
 *   lfile leave | end   writes three files: text, fflush(), more text without. "end" leaves by return.   With -DSTDCIO the streams are those of stdcio
 *   lfile check leave | end   says what is in each, and whether it can be deleted, which it can only if nobody has it open */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
#ifdef __mc68000
extern struct DosLibrary *DOSBase;
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#else
#define LEAVE() Exit(0)
#endif
int main(int argc, char **argv)
{
    char name[20], b[80], w = argc > 2 ? argv[2][0] : argc > 1 ? argv[1][0] : 'l'; int i;
    if (argc > 1 && argv[1][0] == 'c') {
        for (i = 0; i < 3; i++) { BPTR f; LONG n = 0; sprintf(name, "T:lf%c%d", w, i); if ((f = Open(name, MODE_OLDFILE))) { n = Read(f, b, 79); Close(f); } b[n > 0 ? n : 0] = 0; for (n = 0; b[n]; n++) if (b[n] == '\n') b[n] = ' ';
            printf("file %d: \"%s\", %s\n", i, f ? b : "can not be opened", DeleteFile(name) ? "deleted" : "in use, can not be deleted"); }
        return 0; }
    for (i = 0; i < 2; i++) { FILE *f; sprintf(name, "T:lf%c%d", w, i); if (!(f = fopen(name, "w"))) return 20; fputs("flushed\n", f); fflush(f); fputs("not flushed\n", f); }
    sprintf(name, "T:lf%c2", w); { int d = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0666), e; FILE *f; if (d < 0) return 20; write(d, "write\n", 6); e = dup(d); f = fdopen(e, "w"); if (f) fputs("stream over a copy\n", f); }
    printf("text on the output of the Shell, without an end of the line"); if (argc > 1 && argv[1][0] == 'e') return 0; LEAVE(); return 0;
}
