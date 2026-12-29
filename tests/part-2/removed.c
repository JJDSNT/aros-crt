/* Original project material, MIT licence. An ordinary C program that another one removes; run by reap.c. usage: removed HOW ADDRESS
 *   wait    has memory, an open file with output that was not written yet; waits.   dir: has changed its directory as well
 *   nest    runs itself with "wait" inside.   self: RemTask(NULL).   thread: a thread of it works on for 2 s, and says in T:thread.txt how it went
 *   heap    malloc() and free() without pause.   files: fopen(), fprintf(), fclose() without pause
 *   give    memory of malloc(), which the one that removes it goes on using */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include "reap.h"
static struct Shared *s;
static void *works(void *data)
{
    int i, k, bad = 0; char *m; FILE *f; BPTR o;
    for (i = 0; i < 100; i++) {
        if (!(m = malloc(3000))) { bad++; continue; } memset(m, i, 3000);
        if (!(f = fopen("T:thread.tmp", "w"))) bad++; else { fprintf(f, "%d", i); if (fclose(f)) bad++; }
        Delay(1); for (k = 0; k < 3000; k++) if (m[k] != (char)i) { bad++; break; } free(m); }
    if ((o = Open("T:thread.txt", MODE_NEWFILE))) { FPrintf(o, "%s the thread worked on: %ld turns, %ld bad\n", bad ? "NOT" : "ok ", (long)i, (long)bad); Close(o); }
    return NULL;
}
static void ready(void) { s->victim = FindTask(NULL); Signal(s->remover, SIGBREAKF_CTRL_E); }
int main(int argc, char **argv)
{
    char *how = argv[1], *m; FILE *f; unsigned i = 0; if (argc < 3) return 20; s = (struct Shared *)strtoul(argv[2], NULL, 0);
    if (!strcmp(how, "nest")) { char a[60]; BPTR seg = LoadSeg("C:removed"); m = malloc(50000); sprintf(a, "wait %s\n", argv[2]); RunCommand(seg, 65536, a, strlen(a)); return 0; }
    if (!strcmp(how, "alone")) { char *p[64] = { 0 }; int n; for (n = 0; n < 3000000; n++, i = i * 1103515245 + 12345) { unsigned k = (i >> 16) & 63; free(p[k]); if ((p[k] = malloc(16 + ((i >> 8) & 4095)))) p[k][0] = 1; } puts("alone: ok"); return 0; }
    if (!strcmp(how, "heap")) { char *p[64] = { 0 }; ready(); for (;; i = i * 1103515245 + 12345) { unsigned k = (i >> 16) & 63; free(p[k]); if ((p[k] = malloc(16 + ((i >> 8) & 4095)))) p[k][0] = 1; } }
    if (!strcmp(how, "files")) { ready(); for (;;) if ((f = fopen("T:busy.tmp", "w"))) { fprintf(f, "%d", ++i); fclose(f); } }
    m = malloc(100000); if (!m || !(f = fopen("T:open.tmp", "w"))) return 20; memset(m, 7, 100000); fprintf(f, "not yet written");
    if (!strcmp(how, "dir")) chdir("SYS:C"); if (!strcmp(how, "give")) s->given = m;
    if (!strcmp(how, "thread")) { pthread_t t; pthread_create(&t, NULL, works, NULL); Delay(5); }
    ready(); if (!strcmp(how, "self")) { Delay(2); RemTask(NULL); } for (;;) Wait(0);
}
