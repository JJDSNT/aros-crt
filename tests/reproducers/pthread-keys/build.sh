#!/bin/bash
# usage: GENMODULE=path [PTHREAD=path/to/libpthread.a] build.sh OUTDIR
# Uses the current hosted x86_64 pair of aros-sdk.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"; out=$(cd "$1" && pwd)
gcc=$(realpath "$HOME/aros-sdk/hosted-x86_64/current")/bin/x86_64-aros-gcc
gen=$out/gen; rm -rf "$gen"; mkdir -p "$gen"/{proto,clib,inline,defines} "$out/C" "$out/Libs"
for m in writelibdefs writefiles writeincludes; do "${GENMODULE:?}" -c "$here/keylib/keyprobe.conf" -d "$gen" $m keyprobe library; done
cc=("$gcc" -O2 -Wall -Wno-pointer-sign -Wno-pointer-to-int-cast -I"$gen"); lib=("${PTHREAD:--lpthread}")
for f in start end; do "${cc[@]}" -w -include keyprobe_libdefs.h -c "$gen/keyprobe_$f.c" -o "$out/$f.o"; done
"${cc[@]}" -c "$here/keylib/module.c" -o "$out/module.o"
"$gcc" -nostartfiles "$out/start.o" "$out/module.o" "$out/end.o" -o "$out/Libs/keyprobe.library" "${lib[@]}"
"${cc[@]}" "$here/keyprobe.c" "$gen"/keyprobe_*_stub.c -o "$out/C/keyprobe" "${lib[@]}"
