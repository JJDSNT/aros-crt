/* How deep the caller is in Forbid(). With several processors each has its own count, which a program
 * cannot read: there it is always 0, and a check by it says nothing. MIT licence. */
#include <aros/config.h>
#ifdef __AROSEXEC_SMP__
#define NEST() 0
#else
#define NEST() (SysBase->TDNestCnt)
#endif
