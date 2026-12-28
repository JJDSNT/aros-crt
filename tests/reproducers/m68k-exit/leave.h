/* What qprog.c does in place of Exit(0). -DOWN_A2: A2 points to memory of its own; else as the compiler leaves it. */
#include <proto/dos.h>
static ULONG quiet_place[128];
static void leave(void)
{
    register struct DosLibrary *b __asm__("a6") = DOSBase;
    register LONG code __asm__("d1") = 0;
#ifdef OWN_A2
    register void *a2 __asm__("a2") = &quiet_place[64];
    __asm__ volatile ("jsr %%a6@(-144)" : : "r"(b), "r"(code), "r"(a2) : "a0", "a1", "d0", "memory", "cc");
#else
    __asm__ volatile ("jsr %%a6@(-144)" : : "r"(b), "r"(code) : "a0", "a1", "d0", "memory", "cc");
#endif
    (void)quiet_place;
}
