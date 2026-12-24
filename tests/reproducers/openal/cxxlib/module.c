/* Expunge notice and, with -DFRAMES, the registration of unwind tables that
 * AROS does for programs only. */
#include <aros/debug.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
static int loaded(void) { bug("[cxxprobe] library init, task \"%s\"\n", FindTask(NULL)->tc_Node.ln_Name); return 1; }
static void unloaded(void) { bug("[cxxprobe] library expunged, sets done\n"); }
ADD2INIT(loaded, 0);
ADD2EXIT(unloaded, 0);
#ifdef FRAMES
extern char __eh_frame_start[];
extern void __register_frame(void *);
extern void *__deregister_frame(void *);
static int add(void) { __register_frame(__eh_frame_start); return 1; }
static void del(void) { __deregister_frame(__eh_frame_start); }
ADD2INIT(add, 1);
ADD2EXIT(del, 1);
#endif
