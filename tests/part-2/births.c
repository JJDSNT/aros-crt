/* Original project material, MIT licence. Step 5, H5: where does a missing allocation refuse something? Each allocation of the acting tasks fails in turn.
 * births r   a program is run by RunCommand()        births l   giveone.library is loaded and opened     births o   it is opened again, loaded and open
 * A number after l: begin with that allocation; without it l lists their sizes only. The first ones read the file, and emul-handler does not survive that they fail.
 * births x   x86_64: as l, the first allocation of each size fails that step 4 has in its list and that no file needs
 * Says how many allocations there are, which refuse, and how many bytes are out at most at the same time. Compare with the unchanged system. */
#include "probe.h"
#define ONE "giveone.library"
static struct Task *me, *daemon; static APTR old, oldfree; static volatile int on, left, count, hit, ran; static volatile SIPTR out, peak; static volatile IPTR where; static ULONG sizes[400]; static int start_at; static volatile IPTR bysize;
static int ours(void) { struct Task *t = FindTask(NULL); return on && (t == me || t == daemon); }
static AROS_LH2(APTR, poor, AROS_LHA(IPTR, size, D0), AROS_LHA(ULONG, flags, D1), struct ExecBase *, SysBase, 33, Exec)
{ AROS_LIBFUNC_INIT APTR p; int mine = ours(); if (mine) { if (count < 400) sizes[count] = size; count++; if (bysize ? bysize == size : left > 0 && !--left) { hit = 1; where = size; bysize = 0; return NULL; } } p = AROS_CALL2(APTR, old, AROS_LCA(IPTR, size, D0), AROS_LCA(ULONG, flags, D1), struct ExecBase *, SysBase); if (mine && p) { Forbid(); out += size; if (out > peak) peak = out; Permit(); } return p; AROS_LIBFUNC_EXIT }
static AROS_LH2(void, back, AROS_LHA(APTR, p, A1), AROS_LHA(IPTR, size, D0), struct ExecBase *, SysBase, 35, Exec)
{ AROS_LIBFUNC_INIT if (p && ours()) { Forbid(); out -= size; Permit(); } AROS_CALL2NR(void, oldfree, AROS_LCA(APTR, p, A1), AROS_LCA(IPTR, size, D0), struct ExecBase *, SysBase); AROS_LIBFUNC_EXIT }
static int there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, ONE); Permit(); return l != NULL; }
static void unload(void) { struct Library *l; int i; for (i = 0; i < 50 && there(); i++) { Forbid(); l = (struct Library *)FindName(&SysBase->LibList, ONE); if (l && !l->lib_OpenCnt) RemLibrary(l); Permit(); Delay(1); } }
static int act(int what, BPTR seg, int n)
{
    struct Library *l; int ok; if (what == 'l' || what == 'x') unload(); ran = hit = count = 0; out = peak = 0; left = n; on = 1;
    if (what == 'r') { struct DosLibrary *d = DOSBase; RunCommand(seg, 65536, "C\n", 2); on = 0; DOSBase = d; /* the child is this code as well, and may have got none */ ok = ran; } else { l = OpenLibrary(ONE, 0); on = 0; ok = l != NULL; if (l) CloseLibrary(l); }
    left = 0; return ok;
}
static LONG run(char *args, ULONG length)
{
    struct Library *keep, *std; int n, a, refused; BPTR seg; char what;
    if (args[0] == 'C') { ran = 1; return 0; }
    me = FindTask(NULL); daemon = FindTask("Lib & Dev Loader Daemon"); seg = Cli()->cli_Module; std = OpenLibrary("stdc.library", 0);
    Forbid(); old = SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, AROS_SLIB_ENTRY(poor, Exec, 33)); oldfree = SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, AROS_SLIB_ENTRY(back, Exec, 35)); Permit();
    for (a = 0; args[a] > ' '; a++) { if (args[a] == 'x') { static const int own[] = { 384, 112, 80, 272, 648, 8152, 96 }; int j; say(S("load a library, the first allocation of a size fails:")); for (j = 0; j < 2; j++) act('x', seg, 0); for (j = 0; j < 7; j++) { int ok; unload(); bysize = own[j]; ok = act('x', seg, 0); bysize = 0; say(S(" %id %s;"), (IPTR)own[j], S(!hit ? "does not come" : ok ? "opened" : "REFUSED")); } say(S("\n")); continue; } if (args[a] >= '0' && args[a] <= '9') continue; what = args[a]; for (start_at = 0, n = a + 1; args[n] >= '0' && args[n] <= '9'; n++) start_at = start_at * 10 + args[n] - '0'; keep = what == 'o' ? OpenLibrary(ONE, 0) : NULL; act(what, seg, 0); act(what, seg, 0);
        say(S("%s: %id allocations, at most "), S(what == 'r' ? "run a program" : what == 'l' ? "load a library" : "open it again"), (IPTR)count); say(S("%id bytes at once"), (IPTR)peak); if (!start_at) { start_at = 1; if (what == 'l') { say(S("; sizes:")); for (n = 0; n < count && n < 400; n++) say(S(" %id"), (IPTR)sizes[n]); say(S("\n")); if (keep) CloseLibrary(keep); continue; } } say(S("; refuses at"));
        for (n = start_at, refused = 0; n < 300; n++) { int ok = act(what, seg, n); if (!hit) break; if (!ok) { refused++; say(S(" %id(%id)"), (IPTR)n, where); } }
        say(S("\n   refused %id of %id\n"), (IPTR)refused, (IPTR)n - 1); if (keep) CloseLibrary(keep); }
    Forbid(); SetFunction((struct Library *)SysBase, -35 * LIB_VECTSIZE, oldfree); SetFunction((struct Library *)SysBase, -33 * LIB_VECTSIZE, old); Permit(); if (std) CloseLibrary(std); return 0;
}
