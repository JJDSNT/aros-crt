/* Original project material, MIT licence. A program ends while a thread of it is somewhere else. docs/slice-4.md
 * usage: ends HOW...    for each letter this program is started as a process of its own, and we look for 5 s whether it ends
 *   n the thread has ended   w it works on for 1 s, not to be cancelled   c waits on a condition   b on a mutex that main() holds   B on one that another thread holds, which waits on a condition
 *   a in read() on an empty pipe of the program   d in Wait(0) of exec   e it has left by Exit()   r it has removed itself, RemTask(NULL)   D, E: as n and e, detached
 *   m a thread makes a thread while the program ends   x main() leaves by Exit(), the thread removes itself 1 s later
 *   A, 0  as a and d, but main() leaves by Exit()
 *        ends late        run it by the Shell with > or >>: main() leaves by Exit(), 1 s later a thread writes to number 1.   ends child: a child of vfork() does, its program does not wait for it
 *        ends log         shows and deletes T:ends.log */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t wake = PTHREAD_COND_INITIALIZER; static int ends[2]; static volatile int there; static char how;
static void say(const char *t, long n, long m) { char b[160]; BPTR f = Open("T:ends.log", MODE_READWRITE); if (!f) return; sprintf(b, "    %s %ld, %ld\n", t, n, m); Seek(f, 0, OFFSET_END); Write(f, b, strlen(b)); Close(f); }
static void *second(void *a) { pthread_mutex_lock(&lock); pthread_mutex_lock((pthread_mutex_t *)a); there++; for (;;) pthread_cond_wait(&wake, (pthread_mutex_t *)a); }
static void *idle(void *a) { return NULL; }
static void *thread(void *a)
{
    char c; pthread_t t; pthread_mutex_t *m = a; there++;
    switch (how) {
    case 'w': pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL); Delay(50); break;
    case 'c': pthread_mutex_lock(m); for (;;) pthread_cond_wait(&wake, m);
    case 'b': case 'B': pthread_mutex_lock(&lock); pthread_mutex_unlock(&lock); break;
    case 'a': read(ends[0], &c, 1); break;
    case 'd': Wait(0); break;
    case 'e': case 'E': Exit(0); break;
    case 'x': Delay(50); case 'r': RemTask(NULL); break;
    case 'm': Delay(10); pthread_create(&t, NULL, idle, NULL); break;
    case 'l': Delay(50); errno = 0; { int r = write(1, "    late line\n", 14); say("late: write gave, errno", r, errno); } break;
    }
    return NULL;
}
static LONG one(char h)
{
    static pthread_mutex_t other = PTHREAD_MUTEX_INITIALIZER; pthread_t t, u; int leave = h == 'A' || h == '0'; if (h == 'A') h = 'a'; if (h == '0') h = 'd'; how = h; if (h == 'a') pipe(ends); if (h == 'b') pthread_mutex_lock(&lock);
    if (h == 'B') { pthread_mutex_lock(&other); pthread_create(&u, NULL, second, &other); pthread_mutex_unlock(&other); while (!there) Delay(1); Delay(5); }
    pthread_create(&t, NULL, thread, &other); if (h == 'D' || h == 'E') pthread_detach(t); while (!there) Delay(1); if (h != 'm') Delay(h == 'l' ? 0 : 10); if (h == 'x' || h == 'l' || leave) Exit(7); return 7;
}
static struct Task *me; static BYTE bit; static volatile LONG code;
static void over(LONG rc, IPTR data) { code = rc; Signal(me, 1L << bit); }
int main(int argc, char **argv)
{
    char *s; int i;
    if (argc > 2 && !strcmp(argv[1], "one")) return one(*argv[2]);
    if (!strcmp(argv[1], "late")) return one('l');
    if (!strcmp(argv[1], "say")) { Delay(50); errno = 0; { int r = write(1, "    late line\n", 14); say("child: write gave, errno", r, errno); } return 0; }
    if (!strcmp(argv[1], "child")) { if (!vfork()) { execl("C:ends", "ends", "say", NULL); _exit(9); } return 0; }
    if (!strcmp(argv[1], "log")) { BPTR f = Open("T:ends.log", MODE_OLDFILE); char b[80]; while (f && FGets(f, b, 80)) printf("%s", b); if (f) Close(f); DeleteFile("T:ends.log"); return 0; }
    me = FindTask(NULL); bit = AllocSignal(-1);
    for (s = argv[1]; *s; s++) {
        char a[10]; BPTR seg = LoadSeg("C:ends"); struct Process *p; ULONG got = 0; sprintf(a, "one %c\n", *s); SetSignal(0, 1L << bit); code = -99;
        p = CreateNewProcTags(NP_Seglist, (IPTR)seg, NP_FreeSeglist, FALSE, NP_Cli, TRUE, NP_Arguments, (IPTR)a, NP_StackSize, 100000, NP_Name, (IPTR)"ends one", NP_ExitCode, (IPTR)over, NP_ExitData, (IPTR)me, NP_Input, (IPTR)Open("NIL:", MODE_OLDFILE), NP_Output, (IPTR)Open("NIL:", MODE_NEWFILE), TAG_DONE);
        for (i = 0; p && i < 125 && !got; i++) { Delay(2); got = SetSignal(0, 0) & (1L << bit); }
        if (got) { printf("  %c: ended after %d ticks, code %ld\n", *s, i * 2, (long)code); Delay(75); if (*s != 'x') UnLoadSeg(seg); /* A, 0: whoever ran it takes it out of memory, as a Shell does; its thread is still there */ } else printf("  %c: DID NOT END in 5 s\n", *s);
        fflush(stdout);
    }
    return 0;
}
