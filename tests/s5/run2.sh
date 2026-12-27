#!/bin/bash
# T25 b, T32, T33 p, T34 on each system: docs/s5-tests.md. MIT licence.
# usage: . sdk.env; [GENMODULE=SYSTEM/genmodule] [JOBS=] [ONLY=] run2.sh PROGRAMS NEW_OUT SYSTEM...     Prints facts.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); programs=$(realpath -e "$1") out=$2; shift 2
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
mkdir -p "$out"/prog/{C,Libs}; out=$(cd "$out" && pwd); c=$out/prog/C
gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-unused-value -Wno-misleading-indentation -Wno-int-conversion)
inc=()
for l in qwork qgroup; do g=$out/gen/$l; mkdir -p "$g"/{proto,clib,inline,defines}; inc+=(-I"$g")
	for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$here/$l.conf" -d "$g" $m $l library; done
	for f in start end; do "${gcc[@]}" -O2 -w -I"$g" -include ${l}_libdefs.h -c "$g/${l}_$f.c" -o "$g/$f.o"; done
	"${cc[@]}" "${inc[@]}" -c "$here/$l.c" -o "$g/$l.o"; stubs=(); [ $l = qwork ] || stubs=("$out"/gen/qwork/qwork_*_stub.c)
	"${gcc[@]}" -w "${inc[@]}" -nostartfiles "$g/start.o" "$g/$l.o" "${stubs[@]}" "$g/end.o" -o "$out/prog/Libs/$l.library" -lpthread
done
"${cc[@]}" "${inc[@]}" "$here/t31.c" "$out"/gen/qwork/qwork_*_stub.c -o "$c/t31"; "${cc[@]}" "${inc[@]}" "$here/t32.c" "$out"/gen/q*/q*_stub.c -o "$c/t32"
"${cc[@]}" "$here/ends.c" -o "$c/ends" -lpthread; "${cc[@]}" -DEARLY "$here/ends.c" -o "$c/endsc" -lpthread; cp "$programs/C/qdriver" "$c/"
s() { local n=$1 x; shift; for x; do echo "$x"; done > "$c/$n.step"; }
t() { echo "shut SYS:out/$1.txt ${*:2}"; }
for e in return sigint abort break; do s b_$e "dir before" "$(t 1 ends leave $e)" "dir after" "$(t 2 ends look)" "loaded freetype2.library after"; done
s wrong_b "log driver2" "$(t 1 ends keep)"; s wrong_b-2 "await kept" "$(t 2 ends look)"
E1="$(t 0 ends leave return)"
s p       "$E1" "$(t 0 endsc early)" "mem start" "$(t 1 endsc early)" "mem after" "$(t 2 ends free)"
s wrong_p "$E1" "$(t 1 ends early)" "$(t 2 ends free)"
s b24 "$(t 1 ends spawn)" "$(t 2 ends next)" "wait 50"; s cli_24 "$(t 1 ends spawn cli)" "$(t 2 ends next)" "wait 50"; s moved_24 "$(t 1 ends spawn)" "$(t 2 ends next moved)" "wait 50"; s shares_24 "$(t 1 ends spawn shares)" "$(t 2 ends next)" "wait 50"
s pass_34 "$(t 1 ends compute point)"; s t34 "$(t 1 ends compute never)"
u="t31 - unload"; w="$(t 0 t32 start)|$(t 0 t32 use)|$(t 0 t32 end)|$(t 0 $u qgroup.library)|$(t 0 $u qwork.library)|$(t 1 t32 start)|$(t 1 t32 use)|mem start"; IFS='|' read -ra w <<< "$w"
z=("mem after" "$(t 3 t32 end)" "$(t 4 $u qwork.library)" "$(t 5 $u qgroup.library)")
s t32 "${w[@]}" "$(t 1 t32 use)" "$(t 2 $u qwork.library)" "$(t 1 t32 use)" "${z[@]}"
s pass_32 "${w[@]}" "$(t 1 t32 useone)" "${z[@]}"; s wrong_32 "${w[@]}" "$(t 1 t32 keep)" "${z[@]}"
one() { local r=$out/$(basename "$1")-$2 k=$2 a=("Wait 8"); [ ! -e "$out/prog/C/$k-2.step" ] || a+=("Run qdriver C:$k-2.step"); a+=("qdriver C:$k.step")
	"$here/../reproducers/pthread-keys/run.sh" "$r" 40 "$out/prog:$1" "${a[@]}" > "$r.res" 2>&1 || true; rm -rf "$r"/{home,xdg,inputs,upper/Libs,upper/Devs,upper/boot}; }
export -f one; export here out; K=${ONLY:-wrong_b b_return b_sigint b_abort b_break wrong_p p pass_34 t34 pass_32 wrong_32 t32}
for y; do for k in $K; do printf '%s\0' "$(realpath "$y")" $k; done; done | xargs -0 -n2 -P"${JOBS:-1}" bash -c 'one "$@"' _
for y; do n=$(basename "$y"); echo "== $n"; for k in $K; do r=$out/$n-$k
	echo "# $k$([ ! -e "$r/trap" ] || echo ' CRASH')$([ -s "$r/upper/out/done.log" ] || [ -e "$r/trap" ] || echo ' NO END')"
	cat "$r"/upper/out/{ends,t32,t31}.log 2>/dev/null | tr -cd '\11\12\40-\176' | sed -E 's/\b0{1,15}([0-9a-f])/\1/g; /client ends/d; s/^/  /' || true; /usr/bin/grep -hE "^mem|error|^dir|^loaded" "$r/upper/out/driver.log" 2>/dev/null | sed -E 's/\b0{1,15}([0-9a-f])/\1/g; s/^/  /' || true; done; done
