/* Original project material, MIT licence. Reports through dos.library, so that
 * no report depends on what is tested. Each line is "key value". */
#include <proto/dos.h>
#include <proto/exec.h>
#define S(x) ((CONST_STRPTR)(x))
static void note_(const char *format, IPTR *args)
{
    BPTR f = Open(S(LOG), MODE_READWRITE);
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}
#define note(...) do { IPTR a_[] = { __VA_ARGS__, 0 }; note_((const char *)a_[0], a_ + 1); } while (0)
#define F(x) (IPTR)(x)
static __attribute__((unused)) void give_signal(const char *name)
{
    char p[48] = "SYS:out/sig-", *q = p + 12;
    BPTR f;
    while ((*q++ = *name++)) ;
    if ((f = Open(S(p), MODE_NEWFILE))) Close(f);
}
static __attribute__((unused)) int await_signal(const char *name, int seconds)
{
    char p[48] = "SYS:out/sig-", *q = p + 12;
    BPTR f = BNULL;
    int i;
    while ((*q++ = *name++)) ;
    for (i = 0; i < seconds * 10 && !f; i++) if ((f = Lock(S(p), SHARED_LOCK))) UnLock(f); else Delay(5);
    return f != BNULL;
}
