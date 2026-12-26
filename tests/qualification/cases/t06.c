/* Original project material, MIT licence.
 *
 * T06, QA-081: a number that is closed while it is copied never leads to
 * another file. See docs/fourth-test-set.md. Reports to SYS:out/t06.log.
 *   t06 real|pass|wrong|lose a|b ROUNDS [alone]     a: fcntl(F_DUPFD), b: dup2()
 *       F is written to before close(), so that copies also happen while the
 *       number is properly open: a system that refuses every copy during
 *       close() is judged too. Until suite 1 this was the diagnostic "yield"
 *       (D06); "alone" is the form of suite 1, without that write.
 *       pass    a lock around both sequences
 *       wrong   WRONG CASE: the same, but now and then the mark is written to G directly
 *       lose    WRONG CASE: the same, but now and then a granted copy does not work
 */
#include <proto/dos.h>
#include "log.h"
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define S(x) ((CONST_STRPTR)(x))
static void note(const char *format, IPTR a, IPTR b, IPTR c)
{
    IPTR args[3] = { a, b, c };
    append_("SYS:out/t06.log", format, args);
}
#define F "T:t06-F"
#define G "T:t06-G"
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static volatile int number = -1, stop;
static int locked, wrong, lose, two, gives, tries, copied, marked;

static void *copier(void *arg)
{
    int g = wrong ? open(G, O_WRONLY | O_APPEND) : -1;
    while (!stop) {
        int c;
        if (locked) pthread_mutex_lock(&lock);
        tries++;
        c = two ? dup2(number, 60) : fcntl(number, F_DUPFD, 40);
        if (c >= 0) {
            copied++;
            if (lose && copied % 50 == 0) close(c);
            if (write(wrong && copied % 50 == 0 ? g : c, "M", 1) == 1) marked++;
            close(c);
        }
        if (locked) pthread_mutex_unlock(&lock);
        if (tries % 8 == 0) Delay(0);
    }
    if (g >= 0) close(g);
    return NULL;
}

static void count(const char *name, const char *path)
{
    char b[512];
    int fd = open(path, O_RDONLY), n, i, m = 0, other = 0;
    while ((n = read(fd, b, sizeof b)) > 0) for (i = 0; i < n; i++) if (b[i] == 'M') m++; else other++;
    close(fd);
    note("%s marks %p others %p\n", (IPTR)name, m, other);
}

int main(int argc, char **argv)
{
    pthread_t t;
    int i, rounds, low, n, g, lost = 0, bad = 0;
    struct DateStamp a, z;
    if (argc < 4) return 20;
    locked = argv[1][0] != 'r'; lose = argv[1][0] == 'l'; wrong = argv[1][0] == 'w'; two = argv[2][0] == 'b'; gives = argc < 5; rounds = atoi(argv[3]);
    close(open(F, O_CREAT | O_WRONLY | O_TRUNC, 0666)); close(open(G, O_CREAT | O_WRONLY | O_TRUNC, 0666));
    note("form %s\n", (IPTR)(gives ? "mixed" : "alone"), 0, 0);
    DateStamp(&a);
    low = open("T:t06-low", O_CREAT | O_WRONLY, 0666);
    if (pthread_create(&t, NULL, copier, NULL)) return 20;
    for (i = 0; i < rounds; i++) {
        if (locked) pthread_mutex_lock(&lock);
        n = open(F, O_WRONLY | O_APPEND);
        number = n;
        if (locked) { pthread_mutex_unlock(&lock); Delay(0); pthread_mutex_lock(&lock); }
        if (gives) write(n, "f", 1);
        close(n);
        close(low);
        g = open(G, O_WRONLY | O_APPEND);
        if (n < 0 || g < 0) bad++;
        if (g == n) lost++;             /* the number means G: not judged */
        write(g, "g", 1);
        close(g);
        low = open("T:t06-low", O_WRONLY);
        if (locked) pthread_mutex_unlock(&lock);
        if (g == n) { note("round left out %p\n", i, 0, 0); break; }
    }
    stop = 1;
    pthread_join(t, NULL);
    DateStamp(&z);
    note("rounds %p failed %p leftout %p\n", i, bad, lost);
    note("copier tries %p copies %p marks %p\n", tries, copied, marked);
    count("F", F); count("G", G);
    note("ticks %p\n", (z.ds_Minute - a.ds_Minute) * 3000 + z.ds_Tick - a.ds_Tick, 0, 0);
    note("done\n", 0, 0, 0);
    return 0;
}
