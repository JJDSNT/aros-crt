/* Original project material, MIT licence. Two programs, one library, what it keeps between two calls. docs/shared-opening-client-state.md
 * usage: suse LIBRARY WHAT      A does its part, has B run (suse LIBRARY WHAT B), and goes on */
#include <errno.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <pwd.h>
#include <proto/exec.h>
#include <proto/dos.h>
struct Library *SlibBase; IPTR Do(int what, IPTR n, char *t);
static char cmd[100];
static void other(void) { fflush(stdout); SystemTagList(cmd, NULL); }
static void say(const char *what, int apart, const char *a) { printf("%s: %s (%s)\n", what, apart ? "apart" : "MIXED", a); }
int main(int argc, char **argv)
{
    int b = argc > 3, w = argv[2][0]; IPTR x, y; char *t = AllocVec(16, MEMF_ANY), *p, u[80]; struct tm *m;   /* B's words stay: whoever goes on with them must not write into free memory */
    if (!(SlibBase = OpenLibrary(argv[1], 0))) { puts("NO LIBRARY"); return 20; }
    snprintf(cmd, sizeof cmd, "C:suse %s %s B", argv[1], argv[2]); strcpy(t, b ? "x y z" : "a b c");
    switch (w) {
    case 'r': Do('R', b ? 99 : 1, 0); Do('r', 0, 0); if (b) break; x = Do('r', 0, 0); Do('R', 1, 0); Do('r', 0, 0); other(); y = Do('r', 0, 0); sprintf(u, "%ld, should be %ld", (long)y, (long)x); say("rand", x == y, u); break;
    case 'k': Do('K', 0, t); if (b) break; other(); p = (char *)Do('k', 0, 0); sprintf(u, "%s, should be b", p ? p : "nothing"); say("strtok", p && *p == 'b', u); break;
    case 'g': m = (struct tm *)Do('g', b ? 1000000000 : 0, 0); if (b) break; other(); sprintf(u, "%d, should be 1970", m->tm_year + 1900); say("gmtime", m->tm_year == 70, u); break;
    case 'e': p = (char *)Do('e', 0, b ? "QVARB" : "QVARA"); if (b) break; other(); snprintf(u, sizeof u, "%.20s, should be value-of-a", p ? p : "nothing"); say("getenv", p && !strcmp(p, "value-of-a"), u); break;
    case 'E': SetVar("QSAME", b ? "other" : "mine", -1, GVF_LOCAL_ONLY); p = (char *)Do('e', 0, "QSAME"); if (b) break; other(); snprintf(u, sizeof u, "%.20s, should be mine", p ? p : "nothing"); say("getenv, one name, two values", p && !strcmp(p, "mine"), u); break;
    case 'G': Do('G', b ? 25 : -5, 0); if (b) break; other(); x = (int)Do('m', 0, 0); sprintf(u, "%ld, should be -1", (long)x); say("signgam", (int)x == -1, u); break;
    case 'T': p = (char *)Do('T', b ? 1205 : 1202, 0); strcpy(u, p); if (b) break; other(); say("strerror of a dos error", !strcmp(p, u), p); break;
    case 's': if (b) { x = Do('H', 0, 0); sprintf(u, "B finds handler %ld, should be 0", (long)x); say("signal", !x, u); break; } Do('s', 1, 0); other(); break;
    case 'l': if (b) { p = (char *)Do('L', 0, 0); snprintf(u, sizeof u, "B's library has %.30s, should be C", p); say("locale of two clients", !strcmp(p, "C"), u); break; }
        Do('l', 0, "C.UTF-8"); p = setlocale(LC_ALL, NULL); snprintf(u, sizeof u, "A's program has %.30s, should be C", p); say("library's locale, own program", !strcmp(p, "C"), u); other(); break;
    case 'p': if (b) break; setlocale(LC_ALL, "C.UTF-8"); printf("program set C.UTF-8, its library has %s\n", (char *)Do('L', 0, 0)); break;
    case 'U': { struct passwd *q = (struct passwd *)Do('U', 0, 0); printf("%s: getpwuid(0): %s\n", b ? "B" : "A", q && q->pw_name ? q->pw_name : "NOTHING"); if (!b) other(); break; }
    case 'a': if (!b) printf("atexit %ld\n", (long)Do('A', 0, 0)); break;
    case 'C': printf("%s -> %s: %ld of 15\n", argv[1], argv[3], (long)Do('C', 0, argv[3])); break;
    case 'F': printf("%s -> %s, FILE: %ld of 15\n", argv[1], argv[3], (long)Do('F', 0, argv[3])); break;
    case 'W': Delay(500); break;
    case 'n': Do('N', b ? 7 : 5, 0); if (b) break; other(); x = Do('n', 0, 0); sprintf(u, "%ld, should be 5", (long)x); say("errno", x == 5, u); break;
    }
    CloseLibrary(SlibBase); return 0;
}
