/* Original project material, MIT licence. An ordinary C program that ends in many ways; run by left.c, starve.c, or itself. usage: exits HOW
 *   end, leave       return, Exit()
 *   closed           closes a library that the startup code had opened, takes its base away, leaves
 *   nest             runs itself with "leave" inside, by RunCommand(), then works on and looks at what it had; ends.  nestl: the same, leaves itself
 *   thread, threadl  a thread works on for 2 s after our end by Exit(), and says in T:thread.txt how it went. threadl: it has ended before
 *   threadc          as thread, and the program had changed its directory with chdir()
 *   race             four threads that end just before, during or after our end
 *   (from Workbench, without arguments: thread)
 * -DCTOR: leaves from a constructor.  -DATEXIT: from an exit function.  -DMISSING: a library is declared that is not there, and may be missing.  -DNEEDED: must not */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <aros/symbolsets.h>
#include <exec/libraries.h>
#include <proto/exec.h>
#include <proto/dos.h>
struct Library *IFFParseBase, *NoSuchBase;
ADD2LIBS("iffparse.library", 0, struct Library *, IFFParseBase)
#ifdef MISSING
ADD2LIBS("no-such.library", -1, struct Library *, NoSuchBase)
#endif
#ifdef NEEDED
ADD2LIBS("no-such.library", 1, struct Library *, NoSuchBase)
#endif
#ifdef CTOR
__attribute__((constructor)) static void early(void) { malloc(100); Exit(0); }
#endif
static void late(void) { Exit(0); }
static volatile int going = 1;
static void *works(void *data)
{
    int i, k, bad = 0; char *m; FILE *f; BPTR o;
    for (i = 0; i < (data ? 5 : 100); i++) {
        if (!(m = malloc(3000))) { bad++; continue; } memset(m, i, 3000);
        errno = 0; if (open("T:not/there", O_RDONLY) != -1 || errno == 0) bad++;
        if (!(f = fopen("T:thread.tmp", "w"))) bad++; else { fprintf(f, "%d", i); if (fclose(f)) bad++; }
        Delay(1); for (k = 0; k < 3000; k++) if (m[k] != (char)i) { bad++; break; } free(m); }
    if (!data && (o = Open("T:thread.txt", MODE_NEWFILE))) { FPrintf(o, "%s the thread worked on: %ld turns, %ld bad\n", bad ? "NOT" : "ok ", (long)i, (long)bad); Close(o); }
    going = 0; return NULL;
}
static void *brief(void *data)
{
    IPTR n = (IPTR)data; char *m = malloc(100 + n * 50); if (m) { m[0] = 1; } if (n % 4) Delay(n % 4); else { volatile long k; for (k = 0; k < (long)(n * 20000); k++); } free(m); return NULL;
}
static int nest(int leaves)
{
    BPTR seg = LoadSeg("C:exits"); char *m = malloc(5000); FILE *f = fopen("T:outer.txt", "w"); int i, k, bad = 0; char b[40];
    if (!seg || !m || !f) return 20; memset(m, 7, 5000); fprintf(f, "before "); chdir("T:"); errno = 77;
    for (i = 0; i < 3; i++) { RunCommand(seg, 65536, "leave\n", 6); if (errno != 77) bad |= 1; }
    UnLoadSeg(seg); for (k = 0; k < 5000; k++) if (m[k] != 7) bad |= 2; free(m); m = malloc(9000); if (!m) bad |= 4; free(m);
    fprintf(f, "after"); if (fclose(f)) bad |= 8; memset(b, 0, 40); if (!(f = fopen("outer.txt", "r")) || !fgets(b, 40, f) || strcmp(b, "before after")) bad |= 16; if (f) fclose(f);
    if (!IFFParseBase || IFFParseBase->lib_OpenCnt < 1) bad |= 32;
    printf("%s outer program after three inner ones that left: %d\n", bad ? "NOT" : "ok ", bad); fflush(stdout); if (leaves) Exit(0); return bad ? 10 : 0;
}
int main(int argc, char **argv)
{
    char *how = argc > 1 ? argv[1] : argc ? "leave" : "thread", d[200]; void *volatile m = malloc(200); getcwd(d, 200); free(m);
    if (!strcmp(how, "end")) return 0;
#ifdef ATEXIT
    atexit(late); return 0;
#endif
    if (!strcmp(how, "closed")) { CloseLibrary(IFFParseBase); IFFParseBase = NULL; }
    if (!strncmp(how, "nest", 4)) return nest(how[4]);
    if (!strncmp(how, "thread", 6)) { pthread_t t; if (how[6] == 'c') chdir("SYS:C"); pthread_create(&t, NULL, works, how[6] == 'l' ? "x" : NULL); if (how[6] == 'l') { pthread_join(t, NULL); } else Delay(5); }
    if (!strcmp(how, "race")) { struct DateStamp d; int i; pthread_t t; DateStamp(&d); for (i = 0; i < 4; i++) pthread_create(&t, NULL, brief, (void *)(IPTR)((d.ds_Tick * 7 + i * 5) % 13)); if (d.ds_Tick % 3) Delay(d.ds_Tick % 3); }
    Exit(0); return 0;
}
