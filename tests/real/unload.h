/* Original project material, MIT licence. */
#include <exec/execbase.h>
static struct Task *u_me; static volatile int u_armed, u_waits; static APTR u_old;
static ULONG u_wait(ULONG set, APTR base) { if (u_armed && SysBase->TDNestCnt >= 0 && FindTask(NULL) == u_me) u_waits++; return ((ULONG (*)(ULONG, APTR))u_old)(set, base); }   /* x86_64 */
static void unload_library(const char *name)
{
    struct Library *l; int there; u_me = FindTask(NULL); u_waits = 0;
    Forbid(); u_old = SetFunction((struct Library *)SysBase, -53 * LIB_VECTSIZE, (APTR)u_wait); Permit();
    Forbid(); l = (struct Library *)FindName(&SysBase->LibList, S(name)); note(F("unload %s, open count %p\n"), F(name), l ? l->lib_OpenCnt : -1); u_armed = 1;
    if (l && !l->lib_OpenCnt) RemLibrary(l); u_armed = 0; there = FindName(&SysBase->LibList, S(name)) != NULL; Permit();
    Forbid(); SetFunction((struct Library *)SysBase, -53 * LIB_VECTSIZE, u_old); Permit();
    note(F("  there afterwards %p, waits under Forbid %p\n"), there, u_waits); Delay(50);
}
static __attribute__((unused)) void fill_memory(void) { void *o[24]; int k; for (k = 0; k < 24; k++) if ((o[k] = AllocMem(65536, MEMF_ANY))) { ULONG j; for (j = 0; j < 65536; j++) ((UBYTE *)o[k])[j] = 0xAA; } for (k = 0; k < 24; k++) if (o[k]) FreeMem(o[k], 65536); }
/* All free memory but 1 MB, in pieces of 64 KB, then of 4 KB; stops before memory is low, or the system would unload libraries */
static __attribute__((unused)) void flood_memory(void)
{
    static void *o[16384]; static ULONG z[16384]; int k = 0, i; ULONG s = 65536, j;
    while (k < 16384 && AvailMem(MEMF_ANY) > (1 << 20)) {
        if (AvailMem(MEMF_LARGEST) < s) { if (s == 4096) break; s = 4096; continue; }
        if (!(o[k] = AllocMem(s, MEMF_ANY))) break;
        for (j = 0; j < s; j++) ((UBYTE *)o[k])[j] = 0xAA; z[k++] = s;
    }
    note(F("pieces written over %p, free while held %p\n"), k, AvailMem(MEMF_ANY));
    for (i = 0; i < k; i++) FreeMem(o[i], z[i]);
}
