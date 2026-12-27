/* Original project material, MIT licence. F72 by categories: what programs leave behind, the FIRST one included. No program is told to clean up afterwards.
 *   left NAME ARGS...   runs C:NAME in this process 1, 2, 4, 8 and 16 times more, and says after each how many bytes are missing in all, and how many bases of stdc, stdcio and posixc are open
 * The libraries are kept loaded, and one run that ends as it should goes before. The programs: cimp (ordinary C program: only its startup code opens), cexp (opens stdc and posixc itself as well) */
#include "probe.h"
static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static int open_(const char *n) { struct Library *l; int c; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, n); c = l ? l->lib_OpenCnt : 0; Permit(); return c; }
static LONG run(char *args, ULONG length)
{
    static char name[40] = "C:"; static const char *const lib[3] = { "stdc.library", "stdcio.library", "posixc.library" }; char a[60]; int i, k, n, done = 0, was[3]; struct Library *keep[3]; BPTR seg; IPTR m, l; LONG bad = 0;
    for (i = 0; args[i] > ' '; i++) name[2 + i] = args[i]; while (args[i] == ' ') i++; for (n = 0; args[i] && args[i] != '\n' && n < 58; i++) a[n++] = args[i]; a[n++] = '\n'; a[n] = 0;
    if (!(seg = LoadSeg(name))) return 20; for (i = 0; i < 3; i++) keep[i] = OpenLibrary(lib[i], 0);
    RunCommand(seg, 65536, "end\n", 4); RunCommand(seg, 65536, "end\n", 4); for (i = 0; i < 3; i++) was[i] = open_(lib[i]); m = AvailMem(MEMF_ANY);
    RunCommand(seg, 65536, "end\n", 4); l = m - AvailMem(MEMF_ANY); say(S("   one that ends as it should: %id bytes\n"), l); m = AvailMem(MEMF_ANY);
    for (n = 1; n <= 16; n *= 2) { for (; done < n; done++) { int z = 0; while (a[z]) z++; RunCommand(seg, 65536, a, z); } l = m - AvailMem(MEMF_ANY);
        say(S("   %id programs: %id bytes, %id for each; bases: stdc %id stdcio %id posixc %id\n"), (IPTR)n, l, l / n, (IPTR)(open_(lib[0]) - was[0]), (IPTR)(open_(lib[1]) - was[1]), (IPTR)(open_(lib[2]) - was[2])); bad = l != 0 || open_(lib[0]) != was[0] || open_(lib[1]) != was[1] || open_(lib[2]) != was[2]; }
    say(S("%s %s\n"), S(bad ? "NOT zero:" : "ok  zero:"), S(name)); UnLoadSeg(seg); return bad ? 10 : 0;
}
