/* Original project material, MIT licence. T32: a library that uses another, qwork.library.
 * GInit() opens it, GEnd() closes it. GAlloc(): its own block. GFree(): frees a block of
 * the other library. GWrite(fd): one line of its own and one by the other's worker. */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <proto/exec.h>
#include <proto/qwork.h>
struct Library *QWorkBase;
int GInit(void) { QWorkBase = OpenLibrary((CONST_STRPTR)"qwork.library", 0); return QWorkBase ? WStart("SYS:out/worker.txt") : -1; }
int GEnd(void) { int r = WStop(); CloseLibrary(QWorkBase); QWorkBase = NULL; return r; }
void *GAlloc(int size) { void *p = malloc(size); if (p) memset(p, 0x31, size); return p; }
int GFree(void *p) { free(p); return 1; }
int GWrite(int fd) { return write(fd, "group\n", 6) + WWrite(fd, "work\n"); }
