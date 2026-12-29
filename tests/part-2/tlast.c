/* Original project material, MIT licence. When does a program end for its state, if a thread still works in its name? usage: tlast r|e|c|p|x|X, then tlast L (shows the log)
 * main() leaves: r return  e exit()  c return, the thread can be cancelled  p pthread_exit()  X Exit() (start it by "after", which keeps the code)      x the THREAD calls exit()
 * The log is written with dos.library alone, each step before it is done */
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
static FILE *s; static int fd; static volatile int left, over, ended; static char *block; static struct Task *me;
static void say(const char *t, long n)
{
    char b[160]; BPTR f = Open("T:tlast.log", MODE_READWRITE); if (!f) return;
    sprintf(b, "    %s %ld\n", t, n); Seek(f, 0, OFFSET_END); Write(f, b, strlen(b)); Close(f);
}
static void bye(void) { say(FindTask(NULL) == me ? "atexit() runs in the program's task; thread done:" : "atexit() runs in ANOTHER task; thread done:", over); ended = 1; }
static void work(const char *who)
{
    char *b; int i, n; say(who, ended);
    say("  stream, 3 is right:", (fputs("abc", s) >= 0 && fflush(s) == 0) ? ftell(s) : -1);
    say("  file number, 3 is right:", write(fd, "abc", 3)); b = malloc(3000); if (b) memset(b, 1, 3000); say("  malloc() works:", b != NULL); free(b);
    for (n = i = 0; i < 3000; i++) n += block[i] == 7; say("  the program's block, 3000 is right:", n);
}
static void cleanup(void *a) { work("the cancelled thread cleans up; atexit() was before:"); over = 1; }
static void *thread(void *a)
{
    int how = *(char *)a, i;
    if (how == 'c') { pthread_cleanup_push(cleanup, NULL); for (i = 0; i < 500; i++) { Delay(1); pthread_testcancel(); } say("NOT cancelled", 0); pthread_cleanup_pop(0); return NULL; }
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL); while (!left) Delay(1);
    if (how == 'x') { say("the thread calls exit()", 0); exit(3); }
    Delay(100); work("the thread works on after main() has left; atexit() was before:"); over = 1; return NULL;
}
int main(int argc, char **argv)
{
    static char how; pthread_t t; int i; char b[200]; BPTR f;
    how = *argv[1]; me = FindTask(NULL);
    if (how == 'L') { if ((f = Open("T:tlast.log", MODE_OLDFILE))) { while ((i = Read(f, b, 199)) > 0) { b[i] = 0; printf("%s", b); } Close(f); } DeleteFile("T:tlast.log"); return 0; }
    s = fopen("T:tlast.s", "w+"); fd = open("T:tlast.f", O_CREAT | O_RDWR | O_TRUNC, 0644); block = malloc(3000); memset(block, 7, 3000); atexit(bye);
    pthread_create(&t, NULL, thread, &how); Delay(10); left = 1; say("main() leaves by", how);
    if (how == 'e') exit(0); if (how == 'p') pthread_exit(NULL); if (how == 'X') Exit(0);
    if (how == 'x') { for (i = 0; i < 50; i++) Delay(5); say("main() was NOT ended by the thread's exit()", 0); }
    return 0;
}
