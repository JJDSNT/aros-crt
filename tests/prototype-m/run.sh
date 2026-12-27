#!/bin/bash
# The core's own tests of the prototype M.1, on each system given.
# usage: . sdk.env; run.sh PROGRAMS NEW_OUT SYSTEM...   (PROGRAMS from build.sh: qdriver)
#   FORM=each     (environment) the library with a base for each client; it has to be
#                 written by the genmodule of the system: GENMODULE=SYSTEM/genmodule
#   ONLY=k        only these parts; k (cost in time) is never run unless it is named:
#                 nothing else may run on the host then
# Prints the facts. What is expected: README.md. MIT licence.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); programs=$(realpath -e "$1") out=$2; shift 2
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
mkdir -p "$out"/{gen/{proto,clib,inline,defines},prog/{C,Libs}}; out=$(cd "$out" && pwd); g=$out/gen
gcc=("$PAIR/crosstools/${CROSS:-x86_64}-aros-gcc" "--sysroot=$(realpath -e "$SDK")"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-unused-value)
def=() rel=(); cp "$here/mown.conf" "$g/"
[ "${FORM:-one}" = one ] || { sed -i 's/^##end config/options pertaskbase,rellinklib\noptions norootrellibs\nrellib posixc\nrellib stdc\nforcebase PosixCBase\n&/;' "$g/mown.conf"
	def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -D__MOWN_NOLIBBASE__) rel=(-lposixc_rel -lstdc_rel); }
 for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$g/mown.conf" -d "$g" $m mown library; done
for f in start end; do "${gcc[@]}" -O2 -w -fno-tree-loop-distribute-patterns -I"$g" "${def[@]}" -include mown_libdefs.h -c "$g/mown_$f.c" -o "$g/$f.o"; done
"${cc[@]}" -I"$g" "${def[@]}" -c "$here/mown.c" -o "$g/mown.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/mown.o" "$g/end.o" -o "$out/prog/Libs/mown.library" "${rel[@]}"
"${cc[@]}" -I"$g" "$here/muse.c" "$g"/mown_*_stub.c -o "$out/prog/C/muse"
"${cc[@]}" -I"$g" -DFORM_="\"${FORM:-one}\"" "$here/munload.c" "$g"/mown_*_stub.c -o "$out/prog/C/munload"
for k in "w 0:u0" "w 1:u1" "w 2:u2" n:un m:um d:ud h:uh; do echo "shut SYS:out/a.txt munload ${k%:*}" > "$out/prog/C/${k#*:}.step"; done
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib -I"$g" "$here/mnative.c" "$g/mown_MErrno_stub.c" -o "$out/prog/C/mnative"
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib "$here/mcount.c" -o "$out/prog/C/mcount"
"${cc[@]}" -I"$g" "$here/mcost.c" "$g"/mown_*_stub.c -o "$out/prog/C/mcost"
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib -fno-toplevel-reorder -I"$g" "$here/mfix.c" "$g/mown_MKeep_stub.c" -o "$out/prog/C/mfix"
"${cc[@]}" -DNO_EARLY -I"$g" "${def[@]}" -c "$here/mown.c" -o "$g/mfix.o"	# nothing kept while it is loaded
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/mfix.o" "$g/end.o" -o "$g/mow.library" "${rel[@]}"
for k in 1 2 3 4 5 6 7 8 0; do sed "s/mown\.library/mow$k.library/g" "$g/mow.library" > "$out/prog/Libs/mow$k.library"; done	# each with its own name
printf 'shut SYS:out/first.txt mfix\n' > "$out/prog/C/I.step"; printf 'shut SYS:out/first.txt mfix x\n' > "$out/prog/C/X.step"
cp "$programs/C/qdriver" "$out/prog/C/"
printf 'shut SYS:out/first.txt muse first\nshut SYS:out/second.txt muse second\n' > "$out/prog/C/m.step"
printf 'shut SYS:out/cycle.txt muse cycle\n' > "$out/prog/C/c.step"
printf 'shut SYS:out/o.txt muse outlive\n' > "$out/prog/C/o.step"
printf 'shut SYS:out/cycle.txt muse tidy\n' > "$out/prog/C/t.step"
printf 'loop 5 2 muse cycle\nloaded mown.library end\n' > "$out/prog/C/l.step"
printf 'shut SYS:out/first.txt muse leave\nown 8192\nshut SYS:out/second.txt muse second\ncheck\nshut SYS:out/a.txt muse leave\nshut SYS:out/b.txt mnative\ncheck\n' > "$out/prog/C/x.step"
printf 'loop 1 1 muse exit\nshut SYS:out/count1.txt mcount\nloop 10 0 muse exit\nshut SYS:out/count2.txt mcount\nloop 10 0 muse leave\nshut SYS:out/count3.txt mcount\n' > "$out/prog/C/n.step"
printf 'shut SYS:out/cost.txt mcost\n' > "$out/prog/C/k.step"
for k in fetch:h fetchgone:g; do printf 'shut SYS:out/a.txt muse store\nshut SYS:out/b.txt muse %s\n' ${k%:*} > "$out/prog/C/${k#*:}.step"; done
g='shut SYS:out/a.txt muse store\nshut SYS:out/b.txt muse fetchgone\n'; printf "${g}mem start\n${g}mem after\n" > "$out/prog/C/G.step"
{ echo "mem start"; for k in 1 2 3 4 5 6 7 8 9 10 11 12; do printf "$g"; done; echo "mem after"; } > "$out/prog/C/J.step"
printf 'shut SYS:out/a2.txt muse store\n' > "$out/prog/C/P-2.step"; printf 'wait 250\nshut SYS:out/b.txt muse fetchgone\n' > "$out/prog/C/P.step"
for k in aside:A opens:O; do printf "shut SYS:out/w.txt muse ${k%:*}\nmem start\nshut SYS:out/a.txt muse ${k%:*}\nmem after\n" > "$out/prog/C/${k#*:}.step"; done
printf 'shut SYS:out/a.txt muse select\n' > "$out/prog/C/s.step"; for k in reuse:R dirty:Y nth:N rival:V; do printf "shut SYS:out/a.txt muse ${k%:*}\nwait 200\n" > "$out/prog/C/${k#*:}.step"; done; printf 'shut SYS:out/b.txt muse rival2\n' > "$out/prog/C/V-2.step"
printf 'shut SYS:out/a.txt muse clash\n' > "$out/prog/C/D.step"
for k in first:r stale:w; do printf 'shut SYS:out/a.txt muse %s\nloaded mown.library after\nown 8192\nshut SYS:out/b.txt mnative\ncheck\nunload mown.library\nloaded mown.library end\ncheck\n' ${k%:*} > "$out/prog/C/${k#*:}.step"; done
for k in exit:e store:f; do { echo "mem start"; for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do echo "shut SYS:out/a.txt muse ${k%:*}"; done; echo "mem after"; } > "$out/prog/C/${k#*:}.step"; done
# AmigaDOS does not tell G.step from g.step
for t in A D G I J N O P P-2 R V V-2 X Y; do mv "$out/prog/C/$t.step" "$out/prog/C/up-$t.step"; done
for s in "$@"; do n=$(basename "$s"); for t in ${ONLY:-m c t l o r w x n h g s}; do
	st=$t; case $t in A|D|G|I|J|N|O|P|R|V|X|Y) st=up-$t;; esac; more=(); [ ! -e "$out/prog/C/$st-2.step" ] || more=("Run qdriver C:$st-2.step")
	{ "$here/../reproducers/pthread-keys/run.sh" "$out/$n-$t" "${LIMIT:-60}" "$out/prog:$s" "Wait 8" "${more[@]}" "qdriver C:$st.step" > "$out/$n-$t.res" 2>&1 || true
	  rm -rf "$out/$n-$t"/{home,xdg,inputs,upper/Libs,upper/Devs}; } &
