/* Original project material, MIT licence. One task is two programs for a while: what the child of vfork() does before _exit(), and what its parent sees. usage: tfork CASES
 *   u umask()  f a file opened  F a file of the parent closed  c chdir()  v setenv()  g signal()  a atexit(): seen at the very end  e errno  m a block of malloc()  s a stream
 *   w another thread of the program works while the child lives: whose umask(), numbers of files, getpid(), directory does it see?   l a library asked about a file of the child */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define Fd(o, n) AROS_LC2(void *, f, AROS_LCA(int, o, D0), AROS_LCA(int, n, D1), struct Library *, lib, 6, Tlib)
static volatile int num, num2, num3, go, done, tmask, tpid, tfile, tmine; static void *volatile ptr; static struct Library *lib;
static void bye(void) { write(1, "    a: the child's atexit() function ran at the parent's end\n", 61); }
static void hand(int n) {}
static void *thread(void *a)
{
    char b[4]; mode_t m; while (!go) Delay(1);
    m = umask(0); umask(m); tmask = m; tpid = getpid(); tfile = lseek(num3, 0, SEEK_SET) == 0 && read(num3, b, 3) == 3; tmine = lseek(num, 0, SEEK_SET) == 0;
    ptr = malloc(100); if (ptr) memset(ptr, 5, 100); done = 1; return NULL;
}
int main(int argc, char **argv)
{
    char *c = argv[1], b[200], text[200]; int st, i, n; pid_t p; pthread_t t; struct stat sb; int mypid = getpid();
    for (; *c; c++) {
        num = num2 = -1; ptr = NULL; umask(022); getcwd(text, 200); num3 = open("T:tfork.p", O_CREAT | O_RDWR | O_TRUNC, 0644); write(num3, "abc", 3); errno = 5; go = done = 0;
        if (*c == 'l' && !(lib = OpenLibrary("tlibo.library", 0))) { printf("    l: no library\n"); continue; }
        if (*c == 'w') { pthread_create(&t, NULL, thread, NULL); Delay(10); }
        if ((p = vfork()) == 0) {
            switch (*c) {
            case 'u': umask(077); break;
            case 'f': num = open("T:tfork.c", O_CREAT | O_RDWR | O_TRUNC, 0644); break;
            case 'F': close(num3); break;
            case 'c': num = chdir("RAM:"); break;
            case 'v': setenv("TFORK", "child", 1); break;
            case 'g': signal(SIGINT, hand); break;
            case 'a': atexit(bye); break;
            case 'e': errno = 77; break;
            case 'm': ptr = malloc(5000); if (ptr) memset(ptr, 5, 5000); break;
            case 's': ptr = fopen("T:tfork.s", "w+"); if (ptr) fputs("abc", ptr); break;
            case 'w': umask(077); num = open("T:tfork.c", O_CREAT | O_RDWR | O_TRUNC, 0644); close(num3); num2 = getpid(); go = 1; for (i = 0; i < 100 && !done; i++) Delay(2); break;
            case 'l': num = open("T:tfork.c", O_CREAT | O_RDWR | O_TRUNC, 0644); write(num, "abc", 3); num2 = (int)(IPTR)Fd('r', num); break;
            }
            _exit(4);
        }
        n = errno; if (p < 0) { printf("    %c: vfork() failed, errno %d\n", *c, n); continue; } i = waitpid(p, &st, 0);
        switch (*c) {
        case 'u': n = umask(022); printf("    u: umask of the parent %03o: %s\n", n, n == 022 ? "apart" : "THE CHILD'S"); break;
        case 'f': printf("    f: number %d in the parent: %s\n", num, fstat(num, &sb) ? "not known, apart" : "KNOWN"); break;
        case 'F': printf("    F: the parent's file: %s\n", fstat(num3, &sb) ? "CLOSED" : "still open, apart"); break;
        case 'c': getcwd(b, 200); printf("    c: chdir() gave %d, parent in %s: %s\n", num, b, strcmp(b, text) ? "THE CHILD'S" : "apart"); break;
        case 'v': printf("    v: getenv() %s\n", getenv("TFORK") ? "THE CHILD'S" : "apart"); break;
        case 'g': printf("    g: signal() %s\n", signal(SIGINT, SIG_DFL) == hand ? "THE CHILD'S" : "apart"); break;
        case 'a': printf("    a: put down\n"); break;
        case 'e': printf("    e: errno before 5, child 77, parent %d\n", n); break;
        case 'm': { void *q[20]; for (i = 0; i < 20; i++) if ((q[i] = malloc(5000))) memset(q[i], 9, 5000); for (n = i = 0; i < 5000; i++) n += ((char *)ptr)[i] == 5; printf("    m: of the child's block %d of 5000 whole in the parent\n", n); for (i = 0; i < 20; i++) free(q[i]); break; }
        case 's': printf("    s: the child's stream: write %d", fputs("def", ptr)); fflush(stdout); printf(", fclose %d\n", fclose(ptr)); break;
        case 'w': pthread_join(t, NULL); printf("    w: the thread, while the child lives (umask 077): umask %03o %s; getpid() %s; the program's file, which the child closed: %s; the child's file: %s\n", tmask, tmask == 022 ? "the program's" : "THE CHILD'S",
                tpid == mypid ? "the program's" : tpid == num2 ? "THE CHILD'S" : "OTHER", tfile ? "open" : "CLOSED", tmine ? "KNOWN" : "not known"); break;
        case 'l': printf("    l: a library reads the child's file %d: %s\n", num, num2 ? "right" : "NOT KNOWN"); CloseLibrary(lib); break;
        }
        fflush(stdout); close(num3);
    }
    return 0;
}
