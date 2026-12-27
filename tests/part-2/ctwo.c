/* Original project material, MIT licence. Step 2 of part 2: an ordinary C program that also opens stdc and stdcio itself. Two openings have to stay two states.
 * Its output has to be the same on every system, in the same order: also what comes at the end.   ctwo [exit] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <proto/exec.h>
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#define CALL(b, lvo, type) (LT_base = (b), LT_code = __AROS_GETVECADDR(b, lvo), (type)(void *)light)
enum { L_rand = 322, L_srand };
static void check(const char *what, int ok) { printf("%s %s\n", ok ? "ok " : "NOT", what); }
static void last(void) { printf("atexit: after main\n"); printf("no newline at the end"); }
static void first(void) { printf("atexit: last of all\n"); }
int main(int argc, char **argv)
{
    int want[3], i, errno_at_start = errno; struct Library *a, *b, *c; char buf[60]; FILE *f;
    check("errno is 0 at the start", errno_at_start == 0); atexit(first); atexit(last);
    srand(5); for (i = 0; i < 3; i++) want[i] = rand();
    srand(5); a = OpenLibrary("stdc.library", 0); b = OpenLibrary("stdc.library", 0); check("both open, and two bases", a && b && a != b);
    CALL(a, L_srand, void (*)(unsigned))(99); CALL(b, L_srand, void (*)(unsigned))(5); CALL(a, L_rand, int (*)(void))();
    check("rand() of the program goes on undisturbed", rand() == want[0]); check("that of the second opening too", CALL(b, L_rand, int (*)(void))() == want[0]);
    CloseLibrary(a); check("and after the first is closed", rand() == want[1]); CloseLibrary(b); check("and the second", rand() == want[2]);
    a = OpenLibrary("stdc.library", 0); CALL(a, L_srand, void (*)(unsigned))(7); check("opened again: a new state", rand() != 0); CloseLibrary(a);
    a = OpenLibrary("stdcio.library", 0); b = OpenLibrary("stdcio.library", 0); c = OpenLibrary("posixc.library", 0); check("two openings of stdcio, two bases", a && b && a != b); CloseLibrary(a); printf("written after stdcio was closed\n"); CloseLibrary(c); CloseLibrary(b);
    if ((f = fopen("T:ctwo", "w"))) { fputs("left in the buffer", f); fclose(f); } buf[0] = 0; if ((f = fopen("T:ctwo", "r"))) fgets(buf, 60, f); check("file written and read", !strcmp(buf, "left in the buffer"));
    if (f) fclose(f); f = fopen("T:ctwo2", "w"); if (f) fputs("never closed", f);      /* the end has to write it: see the second run */
    errno = 0; if (!fopen("T:none/none", "r")) check("errno reaches the program", errno != 0);
    if (argc > 1) exit(3); return 3;
}
