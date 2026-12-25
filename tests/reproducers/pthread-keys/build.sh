#!/bin/bash
# usage: GENMODULE=path [TARGET=up|smp|m68k] [PTHREAD=path/to/libpthread.a] build.sh NEW_OUTDIR
# Targets: see target.sh.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); . "$here/target.sh"
[ ! -e "$1" ] || { echo "$1 exists" >&2; exit 2; }
mkdir -p "$1"; out=$(cd "$1" && pwd)
gen=$out/gen; mkdir -p "$gen"/{proto,clib,inline,defines} "$out/C" "$out/Libs"
for m in writelibdefs writefiles writeincludes; do "${GENMODULE:?}" -c "$here/keylib/keyprobe.conf" -d "$gen" $m keyprobe library; done
cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -Wno-unused-value -I"$gen")
lib=("${PTHREAD:--lpthread}")
for f in start end; do "${cc[@]}" -w -include keyprobe_libdefs.h -c "$gen/keyprobe_$f.c" -o "$out/$f.o"; done
"${cc[@]}" -c "$here/keylib/module.c" -o "$out/module.o"
"${gcc[@]}" -nostartfiles "$out/start.o" "$out/module.o" "$out/end.o" -o "$out/Libs/keyprobe.library" "${lib[@]}"
for p in keyprobe keystress; do "${cc[@]}" "$here/$p.c" "$gen"/keyprobe_*_stub.c -o "$out/C/$p" "${lib[@]}"; done
