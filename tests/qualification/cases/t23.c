/* Original project material, MIT licence.
 *
 * T23, QA-074 and 102: the same program several times. docs/complementary-test-set.md
 *   t23 ME LAST side|nested|alone|wrong
 *     ME, LAST  1 to 3: which run this is, and how many there are
 *     side      runs side by side: each waits until all have set their state
 *     nested    runs the next one in the same process, and then looks
 *     wrong     WRONG CASE: does what another run would do, and then looks
 * Reports to SYS:out/t23-ME.log.
 */
static char LOG[] = "SYS:out/t23-0.log";
#include "note.h"
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int me, late;
static void bye(void) { note(F("exit function %s\n"), F(late ? "after" : "early")); }
static void alien(void) { note(F("exit function alien\n"), 0); }
static int tables(void) { int i; unsigned n = 0; for (i = 0; i < 256; i++) n = n * 3 + (isalpha(i) != 0) + 2 * (isspace(i) != 0) + (unsigned)toupper(i); return (int)(n & 0x7fffffff); }

int main(int argc, char **argv)
{
    char path[] = "SYS:out/t23-0.txt", words[] = "x1-y1-z1", other[] = "p-q-r", sig[] = "t23-0", *block, *p;
    int i, last, ok, table, found, rc = 0;
    mode_t m;
    FILE *f;
    BPTR code = BNULL;
    if (argc < 4) return 20;
    me = atoi(argv[1]); last = atoi(argv[2]);
    LOG[12] = path[12] = sig[4] = words[1] = words[4] = words[7] = '0' + me;
    if (argv[3][0] == 'n' && me < last && !(code = LoadSeg(S("C:t23")))) return 20;

    umask(010 * me); table = tables();
    f = fopen(path, "w"); fprintf(f, "file %d\n", me);
    printf("out %d\n", me); fflush(stdout);
    block = malloc(5000); memset(block, me, 5000);
    strtok(words, "-"); i = atexit(bye);
    note(F("set %p\n"), f && block && !i);
    errno = 70 + me;
    if (argv[3][0] == 's') {
        give_signal(sig);
        for (i = 1, ok = 1; i <= last; i++) { sig[4] = '0' + i; ok &= await_signal(sig, 15); }
        note(F("all there %p\n"), ok);
    } else if (code) {
        char line[] = "0 0 nested\n";
        line[0] = '1' + me; line[2] = '0' + last;
        rc = RunCommand(code, 65536, (STRPTR)line, sizeof line - 1);
        found = errno; note(F("inner result %p\n"), rc); errno = found;
        UnLoadSeg(code);
    } else if (argv[3][0] == 'w') {
        umask(0); fputs("alien\n", f); fputs("alien\n", stdout); block[100] = 99; strtok(other, "-"); atexit(alien); errno = 99;
    }
    found = errno;
    m = umask(0); umask(m); p = strtok(NULL, "-");
    for (i = 0, ok = 1; i < 5000; i++) ok &= block[i] == me;
    note(F("mask %p\nerrno %p\nmemory %p\nword %s\nrecord tables %p\n"), m == 010 * me, found == 70 + me, ok, F(p ? p : "none"), table == tables());
    fprintf(f, "end %d\n", me); printf("end %d\n", me); fflush(stdout);
    note(F("main ends\n"), 0); late = 1;
    return 40 + me;
}
