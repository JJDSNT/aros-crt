#!/bin/bash
# F54 and F55, the threads of a library: docs/libpthread-in-libraries.md. MIT licence.
# usage: . sdk.env; [JOBS=4] [RUNS=1] [FORMS="one each"] [ONLY="thread self"] run.sh NEW_OUT SYSTEM GENMODULE PTHREAD_SOURCE
#   the last two: unchanged, or with patches/libpthread. The library and the program are built with them
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); out=$1 sys=$(realpath -e "$2") gm=$(realpath -e "$3") pt=$(realpath -e "$4")
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
mkdir -p "$out/obj"; out=$(cd "$out" && pwd)
gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-unused-value)
# all of it from the given source: since 2026-12-27. Before, only the two files that patches/libpthread changes
for f in "$pt"/*.c; do "${gcc[@]}" -O2 -w -I"$pt" -c "$f" -o "$out/obj/$(basename "$f" .c).o"; done; "$PAIR/crosstools/x86_64-aros-ar" rcs "$out/obj/libpthread.a" "$out/obj"/*.o
for form in ${FORMS:-one each}; do
	g=$out/$form/gen p=$out/$form/prog; mkdir -p "$g"/{proto,clib,inline,defines} "$p"/{C,Libs}; cp "$here/ptl.conf" "$g/"; def=() rel=()
	[ $form = one ] || { sed -i 's/^##end config/options pertaskbase,rellinklib\nrellib posixc\nrellib stdc\nforcebase PosixCBase\n&/' "$g/ptl.conf"
		def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -D__PTL_NOLIBBASE__) rel=(-lposixc_rel -lstdc_rel); }
	for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/ptl.conf" -d "$g" $m ptl library; done
	for f in start end; do "${gcc[@]}" -O2 -w -fno-tree-loop-distribute-patterns -I"$g" "${def[@]}" -include ptl_libdefs.h -c "$g/ptl_$f.c" -o "$g/$f.o"; done
	"${cc[@]}" "${def[@]}" -c "$here/ptl.c" -o "$g/ptl.o"
	"${gcc[@]}" -nostartfiles "$g/start.o" "$g/ptl.o" "$out/obj/libpthread.a" "$g/end.o" -o "$p/Libs/ptl.library" -lpthread "${rel[@]}"
	"${gcc[@]}" -O2 -Wall -Wno-pointer-sign -fno-builtin -fno-toplevel-reorder -nostartfiles -nostdlib -I"$g" "$here/puse.c" "$g"/ptl_*_stub.c -o "$p/C/puse"
	"${cc[@]}" "$here/pown.c" "$out/obj/libpthread.a" -o "$p/C/pown" -lpthread
done
one() { local r=$out/$1-$2-$3 c="puse $2"; case $2 in own) c=pown;; keep) c="puse self keep";; wkeep) c="puse worker keep";; esac
	"$here/../reproducers/pthread-keys/run.sh" "$r" ${LIMIT:-30} "$out/$1/prog:$sys" "Wait 8" "$c" > "$r.res" 2>&1 || true
	echo "$1 $2 $3: $(tr '\n' ' ' < "$r/upper/out/2.txt" 2>/dev/null)$([ ! -e "$r/trap" ] || echo CRASH)$(grep -q "NOT STARTED" "$r.res" && echo NOT STARTED)$([ -e "$r/trap" ] || [ -s "$r/upper/out/done.log" ] || echo " NO END")"; }
export -f one; export here out sys
for n in $(seq ${RUNS:-1}); do for form in ${FORMS:-one each}; do for k in ${ONLY:-thread self worker key keep wkeep own}; do echo $form $k $n; done; done; done | xargs -P"${JOBS:-4}" -L1 bash -c 'one "$@"' _ | sort
