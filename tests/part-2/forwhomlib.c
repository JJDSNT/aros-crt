/* Original project material, MIT licence. A library with one base that opens files for itself and for whom it works. docs/file-for-whom.md
 * Fw(what, n, text, len): o open, nothing said   O open, for the caller   f open, said afterwards by fcntl()   p a pipe, the end to read is for the caller; the other in Fw('q')
 *   w write  R read  c close  d dup  s to the beginning  G F_GETFD  e errno  m umask(n)   L text to a log of its own, opened at the setup (with the word)   l the same, opened in the first call (nothing said)
 *   g text to a log of its own by z1.library, opened in the first call   F fopen() and the word   P fputs()   C fclose() */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <zlib.h>
#ifndef O_FORCALLER       /* unchanged AROS */
#define O_FORCALLER 0
#define FD_FORCALLER 0
#endif
#include <aros/symbolsets.h>
#include <exec/types.h>
static int setlog = -1, latelog = -1, other = -1, err; static gzFile zlog; static volatile IPTR box[32];
static int Init(struct Library *base) { setlog = open("T:fw.setlog", O_CREAT | O_TRUNC | O_RDWR | O_FORCALLER, 0666); return 1; }
ADD2INITLIB(Init, 0);
static IPTR did(IPTR r) { err = errno; return r; }
IPTR Fw(int what, IPTR n, char *t, int len)
{
    int fd, two[2]; FILE *f;
    errno = 0;
    switch (what) {
    case 'o': return did(open(t, O_CREAT | O_TRUNC | O_RDWR, 0666));
    case 'O': return did(open(t, O_CREAT | O_TRUNC | O_RDWR | O_FORCALLER, 0666));
    case 'f': fd = open(t, O_CREAT | O_TRUNC | O_RDWR, 0666); fcntl(fd, F_SETFD, fcntl(fd, F_GETFD) | FD_FORCALLER); return did(fd);
    case 'p': if (pipe(two)) return did(-1); other = two[1]; fcntl(two[0], F_SETFD, FD_FORCALLER); return did(two[0]);
    case 'q': return other;
    case 'N': box[t[2] & 31] = n; return 0;     /* the clients' notes, FWA to FWZ */
    case 'n': return box[t[2] & 31];
    case 'w': return did(write(n, t, strlen(t)));
    case 'R': return did(read(n, t, len));
    case 'c': return did(close(n));
    case 'd': return did(dup(n));
    case 's': return did(lseek(n, 0, SEEK_SET));
    case 'G': return did(fcntl(n, F_GETFD));
    case 'e': return err;
    case 'm': return umask(n);
    case 'L': return did(write(setlog, t, strlen(t)));
    case 'l': if (latelog < 0) latelog = open("T:fw.latelog", O_CREAT | O_TRUNC | O_RDWR, 0666); return did(write(latelog, t, strlen(t)));
    case 'g': if (!zlog) zlog = gzopen("T:fw.zlog", "wb"); if (!zlog) return did(-9); fd = gzputs(zlog, t); if (gzflush(zlog, Z_SYNC_FLUSH)) fd = -1; return did(fd);
    case 'F': if ((f = fopen(t, "w+"))) fcntl(fileno(f), F_SETFD, FD_FORCALLER); return did((IPTR)f);
    case 'P': return did(fputs(t, (FILE *)n) < 0 || fflush((FILE *)n) ? -1 : 0);
    case 'C': return did(fclose((FILE *)n));
    }
    return -99;
}
