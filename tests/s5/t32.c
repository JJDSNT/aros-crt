/* Original project material, MIT licence. T32: two libraries that use each other.
 *   t32 start | use | useone | keep | end    keep: WRONG CASE of use, a block is not given back
 * Unloading is asked for by "t31 - unload". */
#define LOG "SYS:out/t32.log"
#include "../qualification/cases/note.h"
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <proto/qwork.h>
#include <proto/qgroup.h>
struct Library *QWorkBase, *QGroupBase;
int main(int argc, char **argv)
{
    char *w = argc > 1 ? argv[1] : "", b[32] = "";
    QGroupBase = OpenLibrary(S("qgroup.library"), 0); if (!QGroupBase) { note(F("no library\n"), 0); return 20; }
    if (!strcmp(w, "start")) note(F("start %p\n"), GInit());
    if (!strcmp(w, "end")) note(F("end %p\n"), GEnd());
    if (!strcmp(w, "use") || !strcmp(w, "keep") || !strcmp(w, "useone")) {
        int fd = open("RAM:both.txt", O_CREAT | O_RDWR | O_TRUNC, 0666), i, ok = 1, n; unsigned char *p = GAlloc(200000), *q = NULL;
        QWorkBase = OpenLibrary(S("qwork.library"), 0); if (strcmp(w, "useone")) { q = WAlloc(200000); if (q) memset(q, 0x32, 200000); }
        for (i = 0; i < 200000; i++) ok &= p[i] == 0x31 && (!q || q[i] == 0x32);
        n = GWrite(fd); lseek(fd, 0, SEEK_SET); i = read(fd, b, 31); b[i > 0 ? i : 0] = 0; if (i == 11) b[5] = '+', b[10] = 0;
        note(F("blocks %p written %p text %s\n"), ok, n, F(b)); if (strcmp(w, "keep")) GFree(q); free(p); close(fd); CloseLibrary(QWorkBase);
    }
    CloseLibrary(QGroupBase); return 0;
}
