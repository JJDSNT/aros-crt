/* Original project material, MIT licence.
 *
 * T22, QA-038 and 087: a new key reads NULL. docs/complementary-test-set.md
 *   t22 a|b real|pass|wrong
 *     a       a key is deleted and created again; main() and a pthread held values
 *     b       keyprobe.library, which has a key, is unloaded and loaded again;
 *             a process that had stored a value lives on
 *     pass    nothing had been stored
 *     wrong   WRONG CASE: stored again just before reading
 */
#define LOG "SYS:out/t22.log"
#include "note.h"
#include <dos/dostags.h>
#include <pthread.h>
#include <proto/keyprobe.h>

struct Library *KeyProbeBase;
static struct Task *parent;
static pthread_key_t key;
static char how;
static volatile int step, stored;
static void *volatile seen;
static void unload(const char *name)
{
    /* As the system does when memory is short, but this library only: asking for
       all memory at once, early after the start, sometimes stops the guest. */
    struct Library *l;
    Forbid(); l = (struct Library *)FindName(&SysBase->LibList, S(name)); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit();
}
static void until(int n) { while (step < n) Delay(1); }
static void *holder(void *arg)
{
    if (how != 'p') { pthread_setspecific(key, (void *)0x222); stored += pthread_getspecific(key) == (void *)0x222; } else stored++;
    step = 1; until(2);
    if (how == 'w') pthread_setspecific(key, (void *)0x222);
    seen = pthread_getspecific(key);
    return arg;
}
static void a(void)
{
    pthread_t t;
    void *mine;
    pthread_key_t old;
    pthread_key_create(&key, NULL); old = key;
    if (how != 'p') { pthread_setspecific(key, (void *)0x111); stored += pthread_getspecific(key) == (void *)0x111; } else stored++;
    if (pthread_create(&t, NULL, holder, NULL)) return;
    until(1);
    pthread_key_delete(key); pthread_key_create(&key, NULL);
    note(F("record same number %p\n"), key == old);
    if (how == 'w') pthread_setspecific(key, (void *)0x111);
    mine = pthread_getspecific(key);
    step = 2; pthread_join(t, NULL);
    note(F("main %p\nother %p\n"), F(mine), F(seen));
}
static void survivor(void)
{
    struct Library *b = OpenLibrary(S("keyprobe.library"), 0);
    if (how != 'p') { KeySet((APTR)0x777); stored += KeyGet() == (APTR)0x777; } else { KeyGet(); stored++; }
    CloseLibrary(b);
    Signal(parent, SIGBREAKF_CTRL_E); Wait(SIGBREAKF_CTRL_F);
    b = OpenLibrary(S("keyprobe.library"), 0);
    if (how == 'w') KeySet((APTR)0x777);
    seen = KeyGet();
    CloseLibrary(b);
    Forbid(); Signal(parent, SIGBREAKF_CTRL_E);
}
/* Another task stores a value first, as in a library that is in use. Without
   that, libpthread does not look at the survivor's slot at all. */
static void third(void) { KeySet((APTR)1); Forbid(); Signal(parent, SIGBREAKF_CTRL_E); }
static void b(void)
{
    struct Task *t;
    int there;
    if (!(KeyProbeBase = OpenLibrary(S("keyprobe.library"), 0))) return;
    t = (struct Task *)CreateNewProcTags(NP_Entry, (IPTR)survivor, NP_Name, (IPTR)"t22 survivor", NP_StackSize, 65536, TAG_DONE);
    Wait(SIGBREAKF_CTRL_E);
    CloseLibrary(KeyProbeBase);
    unload("keyprobe.library");
    Forbid(); there = FindName(&SysBase->LibList, S("keyprobe.library")) != NULL; Permit();
    note(F("unloaded %p\n"), !there);
    if (!(KeyProbeBase = OpenLibrary(S("keyprobe.library"), 0))) return;
    CreateNewProcTags(NP_Entry, (IPTR)third, NP_Name, (IPTR)"t22 third", NP_StackSize, 65536, TAG_DONE); Wait(SIGBREAKF_CTRL_E);
    Signal(t, SIGBREAKF_CTRL_F); Wait(SIGBREAKF_CTRL_E);
    note(F("other %p\n"), F(seen));
    CloseLibrary(KeyProbeBase);
}
int main(int argc, char **argv)
{
    if (argc < 3) return 20;
    parent = FindTask(NULL); how = argv[2][0];
    if (argv[1][0] == 'a') a(); else b();
    note(F("stored %p\ndone\n"), stored);
    return 0;
}
