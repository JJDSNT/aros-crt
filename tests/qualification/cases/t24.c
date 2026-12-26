/* Original project material, MIT licence.
 *
 * T24, QA-069: a program detaches; QA-014: a process outlives its command.
 * docs/complementary-test-set.md
 *   t24 begin       the program that goes on; built with -detach as t24d
 *   t24 never       WRONG CASE: does the others' acts itself and does not end
 *   t24 other       another command; "otherwrong": sets everything before it looks
 *   t24 watch       later, by the first Shell
 *   t24 spawn       starts a process that outlives it; "quiet": it does nothing
 *   t24 next        the next command; "nextwrong": as if disturbed
 */
static char LOG[] = "SYS:out/t24-?.log";       /* one file for each program: d(etached), o(ther), w(atch) */
#include "note.h"
#include <dos/dostags.h>
#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

STRPTR __detached_name = (STRPTR)"t24 detached";
static int late, quiet;
/* Is this task still in the system? The address is only compared. */
static int lives(IPTR task)
{
    struct List *l[2] = { &SysBase->TaskReady, &SysBase->TaskWait };
    struct Node *n;
    int i, r = 0;
    Disable();
    for (i = 0; i < 2; i++) for (n = l[i]->lh_Head; n->ln_Succ; n = n->ln_Succ) if ((IPTR)n == task) r = 1;
    Enable();
    return r;
}
static void bye(void) { note(F("exit function %s\n"), F(late ? "after" : "early")); give_signal("gone"); }
static int mask(void) { mode_t m = umask(0); umask(m); return m; }
static void outlives(void)
{
    await_signal("next", 15);
    if (!quiet) { umask(0); errno = 1; free(malloc(100)); }
    Forbid(); Permit(); give_signal("late");
}

int main(int argc, char **argv)
{
    int found = errno, fd;
    char *w = argc > 1 ? argv[1] : "";
    LOG[12] = !strcmp(w, "begin") || !strcmp(w, "never") ? 'd' : !strcmp(w, "watch") ? 'w' : 'o';
    if (!strcmp(w, "begin") || !strcmp(w, "never")) {
        umask(027); setlocale(LC_ALL, "C.UTF-8"); atexit(bye);
        fd = open("RAM:t24.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
        note(F("begins %p\n"), write(fd, "one\n", 4) == 4);
        errno = 77; give_signal("begun");
        if (w[0] == 'n') { umask(077); setlocale(LC_ALL, "C"); errno = 55; lseek(fd, 0, SEEK_SET); }
        {
            int i, seen = await_signal("other", w[0] == 'n' ? 2 : 15);
            IPTR shell = 0;
            BPTR f = Open(S("SYS:out/t24-shell.txt"), MODE_OLDFILE);
            char b[32] = "";
            if (f) { Read(f, b, 31); Close(f); shell = strtoul(b, NULL, 16); }
            for (i = 0; i < 100 && seen && shell && lives(shell); i++) Delay(5);
            found = errno;
            note(F("other had run %p\nshell known %p ended %p\n"), seen, shell != 0, shell && !lives(shell));
        }
        note(F("own errno %p mask %p locale %s\n"), found, mask(), F(setlocale(LC_ALL, NULL)));
        write(fd, "two\n", 4);
        if (w[0] == 'n') for (;;) Delay(50);
        note(F("main ends\n"), 0); late = 1;
        return 0;
    }
    if (!strncmp(w, "other", 5)) {
        note(F("begun %p\n"), await_signal("begun", 10));
        if (w[5]) { umask(077); setlocale(LC_ALL, "C.UTF-8"); errno = 9; found = errno; }
        note(F("other finds errno %p mask %p locale %s\n"), found, mask(), F(setlocale(LC_ALL, NULL)));
        umask(077); setlocale(LC_ALL, "C"); errno = 55;
        Delay(25);
        found = errno;
        note(F("other keeps errno %p mask %p\n"), w[5] ? 0 : found, mask());
        if (!w[5]) {
            IPTR me = (IPTR)FindTask(NULL);
            BPTR f = Open(S("SYS:out/t24-shell.txt"), MODE_NEWFILE);
            if (f) { VFPrintf(f, S("%p\n"), (RAWARG)&me); Close(f); }
            give_signal("other");
        }
        return 0;
    }
    if (!strcmp(w, "watch")) {
        int i, gone = await_signal("gone", 20), left = 1;
        for (i = 0; i < (gone ? 100 : 1) && left; i++) { Forbid(); left = FindTask(S("t24 detached")) != NULL; Permit(); if (left) Delay(5); }
        note(F("gone %p left %p\n"), gone, left);
        { BPTR f = Open(S("RAM:t24.txt"), MODE_OLDFILE); char b[32]; LONG n = f ? Read(f, b, 31) : 0; int i;
          if (f) Close(f);
          b[n > 0 ? n : 0] = 0; for (i = 0; b[i]; i++) if (b[i] == '\n') b[i] = '/';
          note(F("file %s\n"), F(b[0] ? b : "none")); }
        for (i = 0; i < (gone ? 50 : 1); i++) { left = DeleteFile(S("RAM:t24.txt")) != 0; if (left) break; Delay(5); }
        note(F("deleted %p\n"), left);
        return 0;
    }
    if (!strcmp(w, "spawn") || !strcmp(w, "quiet")) {
        quiet = w[0] == 'q';
        note(F("spawned %p\n"), CreateNewProcTags(NP_Entry, (IPTR)outlives, NP_Name, (IPTR)"t24 outlives", NP_StackSize, 65536, TAG_DONE) != NULL);
        return 0;
    }
    if (!strncmp(w, "next", 4)) {
        int seen;
        umask(026); errno = 55; give_signal("next");
        seen = await_signal("late", 15); found = errno;
        if (w[4]) { umask(0); found = 1; }
        note(F("late %p\nnext errno %p mask %p\n"), seen, found, mask());
        return 0;
    }
    return 20;
}
