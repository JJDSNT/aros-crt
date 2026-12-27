/* Original project material, MIT licence. What a pool of exec costs: puddles of 65536,
 * 4096 and 1024 bytes; nothing in it, one block of 100, and the two that mown.library forgets. */
#include <proto/exec.h>
#include <stdio.h>
int main(void)
{
    static const int size[3] = { 65536, 4096, 1024 }; int i;
    for (i = 0; i < 3; i++) {
        IPTR a = AvailMem(MEMF_ANY), b, c, d; APTR p = CreatePool(MEMF_ANY | MEMF_SEM_PROTECTED, size[i], size[i] / 16);
        b = AvailMem(MEMF_ANY); AllocPooled(p, 100); c = AvailMem(MEMF_ANY); AllocPooled(p, 1016); AllocPooled(p, 516); d = AvailMem(MEMF_ANY);
        printf(("puddle %ld empty %ld one %ld three %ld"), (long)size[i], (long)(a - b), (long)(a - c), (long)(a - d)); DeletePool(p); printf((" left %ld\n"), (long)(a - AvailMem(MEMF_ANY)));
    }
    return 0;
}
