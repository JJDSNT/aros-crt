/* Original project material, MIT licence.
 * T15: a program that uses a resident library with its own libpthread. */
#include <proto/exec.h>
#include <proto/keyprobe.h>
struct Library *KeyProbeBase;
int main(void)
{
    if (!(KeyProbeBase = OpenLibrary((CONST_STRPTR)"keyprobe.library", 0))) return 20;
    KeyGet(); KeySet((APTR)0x5555);
    CloseLibrary(KeyProbeBase);
    return 0;
}
