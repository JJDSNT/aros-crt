/* Original project material, MIT licence. Blocks that posixc.library takes or gives back for the child of vfork(). usage: tforkm n|m|g|l|d   (see docs/evidence/part-2/vfork-heap.txt) */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
static int blocks(int c, DIR *d, char *line, FILE *f)
{
    char *p; size_t n = 8; int i;
    if (c == 'm' || c == 'n') { for (i = 0; i < 50; i++) { if (!(p = malloc(100 + i))) return 1; memset(p, 1, 100 + i); free(p); } }
    if (c == 'g' || c == 'n') for (i = 0; i < 50; i++) { if (!(p = getcwd(NULL, 0))) return 2; free(p); }
    if (c == 'l' || c == 'n') { if (getline(&line, &n, f) < 30) return 3; free(line); }
    if (c == 'd' || c == 'n') { if (closedir(d)) return 4; }
    for (i = 0; i < 50; i++) { if (!(p = malloc(300))) return 5; memset(p, 2, 300); free(p); }
    return 0;
}
int main(int argc, char **argv)
{
    int c = *argv[1], st = -1; pid_t p; DIR *d = opendir("SYS:"); char *line = malloc(8); FILE *f = fopen("T:tforkm", "w+");
    fputs("a line that is longer than the eight bytes of the buffer\n", f); rewind(f);
    if (c == 'n') { printf("    n: without vfork(): %d\n", blocks(c, d, line, f)); return 0; }
    printf("    %c: begins\n", c); fflush(stdout);
    if ((p = vfork()) == 0) _exit(blocks(c, d, line, f));
    if (p < 0) { printf("    vfork() failed\n"); return 5; }
    waitpid(p, &st, 0); printf("    %c: the child ended with %d (0 is right)\n", c, WIFEXITED(st) ? WEXITSTATUS(st) : -1); fflush(stdout);
    for (st = 0; st < 200; st++) free(malloc(st * 10)); printf("       the parent's heap goes on\n"); return 0;
}
