/* Original project material, MIT licence. Client of zstd.library with workers: docs/real-libraries-2.md.
 *   zuse NAME WORD...   whole     compress and unpack 4 MB with 2 workers, tidy up
 *                       leave     give 16 MB of work to the workers, neither wait nor tidy up
 *                       give      make a dictionary object, leave its address for the next client
 *                       take      use the object of the client before
 *                       fill      other memory is written over
 *                       flood     nearly all free memory
 *                       lose      forget 200000 bytes
 *                       unload LIB   as the system does; counts Wait() under Forbid() */
#define LOG "SYS:out/zuse.log"
#include "../qualification/cases/note.h"
#include "unload.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zstd.h>
#include <proto/zstd.h>
struct Library *ZSTDBase;
static unsigned char *text(int size, int seed) { unsigned char *p = malloc(size); int i; unsigned x = seed; for (i = 0; p && i < size; i++) { x = x * 1103515245 + 12345; p[i] = "abcdefghijklmnop "[(x >> 16) % (1 + (i >> 12) % 17)]; } return p; }
static ZSTD_CCtx *context(void) { ZSTD_CCtx *c = ZSTD_createCCtx(); size_t r = c ? ZSTD_CCtx_setParameter(c, ZSTD_c_nbWorkers, 2) : 1; if (c) ZSTD_CCtx_setParameter(c, ZSTD_c_jobSize, 1 << 20); note(F("context %p, workers refused %p\n"), c != NULL, c && ZSTD_isError(r)); return c; }
int main(int argc, char **argv)
{
    int i, n = 4 << 20; size_t r, s; note(F("client %s\n"), F(argv[1]));
    for (i = 2; i < argc; i++) {
        char *w = argv[i];
        if (!strcmp(w, "unload")) { unload_library(argv[++i]); continue; }
        if (!strcmp(w, "fill")) { fill_memory(); continue; }
        if (!strcmp(w, "flood")) { flood_memory(); continue; }
        if (!strcmp(w, "lose")) { char *p = malloc(200000); if (p) memset(p, 1, 200000); continue; }
        if (!ZSTDBase && !(ZSTDBase = OpenLibrary(S("zstd.library"), 0))) { note(F("no library\n"), 0); return 20; }
        if (!strcmp(w, "close")) {   /* closes the library and says what that changed */
            struct Library *root = (struct Library *)FindName(&SysBase->LibList, S("zstd.library")), *sc = (struct Library *)FindName(&SysBase->LibList, S("stdc.library")), *px = (struct Library *)FindName(&SysBase->LibList, S("posixc.library"));
            int a = sc->lib_OpenCnt, b = px->lib_OpenCnt; IPTR m = AvailMem(MEMF_ANY); note(F("base of its own %p, open count %p\n"), ZSTDBase != root, root->lib_OpenCnt);
            CloseLibrary(ZSTDBase); ZSTDBase = NULL; note(F("closed: open count %p, stdc %p to %p, posixc %p to %p, memory back %p\n"), root->lib_OpenCnt, a, sc->lib_OpenCnt, b, px->lib_OpenCnt, AvailMem(MEMF_ANY) - m);
        } else if (!strcmp(w, "whole")) {
            ZSTD_CCtx *c = context(); unsigned char *in = text(n, 7), *out = malloc(r = ZSTD_compressBound(n)), *back = malloc(n);
            s = ZSTD_compress2(c, out, r, in, n); r = ZSTD_isError(s) ? 0 : ZSTD_decompress(back, n, out, s);
            note(F("packed %p, unpacked right %p\n"), s, r == n && !memcmp(in, back, n)); ZSTD_freeCCtx(c); free(in); free(out); free(back);
        } else if (!strcmp(w, "leave")) {
            ZSTD_CCtx *c = context(); unsigned char *in = text(n, 9), *out = malloc(1 << 16); ZSTD_outBuffer o = { out, 1 << 16, 0 }; int k;
            for (k = 0; k < 4; k++) { ZSTD_inBuffer b = { in, n, 0 }; r = ZSTD_compressStream2(c, &o, &b, ZSTD_e_continue); }
            note(F("work given, error %p; leaves\n"), ZSTD_isError(r));
        } else if (!strcmp(w, "give")) {
            unsigned char *d = text(65536, 3); ZSTD_CDict *c = ZSTD_createCDict(d, 65536, 3); char t[32]; BPTR f = Open(S("SYS:out/cdict"), MODE_NEWFILE);
            snprintf(t, sizeof t, "%p\n", (void *)c); if (f) { Write(f, t, strlen(t)); Close(f); } note(F("dictionary made %p\n"), c != NULL);
        } else if (!strcmp(w, "take")) {
            char t[32] = ""; BPTR f = Open(S("SYS:out/cdict"), MODE_OLDFILE); ZSTD_CDict *c; ZSTD_CCtx *x = ZSTD_createCCtx(); ZSTD_DCtx *y = ZSTD_createDCtx();
            static unsigned char out[40000], back[30000]; unsigned char *d = text(65536, 3), *in = text(30000, 3);
            if (f) { Read(f, t, 31); Close(f); } c = (ZSTD_CDict *)strtoul(t, NULL, 16);
            s = ZSTD_compress_usingCDict(x, out, sizeof out, in, 30000, c); r = ZSTD_isError(s) ? 0 : ZSTD_decompress_usingDict(y, back, 30000, out, s, d, 65536);
            note(F("with the other client's dictionary: packed %p, right %p\n"), s, r == 30000 && !memcmp(in, back, 30000)); ZSTD_freeCDict(c); ZSTD_freeCCtx(x); ZSTD_freeDCtx(y);
        } else note(F("unknown word %s\n"), F(w));
    }
    if (ZSTDBase) CloseLibrary(ZSTDBase);
    note(F("client ends\n"), 0); return 0;
}
