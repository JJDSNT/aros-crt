#!/bin/bash
# Slot numbers that are used again, and line M: docs/slots-and-m.md. MIT licence.
# usage: . sdk.env; slots.sh PROGRAMS NEW_OUT SYSTEM   (PROGRAMS from build.sh, with
#        the genmodule of the system: GENMODULE=...)
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); p=$(realpath -e "$1") out=$2 s=$(realpath -e "$3")
ONLY=' ' FORM=each "$here/run.sh" "$p" "$out" > /dev/null 2>&1; out=$(cd "$out" && pwd); c=$out/prog/C	# builds only
cp "$p"/C/{slotprobe,qkey} "$c/"; cp "$p/Libs/keyprobe.library" "$out/prog/Libs/"
k=$out/k; mkdir -p "$k"/{proto,clib,inline,defines}
"$GENMODULE" -c "$here/../reproducers/pthread-keys/keylib/keyprobe.conf" -d "$k" writeincludes keyprobe library; "$GENMODULE" -c "$here/../reproducers/pthread-keys/keylib/keyprobe.conf" -d "$k" writefiles keyprobe library
"$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")" -O2 -w -I"$out/gen" -I"$k" "$here/mslot.c" "$out"/gen/mown_*_stub.c "$k"/keyprobe_*_stub.c -o "$c/mslot"
one() { "$here/../reproducers/pthread-keys/run.sh" "$out/$1" 60 "$out/prog:$s" "Wait 8" "${@:2}" > "$out/$1.res" 2>&1 || true
	rm -rf "$out/$1"/{home,xdg,inputs,upper/Libs,upper/Devs,upper/boot}; }
export -f one; export here out s
printf 'shut SYS:out/a.txt qkey\nunload keyprobe.library\nloaded keyprobe.library key\nshut SYS:out/b.txt muse second\nunload mown.library\nloaded mown.library mown\n%.0s' 1 2 3 4 5 > "$c/p7.step"
printf 'shut SYS:out/a.txt qkey\nloop 20 3 qkey\nloaded keyprobe.library key\nloop 20 3 muse exit\n' > "$c/p9.step"
{ for n in 0 1 2; do for v in int zero clean new; do echo "mslot-$n-$v mslot $n $v"; done; done
  echo "numbers mslot numbers"; echo "natural qdriver C:p7.step"; echo "commands qdriver C:p9.step"; echo "open mcount"; } |
	xargs -P "${JOBS:-2}" -L 1 bash -c 'n=$1; shift; one "$n" "$*"' _
for r in "$out"/*.res; do n=$(basename "$r" .res); echo "$n: $([ ! -e "$out/$n/trap" ] || echo CRASH) $(grep -aE 'position|numbers|open:|not ' "$r" | tr -s ' ' | head -2 | tr '\n' ' ')"; [ ! -e "$out/$n/upper/out/driver.log" ] || grep -aE "loop|loaded|muse|ends" "$out/$n/upper/out/driver.log" | sort | uniq -c; done
