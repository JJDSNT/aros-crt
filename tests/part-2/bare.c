/* Original project material, MIT licence. Tasks without a program: a plain process, a plain task of exec. docs/slice-4-libraries.md
 *   bare p  a plain process of the program calls its functions of C     bare t  a plain task does     bare M  a plain process has a library make a block, gives it to the program and ends; library unloaded
 *   bare q  as M, but by pthread_create()     bare s  a plain process lets the library throw and catch */
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exec/memory.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
struct Library *CendBase; IPTR Do(int what, int n);
static struct Task *me; static volatile int done; static char *volatile block; static FILE *volatile file; static volatile int err; static char how;
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, "cend.library"); Permit(); return l; }
static int unload(void) { int i; struct Library *l; for (i = 0; i < 50 && there(); i++) { Forbid(); if ((l = there()) && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there()) Delay(1); } return !there(); }
static void churn(void) { static APTR a[300]; int i; for (i = 0; i < 300; i++) if ((a[i] = AllocMem(i % 2 ? 1040 : 5200, MEMF_ANY))) memset(a[i], 0xAA, i % 2 ? 1040 : 5200); for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], i % 2 ? 1040 : 5200); }
static void body(void)
{
    if (how == 'p' || how == 't') { errno = 5; if ((block = malloc(1000))) memset(block, 7, 1000); if (how == 'p' && (file = fopen("T:bare", "w"))) fputs("from the process, ", file); err = errno; }
    if (how == 'M' || how == 'q') block = (char *)Do('M', 1000);
    if (how == 's') err = Do('t', 0);
    done = 1; Signal(me, SIGBREAKF_CTRL_F);
}
static void *thread(void *a) { body(); return NULL; }
int main(int argc, char **argv)
{
    pthread_t t; int i, ok = 1; char b[80]; struct Task *task; how = argv[1][0]; me = FindTask(NULL); errno = 0; SetSignal(0, SIGBREAKF_CTRL_F);
    if (strchr("Mqs", how) && !(CendBase = OpenLibrary("cend.library", 0))) { printf("no library\n"); return 20; }
    if (how == 't') { task = AllocMem(sizeof(*task), MEMF_PUBLIC | MEMF_CLEAR); task->tc_SPLower = AllocMem(60000, MEMF_ANY); task->tc_SPUpper = (char *)task->tc_SPLower + 60000; task->tc_SPReg = (char *)task->tc_SPUpper - 64; task->tc_Node.ln_Name = "bare task"; NewAddTask(task, body, NULL, NULL); }
    else if (how == 'q') pthread_create(&t, NULL, thread, NULL);
    else CreateNewProcTags(NP_Entry, (IPTR)body, NP_StackSize, 100000, NP_Name, (IPTR)"bare process", TAG_DONE);
    for (i = 0; i < 100 && !done; i++) Delay(2);
    if (how == 'q') pthread_join(t, NULL);
    Delay(20); if (!done) { printf("   %c: DID NOT COME BACK\n", how); return 10; }
    if (how == 's') { printf("   s: caught %d\n", err); CloseLibrary(CendBase); return 0; }
    if (how == 'M' || how == 'q') { CloseLibrary(CendBase); printf("   %c: unloaded %s, ", how, unload() ? "yes" : "NO"); churn(); for (i = 0; i < 1000; i++) if (block[i] != (char)(i * 7)) ok = 0; printf("block %s\n", ok ? "whole" : "LOST"); return 0; }
    churn(); for (i = 0; i < 1000; i++) if (!block || block[i] != 7) ok = 0; printf("   %c: block %s, errno there %d, here %d", how, ok ? "whole" : "LOST", err, errno); if (ok) free(block);
    if (how == 'p') { if (file) { fputs("completed by the program", file); fclose(file); } file = fopen("T:bare", "r"); printf(", file: \"%s\"", file && fgets(b, 80, file) ? b : "NOTHING"); if (file) fclose(file); }
    printf("\n"); return 0;
}
