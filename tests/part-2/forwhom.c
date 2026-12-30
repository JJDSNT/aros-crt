/* Original project material, MIT licence. Clients of forwhom.library. docs/file-for-whom.md
 * usage: forwhom judge CASE...   cases: end silent logs old free dup wait mask none child stream self chain gz    forwhom many N    the rest is called by itself */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <zlib.h>
#ifndef O_FORCALLER       /* unchanged AROS */
#define O_FORCALLER 0
#define FD_FORCALLER 0
#endif
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
#include "forwhom_client.h"
struct Library *ForwhomBase;
static char line[300], got[100]; static int wrong;
static int run(const char *fmt, ...) { va_list a; va_start(a, fmt); vsnprintf(line, sizeof line, fmt, a); va_end(a); fflush(stdout); return SystemTagList(line, NULL); }
static void note(const char *n, IPTR v) { Fw('N', v, (char *)n, 0); }     /* in the library: ENV: loses a note while another one reads it */
static IPTR noted(const char *n) { return Fw('n', 0, (char *)n, 0); }
static void is(const char *what, long want, long have) { printf("  %-62s want %4ld  have %4ld  %s\n", what, want, have, want == have ? "right" : "WRONG"); wrong += want != have; }
static int gone(const char *f) { return DeleteFile(f) != 0; }
static int mode(const char *f) { struct stat s; return stat(f, &s) ? -1 : s.st_mode & 0777; }
static int says(const char *f, const char *t) { FILE *h = fopen(f, "r"); int n; if (!h) return -1; n = fread(got, 1, 99, h); got[n] = 0; fclose(h); return !strcmp(got, t); }
static int rd(IPTR n, char *to) { int r; memset(to, 0, 20); r = (int)Fw('R', n, to, 19); return r; }
static void reader(void) { char b[20]; IPTR n = noted("FWN"); int r = rd(n, b); note("FWR", r + 100); note("FWE", Fw('e', 0, 0, 0)); }
static int judge(const char *c)
{
    char b[20]; IPTR n, m; int i, k; BPTR nil;
    printf(" %s\n", c);
    if (!strcmp(c, "end")) {
        run("C:forwhom open O T:fw1"); is("said at open(): closed with him", 1, gone("T:fw1"));
        run("C:forwhom open f T:fw2"); is("said by fcntl(): closed with him", 1, gone("T:fw2")); }
    else if (!strcmp(c, "silent")) {
        run("C:forwhom open o T:fw3"); n = noted("FWN"); is("nothing said: it stays", 0, gone("T:fw3")); is("and can be written", 1, Fw('w', n, "x", 0)); Fw('c', n, 0, 0); is("closed by the library", 1, gone("T:fw3")); }
    else if (!strcmp(c, "logs")) {
        run("C:forwhom log L"); is("log of the setup, after a client's end", 2, Fw('L', 0, "b\n", 0)); is("its text whole", 1, says("T:fw.setlog", "a\nb\n"));
        run("C:forwhom log l"); is("log of a client's call, nothing said, after his end", 2, Fw('l', 0, "b\n", 0)); is("its text whole", 1, says("T:fw.latelog", "a\nb\n")); }
    else if (!strcmp(c, "old")) {
        run("C:forwhom open O T:fw4"); n = noted("FWN"); run("C:forwhom third"); m = noted("FWM");
        is("C's file is not on the old number", 1, m != n); is("B reads by the old number, C lives", 99, noted("FWR")); is("  errno", EBADF, noted("FWE")); is("B writes by it", 99, noted("FWW")); is("C's file as C wrote it", 1, says("T:fw5", "of C")); }
    else if (!strcmp(c, "free")) {
        run("C:forwhom open O T:fw6"); n = noted("FWN"); is("the library closes it: an error", -1, Fw('c', n, 0, 0)); is("  errno", EBADF, Fw('e', 0, 0, 0));
        m = Fw('o', 0, "T:fw7", 0); is("and the number can be had again", n, m); Fw('c', m, 0, 0); gone("T:fw7"); }
    else if (!strcmp(c, "dup")) {
        run("C:forwhom duped"); n = noted("FWN"); m = noted("FWM");
        is("the lent one: an error", -1, rd(n, b)); is("  errno", EBADF, Fw('e', 0, 0, 0)); is("the independent one carries no word", 0, Fw('G', m, 0, 0)); is("  is written", 3, Fw('w', m, "+B\n", 0));
        Fw('s', m, 0, 0); is("  is read", 7, rd(m, b)); is("  the same file", 0, strcmp(b, "of A+B\n")); is("  keeps the file open", 0, gone("T:fw8")); is("  closes", 0, Fw('c', m, 0, 0)); is("  and then it is closed", 1, gone("T:fw8")); }
    else if (!strcmp(c, "wait")) {
        note("FWR", 0); note("FWD", 0); nil = Open("NIL:", MODE_NEWFILE); { struct TagItem t[] = { { SYS_Asynch, TRUE }, { SYS_Input, (IPTR)Open("NIL:", MODE_OLDFILE) }, { SYS_Output, (IPTR)nil }, { TAG_DONE } }; fflush(stdout); SystemTagList("C:forwhom outer", t); }
        for (i = 0; i < 30 && !noted("FWD"); i++) Delay(10); is("he ends while another one waits in read()", 1, noted("FWD")); printf("    the read has %s\n", noted("FWR") ? "ended" : "not ended");
        Fw('w', Fw('q', 0, 0, 0), "late", 0); for (i = 0; i < 30 && !(noted("FWR") && noted("FWD")); i++) Delay(10);
        printf("    after something was written: he %s, the read gave %ld, errno %ld\n", noted("FWD") ? "ended" : "HANGS", (long)noted("FWR") - 100, (long)noted("FWE")); Fw('c', Fw('q', 0, 0, 0), 0, 0); for (i = 0; i < 20 && !noted("FWR"); i++) Delay(10); printf("    after the other end was closed: the read gave %ld, errno %ld\n", (long)noted("FWR") - 100, (long)noted("FWE")); }
    else if (!strcmp(c, "mask")) {
        Fw('m', 022, 0, 0); run("C:forwhom masked 63 O T:fwa"); is("he 077, library 022: for him (384 = 600)", 0600, mode("T:fwa")); run("C:forwhom masked 63 o T:fwb"); is("  its own (420 = 644)", 0644, mode("T:fwb")); Fw('c', noted("FWN"), 0, 0);
        Fw('m', 077, 0, 0); run("C:forwhom masked 18 O T:fwc"); is("he 022, library 077: for him", 0644, mode("T:fwc")); run("C:forwhom masked 18 o T:fwd"); is("  its own", 0600, mode("T:fwd")); Fw('c', noted("FWN"), 0, 0);
        run("C:forwhom masked 0 f T:fwe"); is("he 000, library 077, said by fcntl() after the making", 0600, mode("T:fwe"));
        Fw('m', 022, 0, 0); is("both masks as they were", 022, Fw('m', 022, 0, 0)); gone("T:fwa"); gone("T:fwb"); gone("T:fwc"); gone("T:fwd"); gone("T:fwe"); }
    else if (!strcmp(c, "none")) {
        Fw('m', 027, 0, 0); run("C:forwhomdos"); is("no C library: the library's mask (416 = 640)", 0640, mode("T:fwf")); is("  and closed with him", 1, gone("T:fwf")); Fw('m', 022, 0, 0); }
    else if (!strcmp(c, "child")) {
        run("C:forwhom child"); is("opened in a child, the child over, the parent uses it", 3, noted("FWR")); is("  the child's own mask", 0600, noted("FWM")); is("  closed with the parent's program", 1, gone("T:fwg")); }
    else if (!strcmp(c, "stream")) {
        run("C:forwhom open F T:fwh"); n = noted("FWN"); is("fputs() after his end", -1, (int)Fw('P', n, "no", 0)); is("fclose(): an error", -1, (int)Fw('C', n, 0, 0)); is("  errno", EBADF, Fw('e', 0, 0, 0)); is("  what he had written is there", 1, says("T:fwh", "of A")); is("  and closed", 1, gone("T:fwh")); }
    else if (!strcmp(c, "self")) {
        i = open("T:fwi", O_CREAT | O_RDWR | O_FORCALLER, 0666); is("a program says it for itself: no effect", 0, fcntl(i, F_GETFD)); close(i); gone("T:fwi"); }
    else if (!strcmp(c, "chain")) {
        run("C:forwhom log g"); k = (int)Fw('g', 0, "b\n", 0); is("a library's own log by z1, after a client's end", 2, k); printf("    errno %ld\n", (long)Fw('e', 0, 0, 0)); }
    else if (!strcmp(c, "gz")) {
        run("C:forwhom gzopen"); is("gzopen() forgotten: closed with him", 1, gone("T:fwj")); run("C:forwhom gzmask"); is("gzopen() under umask 077", 0600, mode("T:fwk")); gone("T:fwk");
        note("FWR", 0); run("C:forwhom gzlend"); run("C:forwhom gzthird"); is("a lent gzFile after his end, C has one open: not C's file", 0, noted("FWW")); is("  an error", 99, noted("FWR")); }
    else { printf("  what?\n"); wrong++; }
    return 0;
}
static int todo(int argc, char **argv)
{
    const char *c = argc > 1 ? argv[1] : ""; char b[20]; IPTR n; int i;
    if (!strcmp(c, "judge")) { for (i = 2; i < argc; i++) judge(argv[i]); printf("forwhom: %s\n", wrong ? "NOT RIGHT" : "all right"); return wrong ? 10 : 0; }
    if (!strcmp(c, "open")) { n = Fw(argv[2][0], 0, argv[3], 0); note("FWN", n); if (argv[2][0] == 'F') Fw('P', n, "of A", 0); else if (Fw('w', n, "of A", 0) != 4) puts("  A CAN NOT WRITE"); }
    else if (!strcmp(c, "log")) { if (Fw(argv[2][0], 0, "a\n", 0) != 2) puts("  THE LOG FAILS AT ONCE"); }
    else if (!strcmp(c, "third")) { n = Fw('O', 0, "T:fw5", 0); note("FWM", n); Fw('w', n, "of C", 0); Fw('s', n, 0, 0); run("C:forwhom old"); }
    else if (!strcmp(c, "old")) { reader(); note("FWW", Fw('w', noted("FWN"), "bad", 0) + 100); }
    else if (!strcmp(c, "duped")) { n = Fw('O', 0, "T:fw8", 0); note("FWN", n); Fw('w', n, "of A", 0); run("C:forwhom dupe"); }
    else if (!strcmp(c, "dupe")) note("FWM", Fw('d', noted("FWN"), 0, 0));
    else if (!strcmp(c, "waited")) { BPTR out = Open("NIL:", MODE_NEWFILE); struct TagItem t[] = { { SYS_Asynch, TRUE }, { SYS_Input, (IPTR)Open("NIL:", MODE_OLDFILE) }, { SYS_Output, (IPTR)out }, { TAG_DONE } };
        note("FWN", Fw('p', 0, 0, 0)); SystemTagList("C:forwhom reads", t); Delay(50); }
    else if (!strcmp(c, "reads")) reader();
    else if (!strcmp(c, "outer")) { run("C:forwhom waited"); note("FWD", 1); }
    else if (!strcmp(c, "masked")) { umask(atoi(argv[2])); note("FWN", Fw(argv[3][0], 0, argv[4], 0)); }
    else if (!strcmp(c, "child")) { pid_t p; volatile IPTR v; Fw('e', 0, 0, 0); if (!(p = vfork())) { umask(077); v = Fw('O', 0, "T:fwg", 0); _exit(0); } waitpid(p, &i, 0); note("FWR", Fw('w', v, "abc", 0)); note("FWM", mode("T:fwg")); }
    else if (!strcmp(c, "gzopen")) { gzFile g = gzopen("T:fwj", "wb"); gzputs(g, "left open\n"); }
    else if (!strcmp(c, "gzmask")) { gzFile g; umask(077); g = gzopen("T:fwk", "wb"); gzputs(g, "mine\n"); gzclose(g); }
    else if (!strcmp(c, "gzlend")) { gzFile g; int f = open("T:fwl", O_CREAT | O_TRUNC | O_WRONLY, 0666); write(f, "of A", 4); close(f); note("FWN", (IPTR)gzopen("T:fwl", "rb")); }
    else if (!strcmp(c, "gzthird")) { int f = open("T:fwm", O_CREAT | O_TRUNC | O_WRONLY, 0666); write(f, "of C", 4); close(f); gzopen("T:fwm", "rb"); run("C:forwhom gzread"); }
    else if (!strcmp(c, "gzread")) { memset(b, 0, 20); i = gzread((gzFile)noted("FWN"), b, 19); note("FWR", i + 100); note("FWW", !strcmp(b, "of C")); }
    else if (!strcmp(c, "many")) { int k = argc > 2 ? atoi(argv[2]) : 200, first = open("T:fwp", O_CREAT | O_RDWR, 0666), last, lib = (int)Fw('o', 0, "T:fwq", 0), lib2; IPTR a, z; close(first); Fw('c', lib, 0, 0); run("C:forwhom open O T:fwr0"); a = AvailMem(MEMF_ANY);
        for (i = 1; i <= k; i++) { run("C:forwhom open O T:fwr%d", i); } z = AvailMem(MEMF_ANY); last = open("T:fwp", O_CREAT | O_RDWR, 0666); lib2 = (int)Fw('o', 0, "T:fwq", 0); for (n = i = 0; i <= k; i++) { sprintf(b, "T:fwr%d", i); n += !gone(b); }
        printf("  %d programs forgot one file each: still open %d; a program's next number %d, before %d; the library's %d, before %d; memory for each %ld\n", k + 1, (int)n, last, first, lib2, lib, (long)(a - z) / k); }
    return 0;
}
int main(int argc, char **argv) { int r; if (!(ForwhomBase = OpenLibrary("forwhom.library", 0))) { puts("NO LIBRARY"); return 20; } r = todo(argc, argv); CloseLibrary(ForwhomBase); return r; }
