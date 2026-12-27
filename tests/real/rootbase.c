/* Original project material, MIT licence. Tells libpthread the library's own base (r); in a real
 * change the generated start of the module would do it. */
#include <aros/symbolsets.h>
#include <exec/libraries.h>
APTR __aros_thread_base;
static int keep(struct Library *base) { __aros_thread_base = base; return 1; }
ADD2INITLIB(keep, 0)
