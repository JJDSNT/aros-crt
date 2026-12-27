/* Original project material, MIT licence. Does a function of a C library need its table to lie in front of its state?
 * Copies of the bases are made with NO table: a guard with a pattern lies there. Each function is taken from the table of the ordinary base
 * and called with the address of the copy, as a changed stub would do it. Right if the results are right, the state is the copy's own, and the guard is whole.
 * lighttab wrong: the wrong case. A call through the guard's place is made a counted fault: the check of the guard has to report it */
#include "probe.h"
#include "__stdc_intbase.h"
#include <errno.h>
#include <fcntl.h>
void *volatile LT_base, *volatile LT_code; void light(void);
#if defined(__x86_64__)
asm(".text\nlight:\n movabsq $LT_code,%r11\n movq (%r11),%r10\n movabsq $LT_base,%r11\n movq (%r11),%r11\n jmp *%r10\n");
#elif defined(__mc68000)
asm(".text\nlight:\n move.l LT_code,%a1\n move.l LT_base,%a0\n jmp (%a1)\n");
#elif defined(__aarch64__)
asm(".text\n.align 2\nlight:\n ldr x17,=LT_code\n ldr x17,[x17]\n ldr x16,=LT_base\n ldr x16,[x16]\n br x17\n.ltorg\n");
#endif
#define GUARD 8192
static struct Library *cut(struct Library *full)
{ ULONG i; UBYTE *m = AllocMem(GUARD + full->lib_PosSize, MEMF_ANY | MEMF_CLEAR); if (!m) return NULL; for (i = 0; i < GUARD; i++) m[i] = 0xA5; CopyMem(full, m + GUARD, full->lib_PosSize); return (struct Library *)(m + GUARD); }
static int whole(struct Library *l) { ULONG i; UBYTE *m = (UBYTE *)l - GUARD; for (i = 0; i < GUARD; i++) if (m[i] != 0xA5) return 0; return 1; }
#define CALL(full, copy, lvo, type) (LT_base = (copy), LT_code = __AROS_GETVECADDR(full, lvo), (type)(void *)light)
static int bad; static void check(const char *t, int ok) { if (!ok) bad++; say(S("%s %s\n"), S(ok ? "ok " : "NOT"), S(t)); }
static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static LONG run(char *args, ULONG length)
{
    struct Library *s = OpenLibrary("stdc.library", 0), *p = OpenLibrary("posixc.library", 0), *a, *b, *pc; int r1, r2, r3, i, fd; char buf[64], *q; void *m; long v;
    if (!s || !p) return 20; a = cut(s); b = cut(s); pc = cut(p); if (!a || !b || !pc) return 20;
    CALL(s, a, 323, void (*)(unsigned))(7); CALL(s, b, 323, void (*)(unsigned))(7); CALL(s, s, 323, void (*)(unsigned))(99);
    r1 = CALL(s, a, 322, int (*)(void))(); r3 = CALL(s, a, 322, int (*)(void))(); r2 = CALL(s, b, 322, int (*)(void))();
    check("srand, rand: two copies have a state each", r1 == r2 && r1 != r3);
    m = CALL(s, a, 326, void *(*)(size_t))(3000); check("malloc", m != NULL); for (i = 0; m && i < 3000; i++) ((UBYTE *)m)[i] = i; CALL(s, b, 325, void (*)(void *))(m);
    v = CALL(s, a, 318, long (*)(const char *, char **, int))("99999999999999999999999", NULL, 10); check("strtol, and errno", v == __LONG_MAX__ && *CALL(s, a, 527, int *(*)(void))() == ERANGE);
    CALL(s, a, 305, int (*)(char *, size_t, const char *, ...))(buf, sizeof buf, "%d %s %.2f", 42, "xyz", 1.5); check("snprintf, variable arguments and floating point", same(buf, "42 xyz 1.50"));
    q = CALL(s, a, 367, char *(*)(char *, const char *))(buf, " "); check("strtok, first", q && same(q, "42")); { char o[8] = "p q"; CALL(s, b, 367, char *(*)(char *, const char *))(o, " "); }
    q = CALL(s, a, 367, char *(*)(char *, const char *))(NULL, " "); check("strtok goes on in its own copy", q && same(q, "xyz"));
    q = CALL(s, a, 110, char *(*)(int, const char *))(0, NULL); check("setlocale", q && *q);
    fd = CALL(p, pc, 68, int (*)(const char *, int, ...))("T:lighttab", O_RDWR | O_CREAT | O_TRUNC, 0644); check("posixc open", fd >= 0);
    check("posixc write", CALL(p, pc, 726, long (*)(int, const void *, size_t))(fd, "hello", 5) == 5); CALL(p, pc, 690, off_t (*)(int, off_t, int))(fd, 0, 0);
    buf[5] = 0; check("posixc read", CALL(p, pc, 700, long (*)(int, void *, size_t))(fd, buf, 5) == 5 && same(buf, "hello")); check("posixc close", !CALL(p, pc, 645, int (*)(int))(fd));
    q = CALL(p, pc, 669, char *(*)(char *, size_t))(buf, sizeof buf); check("posixc getcwd", q && *q);
    if (args[0] == 'w') ((UBYTE *)a)[-100] = 0;
    check("nothing was written where the tables would be", whole(a) && whole(b) && whole(pc));
    say(S("bytes: stdc table %id base %id, posixc table %id base %id\n"), s->lib_NegSize, s->lib_PosSize, p->lib_NegSize, p->lib_PosSize);
    CloseLibrary(p); CloseLibrary(s); say(S("%ld wrong\n"), bad); return bad ? 10 : 0;
}
