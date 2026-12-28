/* Original project material, MIT licence. Step 3 of part 2: a program that detaches itself in the old way. It clears cli_Module, starts a process with its own code and leaves by Exit().
 * The process goes on with the C library that the startup code of the program opened.   lres go, then: Type T:lres */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#ifdef __mc68000
extern struct DosLibrary *DOSBase;
#define LEAVE() do { static ULONG room[100]; register APTR d __asm("a6") = DOSBase; register APTR g __asm("a2") = room + 50; register LONG r __asm("d1") = 0; __asm volatile ("jsr %%a6@(-144)" : : "r"(d), "r"(g), "r"(r) : "memory"); } while (0)
#else
#define LEAVE() Exit(0)
#endif
static char *old; static struct Task *maker;
static void goes_on(void)
{
    APTR a[200]; int i, ok; char *m, t[80]; BPTR f; Signal(maker, SIGBREAKF_CTRL_E); Delay(75);
    for (i = 0; i < 200; i++) if ((a[i] = AllocMem(3000 + i * 16, MEMF_ANY))) memset(a[i], 0xEE, 3000); for (i = 0; i < 200; i++) if (a[i]) FreeMem(a[i], 3000 + i * 16);
    ok = !strcmp(old, "from before"); m = malloc(5000); if (m) memset(m, 1, 5000); else ok = 0; free(m); free(old);
    sprintf(t, "%s the detached part goes on with the library that the startup code opened\n", ok ? "ok " : "NOT"); if ((f = Open("T:lres", MODE_NEWFILE))) { Write(f, t, strlen(t)); Close(f); }
}
int main(int argc, char **argv)
{
    old = malloc(20); strcpy(old, "from before"); maker = FindTask(NULL); Cli()->cli_Module = BNULL; SetSignal(0, SIGBREAKF_CTRL_E);
    if (!CreateNewProcTags(NP_Entry, (IPTR)goes_on, NP_Name, (IPTR)"lres", NP_StackSize, 65536, TAG_DONE)) return 20; Wait(SIGBREAKF_CTRL_E); LEAVE(); return 0;
}
