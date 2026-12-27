/* Original project material, MIT licence. What a pool of exec costs: puddles of 65536,
 * 4096 and 1024 bytes; nothing in it, one block of 100, and the two that mown.library forgets. */
#define LOG "SYS:out/mpool.log"
#include "../qualification/cases/note.h"
int main(void)
{
    static const int size[3] = { 65536, 4096, 1024 }; int i;
    for (i = 0; i < 3; i++) {
        IPTR a = AvailMem(MEMF_ANY), b, c, d; APTR p = CreatePool(MEMF_ANY | MEMF_SEM_PROTECTED, size[i], size[i] / 16);
        b = AvailMem(MEMF_ANY); AllocPooled(p, 100); c = AvailMem(MEMF_ANY); AllocPooled(p, 1016); AllocPooled(p, 516); d = AvailMem(MEMF_ANY);
        note(F("puddle %p empty %p one %p three %p"), size[i], a - b, a - c, a - d); DeletePool(p); note(F(" left %p\n"), a - AvailMem(MEMF_ANY));
    }
    return 0;
}