done; wait; done      # one system at a time
for s in "$@"; do n=$(basename "$s"); echo "== $n"; for t in ${ONLY:-m c t l o r w x n h g s}; do
	[ ! -e "$out/$n-$t/trap" ] || echo "CRASH in $t"
	for f in first second early cycle count1 count2 count3 cost; do x=$out/$n-$t/upper/out/$f.txt; [ ! -s "$x" ] || sed "s/^/$f: /" "$x"; done
	[ ! -e "$out/$n-$t/upper/out/muse.log" ] || tr -cd '\11\12\40-\176' < "$out/$n-$t/upper/out/muse.log" || echo "no report"
	[ ! -e "$out/$n-$t/upper/out/munload.log" ] || { echo "$t$(grep -q "DID NOT END" "$out/$n-$t.res" && echo " DID NOT END")"; tr -cd '\11\12\40-\176' < "$out/$n-$t/upper/out/munload.log" | sed -E 's/\b0{1,15}([0-9a-f])/\1/g'; }
	[ $t != D ] || for f in lib own; do echo "$f.txt: $(tr "\n" " " < "$out/$n-$t/upper/out/$f.txt")"; done
	case $t in G|J|A|O|e|f) grep -a "^mem" "$out/$n-$t/upper/out/driver.log" | tr -cd "\11\12\40-\176" | sed "s/^/  $t: /" || echo "  $t: NO RESULT";; r|w|l|x|n) sed "s/^/  $t: /" "$out/$n-$t/upper/out/driver.log" | tr -cd '\11\12\40-\176' | grep -E "loop|changed|muse|loaded|mnative|driver ends" || echo "  $t: NO RESULT";; esac; done; done
