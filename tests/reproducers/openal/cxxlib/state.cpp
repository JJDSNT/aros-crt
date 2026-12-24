/* A resident library's C++ state: an object with static storage duration, one
 * local to a function, and an exception that stays inside the library.
 * Constructors and destructors write to the debug output. */
#include <stdexcept>
#include <aros/debug.h>
#include <exec/libraries.h>
#include <proto/exec.h>

namespace {
constexpr int Alive = 1, Destroyed = 2;

struct Object {
    const char *name;
    volatile int state;
    Object(const char *n) : name(n), state(Alive) { say("constructed"); }
    ~Object() { state = Destroyed; say("DESTROYED"); }
    void say(const char *what) { bug("[cxxprobe] %s object %s by task \"%s\"\n", name, what, FindTask(nullptr)->tc_Node.ln_Name); }
};
Object global{"global"};
}

/* 0: never constructed */
extern "C" int CxxGlobalState(void) { return global.state; }
extern "C" int CxxLocalState(void) { static Object local{"local"}; return local.state; }
extern "C" { extern struct Library *StdCBase; void __cxa_finalize(void *); }
/* The C runtime base the library's calls use, and __cxa_atexit() with them */
extern "C" APTR CxxCrtBase(void) { return StdCBase; }
/* Runs the destructors registered in that base */
extern "C" int CxxFinalize(void) { __cxa_finalize(nullptr); return global.state; }
extern "C" int CxxThrow(void)
{
    try { throw std::runtime_error("inside the library"); }
    catch (const std::exception &) { return 1; }
}
