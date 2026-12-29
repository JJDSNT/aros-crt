/* Original project material, MIT licence. Client of cend.library. docs/slice-4-libraries.md
 *   cuse one STEPS     o open   c close   u unload   then as in cend.cpp: g s t A m M a e v; w is the block of M whole?  F free it   l show and delete the log   f show the file of C
 *   cuse serve MODE N HOLD   a server: this program lives on through N rounds; bytes for each round between round 5 and the last. HOLD: -1 as built, 0 the rule of 2013 (gone with the library)
 *        t loads, uses, unloads   m the library forgets 1000 bytes   M it gives 1000 and the server frees them after the unloading   G and the server does not   o opens it once, then others do m */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <exec/memory.h>
#include <exec/semaphores.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dostags.h>
struct Library *CendBase; IPTR Do(int what, int n);
static struct Library *there(void) { struct Library *l; Forbid(); l = (struct Library *)FindName(&SysBase->LibList, "cend.library"); Permit(); return l; }
static int unload(void) { int i; struct Library *l; for (i = 0; i < 50 && there(); i++) { Forbid(); if ((l = there()) && !l->lib_OpenCnt) RemLibrary(l); Permit(); if (there()) Delay(1); } return !there(); }
static void show(const char *name) { char b[100]; BPTR f = Open(name, MODE_OLDFILE); while (f && FGets(f, b, 100)) printf("      %s", b); if (!f) printf("      (none)\n"); else Close(f); DeleteFile(name); fflush(stdout); }
static IPTR quiet(void) { IPTR a, b = AvailMem(MEMF_ANY); int i, same = 0; for (i = 0; i < 60 && same < 4; i++) { Delay(2); a = AvailMem(MEMF_ANY); same = a == b ? same + 1 : 0; b = a; } return b; }
static int whole(char *p, int n) { int i; for (i = 0; p && i < n; i++) if (p[i] != (char)(i * 7)) return 0; return p != NULL; }
static void churn(void) { static APTR a[300]; int i; for (i = 0; i < 300; i++) if ((a[i] = AllocMem(i % 2 ? 1040 : 5200, MEMF_ANY))) memset(a[i], 0xAA, i % 2 ? 1040 : 5200); for (i = 0; i < 300; i++) if (a[i]) FreeMem(a[i], i % 2 ? 1040 : 5200); }
int main(int argc, char **argv)
{
    char *s, *block = NULL, how; int i, n; IPTR at = 0; static struct SignalSemaphore hold;
    if (argc < 3) return 5;
    if (!strcmp(argv[1], "one")) {
        for (s = argv[2]; *s; s++) switch (*s) {
        case 'o': if (!(CendBase = OpenLibrary("cend.library", 0))) { printf("   NO LIBRARY\n"); return 20; } break;
        case 'c': CloseLibrary(CendBase); break;
        case 'u': printf("   unloaded: %s\n", unload() ? "yes" : "NO"); break;
        case 'l': show("T:cend.log"); break;   case 'f': show("T:cend.file"); break;
        case 'M': block = (char *)Do('M', 1000); break;   case 'w': churn(); printf("   block %s\n", whole(block, 1000) ? "whole" : "LOST"); break;   case 'F': free(block); break;
        default: printf("   %c ", *s); fflush(stdout); printf("%ld\n", (long)Do(*s, 1000));
        }
        return 0;
    }
    how = argv[2][0]; n = argc > 3 ? atoi(argv[3]) : 25;
    if (argc > 4 && atoi(argv[4]) >= 0) { InitSemaphore(&hold); hold.ss_Link.ln_Name = "crt.slice.holder"; hold.ss_Link.ln_Pri = atoi(argv[4]); AddSemaphore(&hold); }
    if (how == 'o') { CendBase = OpenLibrary("cend.library", 0); Do('v', 0); CloseLibrary(CendBase); unload(); }
    for (i = 1; i <= n; i++) {
        if (how == 'o') SystemTags("cuse one omcu >NIL:", TAG_DONE);
        else { if (!(CendBase = OpenLibrary("cend.library", 0))) return 20; Do('v', 0); if (how == 'm') Do('m', 1000); if (how == 'M' || how == 'G') block = (char *)Do('M', 1000);
            CloseLibrary(CendBase); if (!unload()) printf("   NOT UNLOADED\n"); if (how == 'M' && (argc < 5 || atoi(argv[4]))) free(block); }
        if (i == 5) at = quiet();
    }
    printf("   serve %c%s: %ld bytes a round\n", how, argc > 4 ? argv[4] : "", (long)(at - quiet()) / (n - 5)); if (hold.ss_Link.ln_Name) RemSemaphore(&hold);
    return 0;
}
