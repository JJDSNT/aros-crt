#!/bin/bash
# T31 on each system given: docs/s5-tests.md. MIT licence.
# FORM: one, as egl.library; each, as z1.library; mesa, as mesa3dgl.library.
# usage: . sdk.env; [FORM=each GENMODULE=SYSTEM/genmodule] [JOBS=1] [ONLY="a c"] run.sh PROGRAMS NEW_OUT SYSTEM...
# Prints facts; judge them by the design.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); programs=$(realpath -e "$1") out=$2; shift 2
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
mkdir -p "$out"/{gen/{proto,clib,inline,defines},prog/{C,Libs}}; out=$(cd "$out" && pwd); g=$out/gen; c=$out/prog/C
gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-unused-value -Wno-int-conversion)
def=() rel=(); cp "$here/qwork.conf" "$g/"
[ "${FORM:-one}" != mesa ] || { sed -i 's/^##end config/rellib posixc\nrellib stdc\n&/' "$g/qwork.conf"; def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__) rel=(-lposixc_rel -lstdc_rel); }
[ "${FORM:-one}" != each ] || { sed -i 's/^##end config/options pertaskbase,rellinklib\noptions norootrellibs\nrellib posixc\nrellib stdc\nforcebase PosixCBase\n&/;' "$g/qwork.conf"
	def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -D__QWORK_NOLIBBASE__) rel=(-lposixc_rel -lstdc_rel); }
for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$g/qwork.conf" -d "$g" $m qwork library; done
for f in start end; do "${gcc[@]}" -O2 -w -I"$g" "${def[@]}" -include qwork_libdefs.h -c "$g/qwork_$f.c" -o "$g/$f.o"; done
"${cc[@]}" -I"$g" "${def[@]}" -c "$here/qwork.c" -o "$g/qwork.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/qwork.o" "$g/end.o" -o "$out/prog/Libs/qwork.library" -lpthread "${rel[@]}"
"${cc[@]}" -I"$g" "$here/t31.c" "$g"/qwork_*_stub.c -o "$c/t31"; cp "$programs/C/qdriver" "$c/"
L=qwork.library; s() { local n=$1 k=0 x; shift; for x; do echo "$x"; done > "$c/$n.step"; }
t() { echo "shut SYS:out/$1.txt t31 ${*:2}"; }
u="$(t u - unload $L)"
s warm "$(t 0 $L start jobs stop)" "$u"
s a       "$(t 0 $L start jobs stop)" "$u" "mem start" "$(t 1 $L disturb start jobs)" "mem after" "$(t 2 - look fill)" "$(t 3 $L state jobs stop)" "$u" "mem end"
s pass_a  "$(t 0 $L start jobs stop)" "$u" "mem start" "$(t 1 - disturb)" "mem after" "$(t 2 - look fill)" "$(t 3 $L state start jobs stop)" "$u" "mem end"
s wrong_a "$(t 0 $L start jobs stop)" "$u" "mem start" "$(t 1 $L disturb look start jobs)" "$(t 3 $L state spoil jobs stop)" "$u"
s b       "$(t 1 $L start jobs)" "$(t 2 - unload $L)" "$(t 3 $L jobs stop)" "$u"
s pass_b  "$(t 1 $L)" "$u"
s held    "$(t 1 $L unload $L)" "$u"
s a0      "$(t 0 $L start jobs stop)" "$u" "mem start" "$(t 1 $L start jobs)" "mem after" "$(t 2 - look fill)" "$(t 3 $L state jobs stop)" "$u" "mem end"
s d       "$(t 1 $L start write)" "$(t 2 $L jobs stop)" "$u"
s c       "$(t 1 $L file A start hold step step)" "$(t 2 $L file B many step jobs read stop)" "$u"
s pass_c  "$(t 1 $L file A start hold step step step jobs stop)" "$u"
s wrong_c "$(t 1 $L file A start hold step step)" "$(t 2 $L file B many mine step stop)" "$u"
s c2      "$(t 1 $L file A start holdcopy step step)" "$(t 2 $L file B many step drop jobs read stop)" "$u"
s e   "$(t 1 $L file A file A file A file A start hold read read give=a await=b read stop)" "$u"; s e-2   "log driver2" "await a" "$(t 2 $L same B read read give=b)"
s e2  "$(t 1 $L file A file A file A file A start hold copy copy give=a await=b copy stop)" "$u"; s e2-2  "log driver2" "await a" "$(t 2 $L same B copy copy give=b)"
s pass_g  "$(t 1 $L file A start spin spun stop)" "$u"
s wrong_g "$(t 1 $L file A start)" "$(t 2 $L file B spin spun stop)" "$u"
s g       "$(t 1 $L file A start spin rest)" "$(t 2 $L file B many spun jobs stop)" "$u"
s pass_m  "$(t 1 $L start hand fill taken stop)" "$u"
s m       "$(t 1 $L start hand)" "$(t 3 $L fill taken jobs stop)" "$u"
s m0      "$(t 1 $L hand)" "$(t 3 $L fill taken)" "$u"
for h in own copy grow; do
	s m$h "$(t 0 $L start jobs stop)" "$u" "mem start" "$(t 1 $L lose hand$h)" "mem after" "$(t 3 $L fill taken)" "$u" "mem end"
	s w$h "$(t 0 $L start jobs stop)" "$u" "mem start" "$(t 1 $L start lose hand$h)" "mem after" "$(t 3 $L fill taken jobs stop)" "$u" "mem end"
