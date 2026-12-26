/* Original project material, MIT licence.
 *
 * T25, QA-004 to 009: ways of ending. docs/complementary-test-set.md
 *   t25 set e|u|s   A: sets everything; leaves by Exit() / leaves a base open / by _exit()
 *   t25 report      B: what it finds;  "wrong": WRONG CASE, sets everything first
 *   t25 leave LIB|none|still   A for case l: directory, lock, stream, library;
 *                   "still": WRONG CASE, says it is gone, changes the directory for good, goes on
 *   t25 look        another process, when A is gone
 */
#define LOG "SYS:out/t25.log"
#include "note.h"
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>

static void sets(void)
{
    int l = setlocale(LC_ALL, "C.UTF-8") != NULL;
    static void * volatile lost __attribute__((unused));
    umask(077); signal(SIGINT, SIG_IGN); lost = malloc(1000);
    note(F("A set locale %p directory %p\n"), l, chdir("RAM:") == 0);
    errno = 77;
}
int main(int argc, char **argv)
{
    int found = errno;
    char *w = argc > 1 ? argv[1] : "", *v = argc > 2 ? argv[2] : "";
    if (!strcmp(w, "set")) {
        sets();
        note(F("A ends\n"), 0); errno = 77;
        if (v[0] == 'e') Exit(0);
        if (v[0] == 'u') OpenLibrary(S("posixc.library"), 0);
        if (v[0] == 's') _exit(0);
        return 0;
    }
    if (!strcmp(w, "report") || !strcmp(w, "wrong")) {
        mode_t m;
        if (w[0] == 'w') { sets(); found = errno; }
        m = umask(0); umask(m);
        note(F("B errno %p\nB mask %p\nB locale %s\nB default %p\nB ends\n"), found, m, F(setlocale(LC_ALL, NULL)), signal(SIGINT, SIG_DFL) == SIG_DFL);
        return 0;
    }
    if (!strcmp(w, "leave")) {
        struct Library *l = NULL;
        int fd = open("RAM:lock.txt", O_CREAT | O_RDWR, 0666);
        FILE *f = fopen("RAM:data.txt", "w");
        note(F("A set %p %p %p %p\n"), fd >= 0, flock(fd, LOCK_EX | LOCK_NB) == 0, f && fputs("data\n", f) >= 0, !strcmp(v, "still") || chdir("RAM:") == 0);
        if (!strcmp(v, "still")) { CurrentDir(Lock(S("RAM:"), SHARED_LOCK)); give_signal("gone"); await_signal("looked", 20); return 0; }
        if (strcmp(v, "none")) { l = OpenLibrary(S(v), 0); note(F("library %p\n"), l != NULL); if (l) CloseLibrary(l); }
        return 0;
    }
    if (!strcmp(w, "look")) {
        int fd = open("RAM:lock.txt", O_RDWR), n;
        char b[32] = "";
        BPTR f;
        note(F("lock %p\n"), fd >= 0 && flock(fd, LOCK_EX | LOCK_NB) == 0);
        if ((f = Open(S("RAM:data.txt"), MODE_OLDFILE))) { n = Read(f, b, 31); b[n > 0 ? n : 0] = 0; Close(f); }
        note(F("data %p\n"), !strcmp(b, "data\n"));
        note(F("deleted %p\n"), DeleteFile(S("RAM:data.txt")) != 0);
        return 0;
    }
    return 20;
}
