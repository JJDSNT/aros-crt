/* Original project material, MIT licence.
 *
 * L, a test library as its author might write it. One source, two forms (see
 * ../build.sh): one base for all clients, or a base for each client.
 *
 * What it promises:
 *   QOwnOpen(path)      opens a log of the library's own
 *   QOwnWrite(text)     writes a line to that log, whoever calls
 *   QOwnStream(path), QOwnPrint(text)   the same with a FILE, written at once
 *   QOwnNumber()        number of the log; only for the test
 *   QFdWrite(fd, text)  writes a line to a descriptor of the calling program
 *   QFail()             fails, returns -1; errno tells the caller why
 *   QAlloc(size)        gives memory, bytes 0xA5, that the caller frees
 *   QFree(block, size)  frees the caller's memory; -1 if its bytes are not 0x5A
 *   QFreeNot()          the same without freeing (for a wrong case)
 *   QFailQuiet()        fails and hides errno (for a wrong case)
 */
#include <exec/types.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int own = -1;
static FILE *stream;

static int line(int fd, const char *text)
{
    char b[64];
    int n = strlen(text);
    if (n > 62) return -1;
    memcpy(b, text, n); b[n++] = '\n';
    return write(fd, b, n);
}

int QOwnOpen(const char *path) { return own = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0666); }
int QOwnWrite(const char *text) { return line(own, text); }
int QOwnStream(const char *path) { stream = fopen(path, "w"); return own = stream ? fileno(stream) : -1; }
int QOwnPrint(const char *text) { return stream && fputs(text, stream) >= 0 && fputs("\n", stream) >= 0 ? fflush(stream) : -1; }
int QOwnNumber(void) { return own; }
int QFdWrite(int fd, const char *text) { return line(fd, text); }
int QFail(void) { return open("SYS:q-no-such-file", O_RDONLY); }
int QFailQuiet(void) { int keep = errno, r = open("SYS:q-no-such-file", O_RDONLY); errno = keep; return r; }
void *QAlloc(int size) { void *m = malloc(size); if (m) memset(m, 0xA5, size); return m; }
int QFreeNot(void *block, int size) { unsigned char *m = block; int i; for (i = 0; i < size; i++) if (m[i] != 0x5A) return -1; return 0; }
int QFree(void *block, int size) { int r = QFreeNot(block, size); free(block); return r; }
