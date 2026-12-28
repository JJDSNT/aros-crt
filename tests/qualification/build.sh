#!/bin/bash
# Builds the programs with the SDK of the revision under test.
# usage: SDK=.../AROS/Developer GENMODULE=... build.sh NEW_OUTDIR
#   SDK        of a build of that revision; its static libraries, among them
#              libpthread, become part of every program
#   GENMODULE  of the same revision, unchanged
#   CROSS      (environment) another compiler, with its options: for another target
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); [ -n "${CROSS:-}" ] || { . "$here/pair.sh"; CROSS=$PAIR/crosstools/x86_64-aros-gcc; }
[ ! -e "$1" ] || { echo "$1 exists" >&2; exit 2; }
mkdir -p "$1"/{C,Libs,gen/{proto,clib,inline,defines}}; out=$(cd "$1" && pwd)
gcc=($CROSS "--sysroot=$(realpath -e "${SDK:?}")")
cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign)
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib "$here/driver/qdriver.c" -o "$out/C/qdriver" ${CROSSLIBS:-}
for p in qprog t09 t10 t12 t14 t23 t24 t25 t26 after3; do "${cc[@]}" "$here/cases/$p.c" -o "$out/C/$p"; done
"${cc[@]}" -DAT_START "$here/cases/t09.c" -o "$out/C/t09s"
"${cc[@]}" "$here/cases/logstress.c" -o "$out/C/logstress"; "${cc[@]}" -DLOG_WITHOUT_LOCK "$here/cases/logstress.c" -o "$out/C/logstress0"
for p in t05 t06 t11 t19 t20 t21 t28 p1 c6; do "${cc[@]}" "$here/cases/$p.c" -o "$out/C/$p" -lpthread; done
"${cc[@]}" -c "$here/cases/t24.c" -o "$out/gen/t24.o"; "${gcc[@]}" -detach "$out/gen/t24.o" -o "$out/C/t24d"
for p in t20 t21; do	# a C library base for each thread
	"${cc[@]}" -c "$here/cases/$p.c" -o "$out/gen/$p.o"
	"${gcc[@]}" -nostdc "$out/gen/$p.o" "$("${gcc[@]}" -print-file-name=relbases.o)" -lpthread -lposixc_rel -lstdcio_rel -lstdc_rel -o "$out/C/${p}r"
done
lib=$here/../reproducers/pthread-keys/keylib gen=$out/gen
for m in writelibdefs writefiles writeincludes; do "${GENMODULE:?}" -c "$lib/keyprobe.conf" -d "$gen" $m keyprobe library; done
for f in start end; do "${gcc[@]}" -O2 -w -I"$gen" -include keyprobe_libdefs.h -c "$gen/keyprobe_$f.c" -o "$gen/$f.o"; done
"${cc[@]}" -Wno-int-to-pointer-cast -I"$gen" -c "$lib/module.c" -o "$gen/module.o"
"${gcc[@]}" -nostartfiles "$gen/start.o" "$gen/module.o" "$gen/end.o" -o "$out/Libs/keyprobe.library" -lpthread
"${cc[@]}" -I"$gen" "$here/cases/qkey.c" "$gen"/keyprobe_*_stub.c -o "$out/C/qkey"
"${cc[@]}" -I"$gen" "$here/cases/t22.c" "$gen"/keyprobe_*_stub.c -o "$out/C/t22" -lpthread
"${cc[@]}" -w -DFLUSH_BY_NAME -I"$gen" "$here/../reproducers/task-slots/slotprobe.c" "$gen"/keyprobe_*_stub.c -o "$out/C/slotprobe"
# L in two forms: "qone" has one base for all, "qeach" one for each client, as z1.
for l in qone qeach; do
	g=$out/gen/$l; mkdir -p "$g"/{proto,clib,inline,defines}; opt= def=() rel=()
	[ $l = qone ] || { opt='options pertaskbase,rellinklib\noptions norootrellibs\nrellib posixc\nrellib stdc\nforcebase PosixCBase'
		def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -D__QLIB_NOLIBBASE__) rel=(-lposixc_rel -lstdc_rel); }
	sed "s/@OPTIONS@/$opt/; /@PRIVATE@/d; /^$/d" "$here/library/qlib.conf" > "$g/$l.conf"
	for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$g/$l.conf" -d "$g" $m $l library; done
	for f in start end; do "${gcc[@]}" -O2 -w -I"$g" "${def[@]}" -include ${l}_libdefs.h -c "$g/${l}_$f.c" -o "$g/$f.o"; done
	"${cc[@]}" -I"$g" "${def[@]}" -c "$here/library/qlib.c" -o "$g/qlib.o"
	"${gcc[@]}" -nostartfiles "$g/start.o" "$g/qlib.o" "$g/end.o" -o "$out/Libs/$l.library" "${rel[@]}"
done
"${cc[@]}" -I"$out/gen/qone" "$here/cases/quse.c" "$out"/gen/qone/qone_*_stub.c -o "$out/C/quse"
"${cc[@]}" -DTHREADS -I"$out/gen/qone" "$here/cases/quse.c" "$out"/gen/qone/qone_*_stub.c -o "$out/C/quset" -lpthread
"${cc[@]}" -I"$out/gen/qone" "$here/cases/t27.c" "$out"/gen/qone/qone_*_stub.c -o "$out/C/t27"
"${cc[@]}" -I"$out/gen/qone" "$here/cases/t30.c" "$out"/gen/qone/qone_*_stub.c -o "$out/C/t30"
"${cc[@]}" -DUSE_Z "$here/cases/quse.c" -o "$out/C/qz" -lz1
cp "$here"/scripts/*.step "$here"/scripts/*.shell "$out/C/"; [ -n "${KEEP_GEN:-}" ] || rm -r "$gen"
