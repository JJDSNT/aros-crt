#!/bin/bash
# Builds the reproducers. usage: GENMODULE=path build.sh OUTDIR
# Uses the current hosted x86_64 pair of aros-sdk.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"; out=$(cd "$1" && pwd)
x=$(realpath "$HOME/aros-sdk/hosted-x86_64/current")/bin/x86_64-aros-
"${x}gcc" -O2 -Wall -Wno-pointer-sign "$here/ctxprobe.c" -o "$out/ctxprobe" -lpthread
gen=$out/gen; rm -rf "$gen"; mkdir -p "$gen"/{proto,clib,inline,defines}; s=$here/cxxlib
for m in writelibdefs writefiles writeincludes; do "${GENMODULE:?}" -c "$s/cxxprobe.conf" -d "$gen" $m cxxprobe library; done
cc=("${x}gcc" -O2 -w -I"$gen")
"${x}g++" -O2 -Wall -I"$gen" -c "$s/state.cpp" -o "$out/state.o"
for f in start end; do "${cc[@]}" -include cxxprobe_libdefs.h -c "$gen/cxxprobe_$f.c" -o "$out/$f.o"; done
for v in plain frames; do
	"${cc[@]}" $([ $v = frames ] && echo -DFRAMES) -c "$s/module.c" -o "$out/module.o"
	mkdir -p "$out/$v"
	"${x}g++" -nostartfiles "$out/start.o" "$out/module.o" "$out/state.o" "$out/end.o" -o "$out/$v/cxxprobe.library"
done
"${cc[@]}" "$s/client.c" "$gen"/cxxprobe_*_stub.c -o "$out/client"
