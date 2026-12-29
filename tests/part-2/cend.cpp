// Original project material, MIT licence. A C++ library with one base for all, and how it ends. docs/slice-4-libraries.md
// Do(what, n): g state of the static object   s makes an object in the function   t throws and catches   A atexit()   m forgets n bytes   M gives a block of n bytes   a abort()   e exit(3)
//              v a value, to see whether it is still at work   L a lock of its own is held during abort()
// Each beginning and end writes a line to T:cend.log; the static object also writes to a file of C, T:cend.file, that only its destructor completes
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <proto/exec.h>
#include <proto/dos.h>
static void note(const char *t) { BPTR f = Open((CONST_STRPTR)"T:cend.log", MODE_READWRITE); if (f) { Seek(f, 0, OFFSET_END); Write(f, (APTR)t, strlen(t)); Close(f); } }
struct Thing { const char *made, *ended; int state; FILE *f; Thing(const char *m, const char *e, bool file) : made(m), ended(e), state(1), f(file ? fopen("T:cend.file", "w") : nullptr) { note(made); if (f) fputs("begun, ", f); }
    ~Thing() { state = 2; if (f) { fputs("ended\n", f); fclose(f); } note(ended); } };
static Thing global("static object made\n", "static object ENDED\n", true);
static void bye(void) { note("atexit() function RAN\n"); }
static int value;
extern "C" IPTR Do(int what, int n)
{
    switch (what) {
    case 'g': return global.state;
    case 's': { static Thing local("object in a function made\n", "object in a function ENDED\n", false); return local.state; }
    case 't': try { throw std::runtime_error("inside"); } catch (const std::exception &) { return 1; }
    case 'A': return atexit(bye);
    case 'm': { char *p = (char *)malloc(n); if (p) memset(p, 1, n); return p != nullptr; }
    case 'M': { char *p = (char *)malloc(n); for (int i = 0; p && i < n; i++) p[i] = (char)(i * 7); return (IPTR)p; }
    case 'a': abort(); return 77;
    case 'e': exit(3); return 77;
    case 'v': return ++value;
    }
    return (IPTR)-1;
}
