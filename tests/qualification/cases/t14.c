/* Original project material, MIT licence.
 *
 * T14, QA-021 and QA-022: the child after vfork() changes its descriptors and
 * ends by _exit(7). The parent reads 7, and its descriptors are as before.
 *   t14          the test
 *   t14 wrong    WRONG CASE: the parent's own descriptor is changed, the child
 *                ends with 8
 * The files SYS:out/first.txt and second.txt tell where the texts went.
 */
#include <proto/dos.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    volatile int wrong = argc > 1;
    volatile int first, second;
    int status = -1, w1, w2;
    pid_t child, ended;
    (void)argv;
    first = open("SYS:out/first.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    second = open("SYS:out/second.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    Printf("opened %p\n", (IPTR)(first >= 0 && second >= 0));
    if (wrong) dup2(second, first);
    child = vfork();
    if (child == 0) {
        dup2(second, first);
        close(second);
        _exit(wrong ? 8 : 7);
    }
    ended = waitpid(child, &status, 0);
    Printf("child %p ended %p code %p\n", (IPTR)(child > 0), (IPTR)(ended == child), (IPTR)(WIFEXITED(status) ? WEXITSTATUS(status) : -1));
    w1 = write(first, "for the first\n", 14);
    w2 = write(second, "for the second\n", 15);
    Printf("written %p %p\n", (IPTR)w1, (IPTR)w2);
    Printf("closed %p %p\n", (IPTR)close(first), (IPTR)close(second));
    return 0;
}
