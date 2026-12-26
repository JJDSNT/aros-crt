/* Original project material, MIT licence.
 *
 * Qualification of a corrected close(): what T06 does not reach.
 *   c6 v ROUNDS   a pthread opens, writes and closes; main() calls vfork(), whose
 *                 child gets a copy of the table and ends
 *   c6 d ROUNDS   the number belongs to a directory: opendir(), closedir(), dup()
 *   c6 e ROUNDS   two threads close the same number: exactly one may succeed,
 *                 the other gets EBADF, and a third file is never closed
 *   c6 s ROUNDS   one thread only, single steps: dup(), dup2() onto an open and
 *                 onto the same number, close of copies, last close
 */
#define LOG "SYS:out/c6.log"
#include "note.h"
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile int number = -1, stop, turn, copied, refused, wrong, closed[2];
static void *opener(void *arg)
{
    while (!stop) { int n = open("T:c6", O_CREAT | O_WRONLY | O_TRUNC, 0666); if (n < 0 || write(n, "x", 1) != 1) wrong++; if (close(n)) wrong++; copied++; }
    return arg;
}
static void *copier(void *arg)
{
    while (!stop) {
        int c = dup(number);
        if (c >= 0) { copied++; if (close(c)) wrong++; } else if (errno == EBADF) refused++; else wrong++;
        if (!(copied & 7)) Delay(0);
    }
    return arg;
}
static void *closer(void *arg)
{
    int mine = 0;
    for (;;) {
        while (turn == mine && !stop) Delay(0);
        if (stop) return arg;
        mine = turn;
        if (!close(number)) closed[1]++; else if (errno == EBADF) refused++; else wrong++;
        copied = mine;
    }
}
int main(int argc, char **argv)
{
    pthread_t t;
    int i, rounds, other = open("T:c6-other", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    char k;
    if (argc < 3) return 20;
    k = argv[1][0]; rounds = atoi(argv[2]);
    if (k != 's' && pthread_create(&t, NULL, k == 'v' ? opener : k == 'd' ? copier : closer, NULL)) return 20;
    for (i = 1; i <= rounds; i++) {
        if (k == 'v') { int s; pid_t p = vfork(); if (p == 0) _exit(3); if (p < 0 || waitpid(p, &s, 0) != p || WEXITSTATUS(s) != 3) wrong++; }
        else if (k == 'd') { DIR *d = opendir("SYS:"); if (!d) { wrong++; continue; } number = dirfd(d); if (!readdir(d)) wrong++; if (closedir(d)) wrong++; }
        else if (k == 'e') {
            int last;
            number = open("T:c6", O_CREAT | O_WRONLY | O_TRUNC, 0666); write(number, "x", 1);
            last = closed[0] + closed[1]; turn = i;
            if (!close(number)) closed[0]++; else if (errno == EBADF) refused++; else wrong++;
            while (copied != i) Delay(0);
            if (closed[0] + closed[1] != last + 1) wrong++;
        } else {
            int a = open("T:c6", O_CREAT | O_RDWR | O_TRUNC, 0666), b = dup(a), c = open("T:c6-2", O_CREAT | O_WRONLY | O_TRUNC, 0666), e;
            if (a < 0 || b < 0 || c < 0 || a == b) wrong++;
            if (dup2(a, a) != a || dup2(a, c) != c) wrong++;
            if (write(a, "1", 1) + write(b, "2", 1) + write(c, "3", 1) != 3) wrong++;
            if (close(a) || close(b) || write(c, "4", 1) != 1 || lseek(c, 0, SEEK_END) != 4 || close(c)) wrong++;
            errno = 0; if (close(c) != -1 || errno != EBADF) wrong++;
            errno = 0; e = dup(c); if (e != -1 || errno != EBADF) wrong++;
        }
    }
    stop = 1;
    if (k != 's') pthread_join(t, NULL);
    if (write(other, "o", 1) != 1 || close(other)) wrong++;
    note(F("rounds %p other thread %p refused %p wrong %p\n"), rounds, copied, refused, wrong);
    note(F("closed %p %p\n"), closed[0], closed[1]);
    return 0;
}
