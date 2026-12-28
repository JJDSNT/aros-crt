#!/bin/bash
# rt1998-life.sh AROS_WITH_HISTORY WORKDIR : the unchanged tracking of 1998 as a client of identity/life.c
set -eu; M=$(cd "$(dirname "$0")" && pwd); bash "$M/rt1998.sh" "$1" "$2" > /dev/null; cd "$2"; rm -rf l; mkdir l; cp -r i rt.c rt_exec.c rt.h l; cp "$M"/identity/{life.c,life.h,list.h} "$M/rt1998-life.c" l; mkdir l/i/exec 2>/dev/null || true; for h in lists nodes; do echo '#include "stub.h"' > l/i/exec/$h.h; done; cd l
sed -i 's/struct Task { struct ETask \*et; };/struct Task { struct ETask *et; unsigned id; }; typedef unsigned long long UQUAD; typedef unsigned char UBYTE;/' i/stub.h; echo > ../rt_types.h; echo > rt_types.h; mkdir -p x; mv rt.c rt_exec.c x; cp rt.h x
cat > owner_place.h <<'H'
/* one thread: no lock */
#ifndef OP_H
#define OP_H
#include "stub.h"
#include "life.h"
struct OwnerPlace { struct MinList parts; UQUAD number; }; extern struct Task T[]; extern struct Part *parts_[];
#define place_Lock(op) ((void)0)
#define place_Unlock(op) ((void)0)
#define PLACE_NUMBER(op) ((op)->number)
#define PLACE_PARTS(op) (&(op)->parts)
#define PLACE_PART(op, t) (parts_[(t) - T])
#define PLACE_SETPART(op, t, p) (parts_[(t) - T] = (p))
#define PLACE_TASKID(t) ((t)->id)
#endif
H
F="-std=gnu99 -fgnu89-inline -w -g -O1 -Ii -I. -fsanitize=address,undefined -fno-sanitize=alignment"
cp "$M/identity/list.h" .; sed 's#"../rt_types.h"#"rt_types.h"#' -i i/stub.h
( cd x; for f in rt rt_exec; do gcc -std=gnu89 -w -g -O1 -I../i -I. -I.. -fsanitize=address,undefined -fno-sanitize=alignment -DTRACKING -c $f.c -o ../$f.o; done )
{ sed '/#include "stub.h"/,$!d' "$M/rt1998.c" | sed '/^static void sweep/,$d; /^\/\* give back what/d; s/^static struct Task T\[6\]/struct Task T[6]/' | sed 's#^\#include "stub.h"#\#include "stub.h"\n\#include "rt.h"\nIPTR RT_IntAdd(int, const char *, int, ...); IPTR RT_IntFree(int, const char *, int, ...); void RT_FreeResource(RTData *, int, RTNode *);#' | sed 's/^#define FIELD.*//'; echo 'struct Part *parts_[6];'; echo '#include <stddef.h>'; echo '#include "owner_place.h"'; echo '#include "list.h"'; cat rt1998-life.c; } > main.c
sed -i 's#^static void clean(void) {#static void clean(void) { static unsigned ids; #; s#cur = &T\[0\]; out = failat = 0; }#for (i = 0; i < 6; i++) T[i].id = ++ids; cur = \&T[0]; out = failat = 0; }#' main.c
gcc $F -c main.c -o main.o; gcc $F -c life.c -o life.o; gcc $F main.o life.o rt.o rt_exec.o -o t; cmp x/rt.c ../rt.c; cmp x/rt_exec.c ../rt_exec.c; echo "rt.c and rt_exec.c of fc4fdf0e33, unchanged"; ASAN_OPTIONS=detect_leaks=0 ./t
