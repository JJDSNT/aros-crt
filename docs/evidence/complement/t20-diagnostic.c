/* Original project material, MIT licence.
 *
 * T20: threads share the state of their program. docs/complementary-test-set.md
 *   t20 real     a pthread does its part
 *   t20 pass     the same part, called as a function
 *   t20 wrong    WRONG CASE: called, and it does something else in each property
 * Built twice: linked in the ordinary way, and (t20r) with relbases.o.
 */
#define LOG "SYS:out/t20.log"
#include "note.h"
#include <fcntl.h>
#include <locale.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int wrong, fd = -1, number;
static FILE *closed, *left;
static char locale[32];
static volatile int handler, registered, ended;
static void mine(int s) { (void)s; }
static void bye(void) { note(F("exit function %s\n"), F(ended ? "after" : "early")); }

static void *part(void *arg)
{
    void (*h)(int);
    char *l;
    (void)arg;
    if (wrong) { umask(0); setlocale(LC_ALL, "C"); rand(); signal(SIGUSR1, SIG_DFL); }
    fd = open("SYS:out/fd.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666); write(fd, "thread\n", 7);
    closed = fopen("SYS:out/closed.txt", "w"); left = fopen("SYS:out/left.txt", "w");
    if (closed) fputs("thread\n", closed);
    if (left) fputs("thread\n", left);
    close(open("SYS:out/mask.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666));
    l = setlocale(LC_ALL, NULL); strncpy(locale, l ? l : "none", 31);
    number = rand();
    h = signal(SIGUSR1, SIG_DFL); handler = h == mine; signal(SIGUSR1, h);
    if (!wrong) registered = atexit(bye) == 0;
    else { close(fd); fclose(closed); fclose(left); closed = fopen("SYS:out/dummy1.txt", "w"); left = fopen("SYS:out/dummy2.txt", "w"); }
    return NULL;
}

int main(int argc, char **argv)
{
    pthread_t t;
    struct stat st;
    int i, set, fourth;
    char kind = argc > 1 ? argv[1][0] : 'r';
    wrong = kind == 'w';
    srand(5); for (i = 0; i < 4; i++) fourth = rand();
    umask(077); set = setlocale(LC_ALL, "C.UTF-8") != NULL;
    srand(5); for (i = 0; i < 3; i++) rand();
    signal(SIGUSR1, mine);
    note(F("ready locale %s set %p\n"), F(setlocale(LC_ALL, NULL)), set);
    if (kind == 'r') { if (pthread_create(&t, NULL, part, NULL) || pthread_join(t, NULL)) return 20; }
    else part(NULL);
    note(F("joined %p\n"), 1);
    note(F("made %p %p %p registered %p\n"), fd >= 0, closed != NULL, left != NULL, registered || wrong);
    note(F("mask %p\n"), stat("SYS:out/mask.txt", &st) ? 0xffff : st.st_mode & 0777);
    note(F("locale %s\n"), F(locale)); note(F("random %p\n"), number == fourth); note(F("handler %p\n"), handler);
    { char w = argc > 2 ? argv[2][0] : 'a';
    if (w != 's') { write(fd, "main\n", 5); note(F("descriptor written\n"), 0); close(fd); note(F("descriptor closed\n"), 0); }
    if (w != 'd' && closed) { fputs("main\n", closed); note(F("stream written\n"), 0); fclose(closed); note(F("stream closed\n"), 0); }
    if (w == 'a' && left) { fputs("main\n", left); note(F("left written\n"), 0); } }
    note(F("main ends\n"), 0);
    ended = 1;
    return 0;
}
