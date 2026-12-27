/* Original project material, MIT licence.
 * A library with one base for all, for the core of the prototype M.1: speaks
 * on the standard streams, keeps memory, and opens a file while it is loaded. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
static char *kept, *early;
static int early_fd = -1;
#if !defined(__POSIXC_RELLIBBASE__) && !defined(NO_EARLY)      /* with a base for each client the C library is not open yet while it is loaded */
static void __attribute__((constructor)) start(void)
{
    if ((early = malloc(500))) memset(early, 0x44, 500);
    early_fd = open("SYS:out/early.txt", O_CREAT | O_WRONLY | O_APPEND, 0666);
}
#endif
int MPrint(const char *t) { int r = printf("%s\n", t); fflush(stdout); return r; }
int MWarn(const char *t) { return fprintf(stderr, "%s\n", t); }
int MKeep(const char *t) { free(kept); kept = malloc(1000); if (!kept) return -1; memset(kept, 0x11, 1000); strcpy(kept, t); return 0; }
int MKept(void) { int i; if (!kept) return -1; for (i = 100; i < 1000; i++) if (kept[i] != 0x11) return 0; return !strcmp(kept, "first"); }
int MErrno(void) { return open("SYS:no-such", O_RDONLY); }
int MInit(void) { int i; if (!early) return -1; for (i = 0; i < 500; i++) if (early[i] != 0x44) return 0; return 1; }
int MInitWrite(const char *t) { return early_fd < 0 ? -2 : (int)write(early_fd, t, strlen(t)); }
void *MGive(int size) { void *m = malloc(size); if (m) memset(m, 0x77, size); return m; }
void MTidy(void) { free(kept); free(early); kept = early = NULL; if (early_fd >= 0) close(early_fd); early_fd = -1; }
/* a block for a client that comes later */
static void *stored;
int MStore(int size) { stored = MGive(size); return stored != NULL; }
void *MFetch(void) { void *m = stored; stored = NULL; return m; }
/* select() for a file of the library's own; not called when the number does not fit: FD_SET() would write elsewhere */
int MSelect(int *number, int *size)
{
    fd_set r; struct timeval t = { 0, 0 }; int n = open("SYS:out/select.txt", O_CREAT | O_RDWR, 0666), e = -2;
    *number = n; *size = FD_SETSIZE;
    if (n >= 0 && n < FD_SETSIZE) { FD_ZERO(&r); FD_SET(n, &r); e = select(n + 1, &r, NULL, NULL, &t); }
    if (n >= 0) close(n);
    return e;
}
/* a file of the library's own, whose number the client sees */
int MOpen(void) { return open("SYS:out/lib.txt", O_CREAT | O_RDWR | O_TRUNC, 0666); }
int MSay(int number, const char *text) { return write(number, text, strlen(text)); }
int MClose(int number) { return close(number); }
/* munload: a stream with data that nobody flushed. buffer: 0 the C library's, 1 in this library's own data, 2 from malloc() */
static FILE *stream;
static char own_buffer[8192] __attribute__((aligned(16)));
int MStream(const char *path, int buffer)
{
    int i;
    if (!(stream = fopen(path, "w"))) return 0;
    if (buffer && setvbuf(stream, buffer == 1 ? own_buffer : malloc(8192), _IOFBF, 8192)) return -1;
    for (i = 0; i < 200; i++) fprintf(stream, "line %03d\n", i);
    return 1;
}
/* bytes of a file, read by this library; -1 when it is not there, -2 when a line is wrong */
int MSize(const char *path)
{
    char line[40], want[40]; int n = 0, i = 0; FILE *f = fopen(path, "r");
    if (!f) return -1;
    while (fgets(line, sizeof line, f)) { snprintf(want, sizeof want, i < 200 ? "line %03d\n" : "last\n", i); i++; if (strcmp(line, want)) n = -100000; n += strlen(line); }
    fclose(f);
    return n < 0 ? -2 : n;
}
#ifndef __POSIXC_RELLIBBASE__
static void __attribute__((destructor)) end(void) { if (stream) fprintf(stream, "last\n"); }
#endif
