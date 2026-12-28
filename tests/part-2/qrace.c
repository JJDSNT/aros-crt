/* Original project material, MIT licence. Rule Q under stress: a library closes and opens its C library again and again and takes a block each time; another task frees them at the same time.
 * So the last block goes while the memory is in use, idle, found again, or closing. At the end the library is unloaded in the middle of it.   qrace SECONDS */
#include <stdio.h>
#include <stdlib.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#include <exec/memory.h>
void *volatile LT_base, *volatile LT_code; void light(void);
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
#define N 64
static unsigned char *volatile q[N]; static volatile unsigned in, out; static volatile int stop, gone, bad; static struct Task *me; static struct Library *l;
static unsigned long turns, frees, idle_free;
static int whole(unsigned char *m) { int i; for (i = 0; i < 100; i++) if (m[i] != (unsigned char)(i * 7)) return 0; return 1; }
static void frees_them(void) { while (!stop || out != in) { if (out != in) { unsigned char *m = q[out % N]; if (!whole(m)) bad++; free(m); out++; frees++; } else Delay(1); if (!(frees & 255)) Delay(1); } gone = 1; }
int main(int argc, char **argv)
{
    int s = argc > 1 ? atoi(argv[1]) : 10, round; struct DateStamp a, b; IPTR m0;
    me = FindTask(NULL); Delay(50); 
    for (round = 0; round < 3; round++) {
        Delay(10); m0 = AvailMem(MEMF_ANY); stop = gone = 0; in = out = 0; turns = frees = 0;
        if (!(l = OpenLibrary("givethree.library", 0))) return 20;
        if (!CreateNewProcTags(NP_Entry, (IPTR)frees_them, NP_Name, (IPTR)"qrace", NP_StackSize, 65536, TAG_DONE)) return 20;
        free(CALL(l, 5, void *(*)(int))(0)); free(CALL(l, 5, void *(*)(int))(1));     /* those of the set-up: from now on the memory is empty whenever the other task has caught up */
        DateStamp(&a);
        do {
            if (in - out < N - 1) { unsigned char *m; int size = 100; m = CALL(l, 7, unsigned char *(*)(int))(size); if (m) { q[in % N] = m; in++; } }
            if (turns % 64 == 0) Delay(1);
            if (!CALL(l, 8, int (*)(void))()) { bad++; break; }
            turns++; DateStamp(&b);
        } while ((b.ds_Minute - a.ds_Minute) * 3000 + b.ds_Tick - a.ds_Tick < s * 50 / 3);
        CloseLibrary(l); Forbid(); if (!l->lib_OpenCnt) RemLibrary(l); Permit();       /* with blocks still to be freed */
        stop = 1; while (!gone) Delay(1); Delay(10);
        printf("%lu turns, %lu blocks freed meanwhile, %d wrong; %ld bytes missing\n", turns, frees, bad, (long)(m0 - AvailMem(MEMF_ANY))); fflush(stdout);
    }
    return bad ? 10 : 0;
}
