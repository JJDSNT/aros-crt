#!/bin/bash
# rt1998.sh AROS_WITH_HISTORY WORKDIR [v] : takes the tracking of 1998 out of AROS's history, compiles it as it is, with a toy for exec, and runs rt1998.c
set -eu; M=$(cd "$(dirname "$0")" && pwd); A=$(realpath "$1"); mkdir -p "$2"; cd "$2"; R=fc4fdf0e33; mkdir -p i/aros i/exec i/proto
get() { git -C "$A" show "$R:$1" > "$2"; }
get compiler/arossupport/rt.c rt.c; get compiler/arossupport/rt_exec.c rt_exec.c; get compiler/arossupport/rt.h rt.h; get compiler/arossupport/include/rt.h i/aros/rt.h; cp i/aros/rt.h i/aros/rt_again.h
sha1sum rt.c rt_exec.c rt.h i/aros/rt.h | sed 's/^/# /'
for h in exec/lists exec/types exec/tasks exec/ports exec/memory exec/execbase proto/exec proto/arossupport proto/alib; do echo '#include "stub.h"' > i/$h.h; done; echo '#include "stub.h"' > i/etask.h
cat > i/stub.h <<'H'
#ifndef STUB_H
#define STUB_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
typedef void *APTR; typedef unsigned long IPTR; typedef unsigned int ULONG; typedef int LONG; typedef char *STRPTR; typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define MEMF_ANY 0
#define MEMF_CLEAR 1
#define NULL_PTR 1
#define ALIGNED_PTR 2
#define BEGIN_EXTERN
#define END_EXTERN
#define EXTERN extern
#define AROS_FLAVOUR 0
#define AROS_FLAVOUR_NATIVE 1
struct MinNode { struct MinNode *mln_Succ, *mln_Pred; }; struct MinList { struct MinNode *mlh_Head, *mlh_Tail, *mlh_TailPred; };
struct Node { struct Node *ln_Succ, *ln_Pred; char *ln_Name; int ln_Pri; }; struct List { struct Node *lh_Head, *lh_Tail, *lh_TailPred; };
struct MsgPort { struct Node mp_Node; }; struct Message { int m; }; struct Library { char *name; int count, blocks, lost, under, loads; };
struct ETask { int x; }; struct IntETask { struct ETask e; APTR iet_RT; }; struct Task { struct ETask *et; }; extern struct Task *cur;
#define FindTask(x) cur
#define GetETask(t) ((t)->et)
#define NEWLIST(l) ((l)->mlh_Head = (struct MinNode *)&(l)->mlh_Tail, (l)->mlh_Tail = NULL, (l)->mlh_TailPred = (struct MinNode *)&(l)->mlh_Head)
#define GetHead(l) ((void *)((struct MinList *)(l))->mlh_Head->mln_Succ ? (void *)((struct MinList *)(l))->mlh_Head : NULL)
#define GetSucc(n) ((void *)(((struct MinNode *)(n))->mln_Succ->mln_Succ ? ((struct MinNode *)(n))->mln_Succ : NULL))
#define ForeachNode(l, n) for (*(void **)&n = (void *)((struct MinList *)(l))->mlh_Head; ((struct MinNode *)(n))->mln_Succ; *(void **)&n = (void *)((struct MinNode *)(n))->mln_Succ)
APTR x_AllocMem(ULONG, ULONG); void x_FreeMem(APTR, ULONG); APTR x_AllocVec(ULONG, ULONG); void x_FreeVec(APTR); struct Library *x_OpenLibrary(STRPTR, ULONG); void x_CloseLibrary(struct Library *);
void kprintf(const char *, ...); struct MsgPort *CreatePort(STRPTR, LONG); void DeletePort(struct MsgPort *); void PutMsg(struct MsgPort *, struct Message *); struct Message *GetMsg(struct MsgPort *);
void AddTail(struct List *, struct Node *); void Remove(struct Node *); BOOL CheckPtr(APTR, ULONG);
#ifdef TRACKING
#define AllocMem x_AllocMem
#define FreeMem x_FreeMem
#define AllocVec x_AllocVec
#define FreeVec x_FreeVec
#define OpenLibrary x_OpenLibrary
#define CloseLibrary x_CloseLibrary
#endif
#include "../rt_types.h"
#endif
H
: > rt_types.h; F="-std=gnu89 -w -g -O1 -Ii -I. -fsanitize=address,undefined -fno-sanitize=alignment"
gcc $F -DTRACKING -c rt.c -o rt.o; gcc $F -DTRACKING -c rt_exec.c -o rt_exec.o
{ echo '#include "stub.h"'; echo '#include "rt.h"'; echo 'IPTR RT_IntAdd(int, const char *, int, ...); IPTR RT_IntFree(int, const char *, int, ...); void RT_FreeResource(RTData *, int, RTNode *);'; sed '/#include "stub.h"/d' "$M/rt1998.c"; } > main.c
gcc $F -c main.c -o main.o; gcc $F main.o rt.o rt_exec.o -o rt1998; ASAN_OPTIONS=detect_leaks=0 ./rt1998 ${3:-}
