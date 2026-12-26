/* Original project material, MIT licence.
 *
 * T12, QA-016: what a program changes in its Shell on purpose stays. The Shell
 * itself starts both programs.
 *   t12 set      change directory (CurrentDir()) and a local variable (SetVar())
 *   t12 wrong    WRONG CASE: change both and take both back
 *   t12 show     the next command: what does it see?
 */
#include <proto/dos.h>
#include <dos/var.h>
#include <string.h>

#define S(x) ((CONST_STRPTR)(x))
int main(int argc, char **argv)
{
    char text[128];
    if (argc < 2) return 20;
    if (!strcmp(argv[1], "show")) {
        BPTR here = CurrentDir(BNULL);
        CurrentDir(here);
        if (!NameFromLock(here, (STRPTR)text, sizeof text)) strcpy(text, "?");
        Printf("directory %s\n", (IPTR)text);
        if (GetVar(S("qvar"), (STRPTR)text, sizeof text, GVF_LOCAL_ONLY) < 0) strcpy(text, "none");
        Printf("variable %s\n", (IPTR)text);
        return 0;
    } else {
        BPTR new = Lock(S("SYS:S"), SHARED_LOCK), old;
        if (!new) return 20;
        old = CurrentDir(new);
        SetVar(S("qvar"), S("stays"), -1, GVF_LOCAL_ONLY);
        if (!strcmp(argv[1], "wrong")) {
            UnLock(CurrentDir(old));
            DeleteVar(S("qvar"), GVF_LOCAL_ONLY);
        } else UnLock(old);
    }
    return 0;
}
