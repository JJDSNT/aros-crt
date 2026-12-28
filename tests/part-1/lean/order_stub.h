/* Original project material, MIT licence. Just enough for rom/kernel/tlsf.c, unchanged, to be compiled on the build machine. */
#ifndef ORDER_STUB_H
#define ORDER_STUB_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
typedef uint32_t ULONG; typedef int32_t LONG; typedef uint8_t UBYTE; typedef int8_t BYTE; typedef uint16_t UWORD; typedef int16_t WORD; typedef uintptr_t IPTR; typedef intptr_t SIPTR; typedef void *APTR; typedef void VOID; typedef int BOOL; typedef char *STRPTR; typedef const char *CONST_STRPTR; typedef uint64_t UQUAD;
#define TRUE 1
#define FALSE 0
#define AROS_WORSTALIGN 16
#define MEMF_ANY 0
#define MEMF_CLEAR (1 << 16)
#define MEMF_REVERSE (1 << 18)
#define MEMF_TOTAL (1 << 19)
#define MEMF_LARGEST (1 << 17)
#define MEMF_MANAGED (1 << 15)
#define MEMF_SEM_PROTECTED (1 << 20)
#define MEMF_31BIT (1 << 12)
#define MEMHEADER_EXT_MAGIC 0x4d454d48
#define NT_MEMORY 10
struct Node { struct Node *ln_Succ, *ln_Pred; UBYTE ln_Type; BYTE ln_Pri; char *ln_Name; }; struct SignalSemaphore { int x; };
struct MemChunk { struct MemChunk *mc_Next; IPTR mc_Bytes; }; struct MemHeader { struct Node mh_Node; UWORD mh_Attributes; struct MemChunk *mh_First; APTR mh_Lower, mh_Upper; IPTR mh_Free; };
struct MemHeaderExt { struct MemHeader mhe_MemHeader; ULONG mhe_Magic; APTR mhe_UserData;
    APTR (*mhe_InitPool)(struct MemHeaderExt *, IPTR, IPTR); VOID (*mhe_DestroyPool)(struct MemHeaderExt *); APTR (*mhe_Alloc)(struct MemHeaderExt *, IPTR, ULONG *); APTR (*mhe_AllocAligned)(struct MemHeaderExt *, IPTR, IPTR, ULONG *);
    VOID (*mhe_Free)(struct MemHeaderExt *, APTR, IPTR); APTR (*mhe_AllocVec)(struct MemHeaderExt *, IPTR, ULONG *); APTR (*mhe_AllocVecAligned)(struct MemHeaderExt *, IPTR, IPTR, ULONG *); VOID (*mhe_FreeVec)(struct MemHeaderExt *, APTR);
    APTR (*mhe_AllocAbs)(struct MemHeaderExt *, IPTR, APTR); APTR (*mhe_ReAlloc)(struct MemHeaderExt *, APTR, IPTR); IPTR (*mhe_Avail)(struct MemHeaderExt *, ULONG); BOOL (*mhe_InBounds)(struct MemHeaderExt *, APTR, APTR); };
#define ObtainSemaphore(s) ((void)(s))
#define ReleaseSemaphore(s) ((void)(s))
#define AllocMem(s, f) calloc(1, s)
#define FreeMem(p, s) free(p)
#define bug(...) printf(__VA_ARGS__)
#define nbug(...) ((void)0)
#define KrnBacktraceFromFrame(...) 0
#define FindTask(n) ((void *)0)
#define OpenResource(n) ((void *)0)
#define CopyMemQuick(a, b, n) memcpy((b), (a), (n))
struct ExecBase; static struct ExecBase *SysBase __attribute__((unused)); static void *KernelBase __attribute__((unused));
#endif
