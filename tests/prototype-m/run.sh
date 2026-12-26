#!/bin/bash
# The core's own tests of the prototype M.1, on each system given.
# usage: . sdk.env; run.sh PROGRAMS NEW_OUT SYSTEM...   (PROGRAMS from build.sh: qdriver)
#   FORM=each     (environment) the library with a base for each client; it has to be
#                 written by the genmodule of the system: GENMODULE=SYSTEM/genmodule
# Prints the facts. What is expected: README.md. MIT licence.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); programs=$(realpath -e "$1") out=$2; shift 2
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
mkdir -p "$out"/{gen/{proto,clib,inline,defines},prog/{C,Libs}}; out=$(cd "$out" && pwd); g=$out/gen
gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-unused-value)
def=() rel=(); cp "$here/mown.conf" "$g/"
[ "${FORM:-one}" = one ] || { sed -i 's/^##end config/options pertaskbase,rellinklib\noptions norootrellibs\nrellib posixc\nrellib stdc\nforcebase PosixCBase\n&/;' "$g/mown.conf"
	def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -D__MOWN_NOLIBBASE__) rel=(-lposixc_rel -lstdc_rel); }
 for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$g/mown.conf" -d "$g" $m mown library; done
for f in start end; do "${gcc[@]}" -O2 -w -I"$g" "${def[@]}" -include mown_libdefs.h -c "$g/mown_$f.c" -o "$g/$f.o"; done
"${cc[@]}" -I"$g" "${def[@]}" -c "$here/mown.c" -o "$g/mown.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/mown.o" "$g/end.o" -o "$out/prog/Libs/mown.library" "${rel[@]}"
"${cc[@]}" -I"$g" "$here/muse.c" "$g"/mown_*_stub.c -o "$out/prog/C/muse"
cp "$programs/C/qdriver" "$out/prog/C/"
printf 'shut SYS:out/first.txt muse first\nshut SYS:out/second.txt muse second\n' > "$out/prog/C/m.step"
printf 'shut SYS:out/cycle.txt muse cycle\n' > "$out/prog/C/c.step"
printf 'shut SYS:out/o.txt muse outlive\n' > "$out/prog/C/o.step"
for s in "$@"; do n=$(basename "$s"); for t in m c o; do
	{ "$here/../reproducers/pthread-keys/run.sh" "$out/$n-$t" 60 "$out/prog:$s" "Wait 8" "qdriver C:$t.step" > "$out/$n-$t.res" 2>&1 || true
	  rm -rf "$out/$n-$t"/{home,xdg,inputs,upper/Libs,upper/Devs}; } &
done; done; wait
for s in "$@"; do n=$(basename "$s"); echo "== $n"; for t in m c o; do
	[ ! -e "$out/$n-$t/trap" ] || echo "CRASH in $t"
	for f in first second early cycle; do x=$out/$n-$t/upper/out/$f.txt; [ ! -s "$x" ] || sed "s/^/$f: /" "$x"; done
	tr -cd '\11\12\40-\176' < "$out/$n-$t/upper/out/muse.log" || echo "no report"; done; done
