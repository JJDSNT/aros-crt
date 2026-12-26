/* Original project material, MIT licence.
 * A library with one base for all, for the core of the prototype M.1: speaks
 * on the standard streams, keeps memory, and opens a file while it is loaded. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static char *kept, *early;
static int early_fd = -1;
#ifndef __POSIXC_RELLIBBASE__      /* with a base for each client the C library is not open yet while it is loaded */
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
