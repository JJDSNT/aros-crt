/* Shared by the program and the two libraries. MIT licence.
 * No C library and no start-up code: the same file runs on AmigaOS 2.0 or later and on AROS m68k. */
#include <aros/libcall.h>
#include <aros/asmcall.h>
#include <exec/execbase.h>
#include <exec/resident.h>
#include <exec/memory.h>
#include <exec/semaphores.h>
#include <dos/dosextens.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define SHARED "classic-libinit"
enum { C_PLAIN, C_NEST, C_OTHER, C_ROM, C_SAME, C_CIRCLE, C_LISTED, C_ENDS, C_CROSS, CASES };
struct shared
{
    struct SignalSemaphore sem;
    int  what;                      /* the case */
    volatile int inits, init_done;  /* of f69a */
    volatile int waited;            /* ticks its init waited for the helper; -1: gave up */
    volatile int helper;            /* 1 started, 2 its OpenLibrary() returned */
    volatile int helper_during;     /* it returned while the init was still running */
    struct Library * volatile got;  /* what the helper got */
    struct Library * volatile nested;
    char init_task[32], b_task[32], program[32];
    volatile int b_inits;
    struct Task * volatile a_by, * volatile b_by;           /* who ran the last set-up */
    volatile int seq, a_start, a_end, b_start, b_end;       /* in which order */
};
#define LIMIT 250                   /* ticks that an init waits at most */
static inline int same_task(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static inline void copy(char *d, const char *s) { int i; for (i = 0; i < 31 && s && s[i]; i++) d[i] = s[i]; d[i] = 0; }
