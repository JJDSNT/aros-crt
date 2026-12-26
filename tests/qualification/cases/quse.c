/* Original project material, MIT licence.
 *
 * A client of L (or, built with USE_Z, of z1; built with ALLOW_SHARE it lets L
 * use its C library state, by the private interface of the line dw2). Does what its arguments say, in
 * their order, and reports through dos.library to SYS:out/prog.log.
 *
 *   tag=NAME  lib=LIBRARY
 *   own=PATH stream=PATH       L opens a log of its own
 *   ownwrite=TEXT ownprint=TEXT  L writes to it
 *   file=PATH                  this program's file
 *   out                        this program's file is its output, number 1
 *   atown                      put this program's file on the number of L's log
 *   say=TEXT                   the program writes to its file
 *   lib-say=TEXT               L writes to the program's file
 *   fail failquiet             errno after a failure in L, and in own code
 *   nest=PROGRAM+ARGUMENTS     run a program in this process, as a Shell does
 *   signal=NAME await=NAME     files SYS:out/sig-NAME; 20 s at most
 */
#include <proto/dos.h>
#include <proto/exec.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#ifdef USE_Z
#include <zlib.h>
#else
#include <proto/qone.h>
struct Library *QLibBase;
#endif
#ifdef ALLOW_SHARE
extern struct Library *CrtBase;
void __progonly_allow_shareable(struct Library *base);
void __progonly_disallow_shareable(struct Library *base);
#endif

#define S(x) ((CONST_STRPTR)(x))
static const char *tag = "?";

static void note(const char *format, IPTR a, IPTR b, IPTR c)
{
    IPTR args[4] = { (IPTR)tag, a, b, c };
    BPTR f = Open(S("SYS:out/prog.log"), MODE_READWRITE);
    if (!f) return;
    Seek(f, 0, OFFSET_END); VFPrintf(f, S(format), (RAWARG)args); Close(f);
}

static int say(int fd, const char *text)
{
    char b[64];
    int n = strlen(text);
    memcpy(b, text, n); b[n++] = '\n';
    return write(fd, b, n);
}

int main(int argc, char **argv)
{
    int i, fd = -1, r = 0;
    for (i = 1; i < argc; i++) {
        char *w = argv[i], *v = strchr(w, '=');
        if (v) *v++ = 0; else v = "";
        r = 0;
        if (!strcmp(w, "tag")) { tag = v; note("begin %s\n", 0, 0, 0); continue; }
        else if (!strcmp(w, "file")) r = fd = open(v, O_CREAT | O_WRONLY | O_TRUNC, 0666);
        else if (!strcmp(w, "out")) fd = 1;
        else if (!strcmp(w, "say")) r = say(fd, v);
        else if (!strcmp(w, "nest")) {
            char line[128], *p = strchr(v, '+');
            BPTR code;
            if (p) *p++ = 0; else p = "";
            strcpy(line, p); strcat(line, "\n");
            for (p = line; *p; p++) if (*p == '+') *p = ' ';
            code = LoadSeg(S(v));
            r = code ? RunCommand(code, 65536, (STRPTR)line, strlen(line)) : -1;
            if (code) UnLoadSeg(code);
        }
        else if (!strcmp(w, "signal") || !strcmp(w, "await")) {
            char name[48] = "SYS:out/sig-";
            BPTR f = BNULL;
            int k;
            strcat(name, v);
            if (w[0] == 's') { if ((f = Open(S(name), MODE_NEWFILE))) Close(f); }
            else for (k = 0; k < 200 && !f; k++) if ((f = Lock(S(name), SHARED_LOCK))) UnLock(f); else Delay(5);
            r = f ? 0 : -1;
        }
#ifdef USE_Z
        else if (!strcmp(w, "lib-say")) {
            gzFile z = gzdopen(dup(fd), "wT");      /* T: no compression */
            r = z ? gzputs(z, v) + gzputs(z, "\n") : -1;
            if (z && gzclose(z) != Z_OK) r = -1;
        }
#else
#ifdef ALLOW_SHARE
        else if (!strcmp(w, "lib")) {
            __progonly_allow_shareable(CrtBase);
            r = (QLibBase = OpenLibrary(S(v), 0)) ? 0 : -1;
            __progonly_disallow_shareable(CrtBase);
        }
#else
        else if (!strcmp(w, "lib")) r = (QLibBase = OpenLibrary(S(v), 0)) ? 0 : -1;
#endif
        else if (!strcmp(w, "own")) r = QOwnOpen(v);
        else if (!strcmp(w, "stream")) r = QOwnStream(v);
        else if (!strcmp(w, "ownwrite")) r = QOwnWrite(v);
        else if (!strcmp(w, "ownprint")) r = QOwnPrint(v);
        else if (!strcmp(w, "atown")) {
            int n = QOwnNumber();
            if (n >= 0 && n != fd) { r = dup2(fd, n); close(fd); fd = n; }
            note("%s place %p own %p\n", fd, n, 0);
        }
        else if (!strcmp(w, "lib-say")) r = QFdWrite(fd, v);
        else if (!strcmp(w, "fail") || !strcmp(w, "failquiet")) {
            int here, there;
            errno = 0; open("SYS:q-no-such-file", O_RDONLY); here = errno;
            errno = 0; r = w[4] ? QFailQuiet() : QFail(); there = errno;
            note("%s errno %p %p\n", here, there, 0);
            r = r == -1 ? 0 : -1;
        }
#endif
        else r = -9;
        note(r < 0 ? "%s step %s FAILED\n" : "%s step %s ok\n", (IPTR)w, 0, 0);
    }
#ifndef USE_Z
    if (QLibBase) CloseLibrary(QLibBase);
#endif
    note("end %s\n", 0, 0, 0);
    return 0;
}