done
s mnone   "$(t 0 $L start jobs stop)" "$u" "mem start" "$(t 1 $L lose)" "mem after" "$u" "mem end"
s pc      "$(t 1 $L file A start printcopy)" "$(t 2 $L file B printcopy jobs stop)" "$u"
s p       "$(t 1 $L file A start print)" "$(t 2 $L file B print jobs stop)" "$u"
s f       "$(t 1 $L start call stop)" "$u"
one() { local sys=$1 k=$2 r=$out/$(basename "$1")-$2 a=("Wait 8"); [ ! -e "$out/prog/C/$k-2.step" ] || a+=("Run qdriver C:$k-2.step"); a+=("qdriver C:$k.step")
	"$here/../reproducers/pthread-keys/run.sh" "$r" 60 "$out/prog:$sys" "${a[@]}" > "$r.res" 2>&1 || true; rm -rf "$r"/{home,xdg,inputs,upper/Libs,upper/Devs,upper/boot}; }
export -f one; export here out
for y; do for k in ${ONLY:-pass_a wrong_a a0 a pass_b held b pass_c wrong_c c c2 d e e2 f pass_g wrong_g g pass_m m m0 mown mcopy mgrow mnone wown wcopy wgrow p pc}; do printf '%s\0' "$(realpath "$y")" $k; done; done | xargs -0 -n2 -P"${JOBS:-1}" bash -c 'one "$@"' _
for y; do n=$(basename "$y"); echo "== $n ${FORM:-one}"; for k in ${ONLY:-pass_a wrong_a a0 a pass_b held b pass_c wrong_c c c2 d e e2 f pass_g wrong_g g pass_m m m0 mown mcopy mgrow mnone wown wcopy wgrow p pc}; do r=$out/$n-$k
	echo "# $k$([ ! -e "$r/trap" ] || echo ' CRASH')$([ -s "$r/upper/out/done.log" ] || [ -e "$r/trap" ] || echo ' NO END')"; tr -cd '\11\12\40-\176' < "$r/upper/out/t31.log" 2>/dev/null | sed -E 's/\b0{1,15}([0-9a-f])/\1/g; s/^/  /' || echo "  no report"
	grep -hE "^mem|error" "$r/upper/out/driver.log" 2>/dev/null | sed 's/^/  /' || true
	[ ! -s "$r/upper/out/worker.txt" ] || echo "  worker's log: $(tr '\n' ' ' < "$r/upper/out/worker.txt")"; [ $k != p -a $k != pc ] || echo "  A's output: $(tr '\n' ' ' < "$r/upper/out/1.txt") B's output: $(tr '\n' ' ' < "$r/upper/out/2.txt")"; [ ! -e "$r/upper/out/client.txt" ] || echo "  client.txt: $(tr '\n' ' ' < "$r/upper/out/client.txt")"; [ ! -e "$r/upper/out/call.txt" ] || echo "  call.txt: $(tr '\n' ' ' < "$r/upper/out/call.txt")"; done; done
