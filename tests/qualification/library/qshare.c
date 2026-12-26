/* Original project material, MIT licence.
 *
 * Only for the line dw2: what a library adds so that it uses the C library
 * state of a client that allows it, and a state of its own otherwise. The
 * interface is private and experimental there; the pattern is that of its
 * bz2.library.
 */
#include <exec/types.h>
#include <aros/libcall.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <stddef.h>
#include "qshare.h"

struct Library *__modonly_mayget_shareable(struct Library *base);

const ULONG __aros_rellib_base_CrtBase = 0;
SETRELLIBOFFSET(CrtBase, struct QShareBase, crt);

static int take(struct QShareBase *base)
{
    struct Library *got;
    base->own = FALSE;
    if (!(base->crt = OpenLibrary("crt.library", 3))) return 0;
    got = __modonly_mayget_shareable(base->crt);
    if (got == base->crt) { base->own = TRUE; return 1; }
    CloseLibrary(base->crt);
    return (base->crt = got) != NULL;
}

static void give(struct QShareBase *base) { if (base->own) CloseLibrary(base->crt); }

ADD2OPENLIB(take, 0);
ADD2CLOSELIB(give, 0);
