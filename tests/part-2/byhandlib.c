/* Original project material, MIT licence. A library that opens posixc.library by hand, in the call of its first client, and keeps that one base for all. docs/base-and-name.md, trial 2 */
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <proto/exec.h>
struct Library *PosixCBase; static int log_ = -1;
APTR HOpen(void) { if (!PosixCBase) PosixCBase = OpenLibrary("posixc.library", 0); return PosixCBase; }
int HWrite(int fd) { return write(fd, "h", 1); }
int HLog(const char *path) { return log_ = open(path, O_CREAT | O_TRUNC | O_RDWR, 0666); }
int HLine(void) { return write(log_, "l", 1); }
int HMask(void) { int r = umask(0); umask(r); return r; }
int HFile(const char *path) { return open(path, O_CREAT | O_TRUNC | O_RDWR, 0666); }
void HClose(void) { if (PosixCBase) CloseLibrary(PosixCBase); PosixCBase = NULL; log_ = -1; }
