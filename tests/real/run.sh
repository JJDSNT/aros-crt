#!/bin/bash
# Two real libraries on each system given: docs/real-libraries-2.md. MIT licence.
# THREAD=p|r  the base of a thread, by the changed files of libpthread in PTSRC (t-base-of-a-thread.patch)
# usage: . sdk.env; [GENMODULE=SYSTEM/genmodule] [JOBS=1] [ONLY="e1 z2"] run.sh ZSTD_SOURCE/lib PROGRAMS NEW_OUT SYSTEM...
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); z=$(realpath -e "$1") programs=$(realpath -e "$2") out=$3; shift 3
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
mkdir -p "$out"/{gen/{proto,clib,inline,defines},obj,prog/{C,Libs}}; out=$(cd "$out" && pwd); g=$out/gen; c=$out/prog/C
gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-unused-value -Wno-int-conversion)
def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -DZSTD_NO_TRACE -DZSTD_MULTITHREAD); cp "$z/zstd.h" "$z/zstd_errors.h" "$g/"
conf=${ZCONF:?the zstd.conf of AROS}; cp "$conf" "$g/zstd.conf"
for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$g/zstd.conf" -d "$g" $m zstd library; done
for f in start end; do "${gcc[@]}" -O2 -w -I"$g" "${def[@]}" -D__ZSTD_NOLIBBASE__ -include zstd_libdefs.h -c "$g/zstd_$f.c" -o "$g/$f.o"; done
export g
for f in "$z"/{common,compress,decompress,dictBuilder}/*.c; do echo "$f"; done | xargs -P4 -I{} sh -c 'f=$1; shift; "$@" -c "$f" -o "$g/../obj/$(basename "$f" .c).o"' _ {} "${gcc[@]}" -O2 -w -include "$here/before.h" "${def[@]}"
if [ -n "${THREAD:-}" ]; then
	for f in pthread pthread_create; do "${gcc[@]}" -O2 -w -I"$PTSRC" -idirafter "$PTREST" -c "$PTSRC/$f.c" -o "$out/obj/$f.o"; done
	[ $THREAD != r ] || "${cc[@]}" -c "$here/rootbase.c" -o "$out/obj/rootbase.o"
fi
"${gcc[@]}" -nostartfiles "$g/start.o" "$out"/obj/*.o "$g/end.o" -o "$out/prog/Libs/zstd.library" -lpthread -lposixc_rel -lstdc_rel
"${cc[@]}" -I"$g" "$here/zuse.c" "$g"/zstd_*_stub.c -o "$c/zuse"; "${cc[@]}" "$here/euse.c" -o "$c/euse" -lEGL; cp "$programs/C/qdriver" "$c/"
s() { local n=$1 x; shift; for x; do echo "$x"; done > "$c/$n.step"; }
t() { echo "shut SYS:out/$1.txt ${*:2}"; }
E=egl.library Z=zstd.library
s e1 "$(t 0 euse 0 get)" "$(t u euse u unload $E)" "mem start" "$(t 1 euse A get lose)" "mem after" "$(t 2 euse - fill)" "$(t 3 euse B get)" "$(t u euse u unload $E)" "mem end"
s e4 "$(t 1 euse A get init)" "$(t 2 euse - fill)" "$(t 3 euse B get init)" "$(t u euse u unload $E)"
s e5 "$(t 1 euse A get debug error)" "$(t 2 euse - fill)" "$(t 3 euse B error)" "$(t u euse u unload $E)"
s z1 "$(t 0 zuse 0 whole)" "$(t u zuse u unload $Z)" "mem start" "$(t 1 zuse A whole)" "$(t 2 zuse B whole)" "mem after" "$(t u zuse u unload $Z)" "mem end"
s z2 "$(t 0 zuse 0 whole)" "$(t u zuse u unload $Z)" "mem start" "$(t 1 zuse A leave)" "mem after" "$(t 2 zuse - fill)" "$(t 3 zuse B whole)" "$(t u zuse u unload $Z)" "mem end"
s z4 "$(t 1 zuse A give)" "$(t 2 zuse - fill)" "$(t 3 zuse B take)" "$(t u zuse u unload $Z)"
U="$(t u zuse u unload $Z)"; X="$(t 1 zuse A leave)"
s z6 "$(t 0 zuse 0 whole)" "mem start" "$(t 1 zuse A leave)" "mem after" "$(t 2 zuse - flood)" "$(t 3 zuse B whole)" "$U"
s z7 "$(t 0 zuse 0 whole)" "mem start" "$(t 1 zuse A give)" "mem after" "$(t 2 zuse - flood)" "$(t 3 zuse B take)" "$U"
two() { s $1-2 "log driver2" "$(t 0 zuse 0 whole)" "signal loaded"; s $1 "await loaded" "mem start" "$(t 1 zuse A $2)" "mem after" "$(t 2 zuse - flood)" "$(t 3 zuse B $3)" "$U" "mem end" "wait 250" "mem later" "loaded zstd.library later"; }
two z6p leave whole; two z7p give take	# the loader in a process of its own: see the document
s z8 "$X" "$U" "mem 1" "$X" "$U" "mem 2" "$X" "$U" "mem 3" "$X" "$U" "mem 4" "$X" "$U" "mem 5"
s z9 "$(t 0 zuse 0 whole close)" "mem start" "$(t 1 zuse A give close)" "mem after" "$(t 3 zuse B give close)" "mem more" "$U"
all="e1 e4 e5 z1 z2 z4 z6 z7 z8 z9 z6p z7p"
one() { local sys=$1 k=$2 r=$out/$(basename "$1")-$2 a=("Wait 8" "SetEnv SYS/GL ${GL:-none}"); [ ! -e "$out/prog/C/$k-2.step" ] || a+=("Run qdriver C:$k-2.step"); "$here/../reproducers/pthread-keys/run.sh" "$r" ${LIMIT:-60} "$out/prog:$sys" "${a[@]}" "qdriver C:$k.step" > "$r.res" 2>&1 || true; rm -rf "$r"/{home,xdg,inputs,upper/Libs,upper/Devs,upper/boot}; }
export -f one; export here out
for y; do for k in ${ONLY:-$all}; do printf '%s\0' "$(realpath "$y")" $k; done; done | xargs -0 -n2 -P"${JOBS:-1}" bash -c 'one "$@"' _
for y; do n=$(basename "$y"); echo "== $n"; for k in ${ONLY:-$all}; do r=$out/$n-$k
	echo "# $k$([ ! -e "$r/trap" ] || echo ' CRASH')$([ -s "$r/upper/out/done.log" ] || [ -e "$r/trap" ] || echo ' NO END')"
	{ cat "$r"/upper/out/{euse,zuse}.log 2>/dev/null || true; } | tr -cd '\11\12\40-\176' | sed -E 's/\b0{1,15}([0-9a-f])/\1/g; s/^/  /'
	grep -hE "^mem|error" "$r/upper/out/driver.log" 2>/dev/null | sed -E 's/\b0{1,15}([0-9a-f])/\1/g; s/^/  /' || true; done; done
