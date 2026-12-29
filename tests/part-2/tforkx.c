/* Original project material, MIT licence. The child of vfork(): exec(), its end, and three relations between its heap and its parent. usage: tforkx CASES
 *   x exec(): numbers of files, umask() and exit code go to the program and back      X the first exec() fails, the second does it (git does that)
 *   f exec() fails, and the child ends by _exit(9)
 *   E exit() of the child: its own atexit() function runs, once, the parent's does not     n a child of the child      t vfork() in a thread: errno of main() stays
 *   c the child closes a stream of its parent, who goes on with it
 *   heap: N need: what 200 children forget, is it gone?   A the child enlarges a block of the parent's by realloc() (static table, as in gnulib)   F the same by free() and malloc()   S smaller   L an aligned one   T transfer: the parent frees a block that the child made for it
 * R: used by x and X, the program that is run */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <proto/exec.h>
static int childs, why, ret; static char *volatile sink; static char *block; static pid_t kid;
static void bye(void) { write(1, "       the parent's atexit() function: at the end of the program\n", 65); }
static void childbye(void) { childs++; }
static int whole(char *p, int c, int n) { int i, w = 0; for (i = 0; i < n; i++) w += p[i] == c; return w; }
/* takes the free memory of the system, so that a block that was given back does not look whole by chance */
static void fill(void) { static const int size[] = { 66000, 21000, 6100, 1200, 400, 150 }; static char *a[600]; int i; for (i = 0; i < 600; i++) if ((a[i] = AllocMem(size[i % 6], MEMF_ANY))) memset(a[i], 9, size[i % 6]); for (i = 0; i < 600; i++) if (a[i]) FreeMem(a[i], size[i % 6]); }
static int waitfor(pid_t p) { int st = -1; return p > 0 && waitpid(p, &st, 0) == p && WIFEXITED(st) ? WEXITSTATUS(st) : -1; }
static void *thread(void *a) { errno = 8; if ((kid = vfork()) == 0) { errno = 77; _exit(4); } return (void *)(IPTR)errno; }
int main(int argc, char **argv)
{
    char *c = argv[1], b[40]; int i, n, r, fd; pid_t p, q; pthread_t t; void *te; FILE *f; IPTR before, after; mode_t m;
    if (*c == 'R') { m = umask(0); sprintf(b, "%03o", (int)m); write(atoi(argv[2]), b, 3); return 7; }
    atexit(bye); umask(022);
    for (; *c; c++) { switch (*c) {
    case 'x': case 'X':
        fd = open("T:tforkx.x", O_CREAT | O_RDWR | O_TRUNC, 0644); sprintf(b, "%d", fd);
        why = 0; if ((p = vfork()) == 0) { umask(077); if (*c == 'X') execl("T:notthere", "notthere", NULL); execl("C:tforkx", "tforkx", "R", b, NULL); why = errno; _exit(99); }
        r = waitfor(p); m = umask(022); memset(b, 0, 40); lseek(fd, 0, SEEK_SET); n = read(fd, b, 3); close(fd);
        printf("    %c: exit code %d (7 is right); the program wrote '%s' (077) through the number it got; umask of the parent %03o (022); exec() failed with %d (0)\n", *c, r, b, (int)m, why); break;
    case 'f': if ((p = vfork()) == 0) { errno = 0; ret = execl("T:notthere", "notthere", NULL); why = errno; _exit(9); } printf("    f: exec() fails, then _exit(9): exit code %d (9 is right)", waitfor(p)); printf("; exec() gave %d, errno %d\n", ret, why); break;
    case 'E': childs = 0; if ((p = vfork()) == 0) { atexit(childbye); exit(3); } r = waitfor(p);
        printf("    E: exit code %d (3 is right); the child's exit function ran %d times (1)\n", r, childs); break;
    case 'n': fd = open("T:tforkx.n", O_CREAT | O_RDWR | O_TRUNC, 0644);
        if ((p = vfork()) == 0) { umask(077); if ((q = vfork()) == 0) { umask(07); close(fd); _exit(5); } r = waitfor(q); m = umask(0); n = write(fd, "abc", 3); _exit(r == 5 && m == 077 && n == 3 ? 6 : 66); }
        r = waitfor(p); m = umask(022); printf("    n: exit code %d (6 is right); umask of the parent %03o (022); its file: %s\n", r, (int)m, close(fd) ? "GONE" : "still open"); break;
    case 't': errno = 5; pthread_create(&t, NULL, thread, NULL); while (!kid) usleep(20000); i = errno; pthread_join(t, &te); r = waitfor(kid); kid = 0;
        printf("    t: exit code %d (4 is right); errno of main() %d (5)\n", r, i); break;
    case 'c': f = fopen("T:tforkx.c", "w+"); fputs("ab", f); if ((p = vfork()) == 0) { fclose(f); _exit(0); } waitfor(p);
        n = fputs("cd", f); fflush(f); rewind(f); memset(b, 0, 40); fgets(b, 40, f); printf("    c: the parent wrote on: %d, the stream has '%s' (abcd is right), closed: %d\n", n, b, fclose(f)); break;
    case 'N': for (i = 0; i < 5; i++) { if ((p = vfork()) == 0) { sink = malloc(30000); memset(sink, 1, 30000); _exit(0); } waitfor(p); }
        before = AvailMem(MEMF_ANY); for (i = 0; i < 200; i++) { if ((p = vfork()) == 0) { sink = malloc(30000); memset(sink, 1, 30000); _exit(0); } waitfor(p); } after = AvailMem(MEMF_ANY);
        printf("    N need: 200 children forgot 30000 bytes each: %ld KB of them still there\n", (long)(before - after) / 1024); break;
    case 'A': block = malloc(100); memset(block, 1, 100); if ((p = vfork()) == 0) { block = realloc(block, 6000); if (block) memset(block + 100, 1, 5900); _exit(block ? 0 : 1); } r = waitfor(p);
        for (i = 0; i < 40; i++) { char *x = malloc(6000); if (x) memset(x, 9, 6000); } fill();
        printf("    A realloc(): the parent finds %d of 6000 bytes whole\n", whole(block, 1, 6000)); break;
    case 'F': block = malloc(100); memset(block, 1, 100); if ((p = vfork()) == 0) { free(block); block = malloc(6000); memset(block, 1, 6000); _exit(0); } waitfor(p);
        for (i = 0; i < 40; i++) { char *x = malloc(6000); if (x) memset(x, 9, 6000); } fill();
        printf("    F the same by free() and malloc(): the parent finds %d of 6000 bytes whole\n", whole(block, 1, 6000)); break;
    case 'S': block = malloc(20000); memset(block, 1, 20000); if ((p = vfork()) == 0) { block = realloc(block, 6000); _exit(0); } waitfor(p);
        for (i = 0; i < 40; i++) { char *x = malloc(6000); if (x) memset(x, 9, 6000); } fill();
        printf("    S the child makes a block of the parent smaller: %d of 6000 bytes whole\n", whole(block, 1, 6000)); break;
    case 'L': block = aligned_alloc(256, 512); memset(block, 1, 512); if ((p = vfork()) == 0) { block = realloc(block, 6000); memset(block + 512, 1, 5488); _exit(0); } waitfor(p);
        for (i = 0; i < 40; i++) { char *x = malloc(6000); if (x) memset(x, 9, 6000); } fill();
        printf("    L the child enlarges an aligned block of the parent: %d of 6000 bytes whole\n", whole(block, 1, 6000)); break;
    case 'T': block = NULL; if ((p = vfork()) == 0) { block = malloc(6000); memset(block, 3, 6000); _exit(0); } waitfor(p);
        for (i = 0; i < 40; i++) { char *x = malloc(6000); if (x) memset(x, 9, 6000); } fill();
        n = whole(block, 3, 6000); printf("    T transfer: the parent finds %d of 6000 bytes whole", n); fflush(stdout);
        if (n == 6000) { free(block); printf(", and frees it\n"); } else printf("; not freed, it is gone\n"); break;
    } fflush(stdout); }
    return 0;
}
