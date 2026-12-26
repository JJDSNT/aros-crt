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
 *   QFailQuiet()        fails and hides errno (for a wrong case)
 */
#include <exec/types.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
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
