#!/bin/bash
# Builds the programs with the SDK of the revision under test.
# usage: SDK=.../AROS/Developer GENMODULE=... build.sh NEW_OUTDIR
#   SDK        of a build of that revision; its static libraries, among them
#              libpthread, become part of every program
#   GENMODULE  of the same revision, unchanged
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); pair=$(realpath -e "$HOME/aros-sdk/hosted-x86_64/current")
[ ! -e "$1" ] || { echo "$1 exists" >&2; exit 2; }
mkdir -p "$1"/{C,Libs,gen/{proto,clib,inline,defines}}; out=$(cd "$1" && pwd)
gcc=("$pair/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "${SDK:?}")")
cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign)
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib "$here/driver/qdriver.c" -o "$out/C/qdriver"
for p in qprog t12 t14; do "${cc[@]}" "$here/cases/$p.c" -o "$out/C/$p"; done
"${cc[@]}" "$here/cases/t11.c" -o "$out/C/t11" -lpthread
lib=$here/../reproducers/pthread-keys/keylib gen=$out/gen
for m in writelibdefs writefiles writeincludes; do "${GENMODULE:?}" -c "$lib/keyprobe.conf" -d "$gen" $m keyprobe library; done
for f in start end; do "${gcc[@]}" -O2 -w -I"$gen" -include keyprobe_libdefs.h -c "$gen/keyprobe_$f.c" -o "$gen/$f.o"; done
"${cc[@]}" -Wno-int-to-pointer-cast -I"$gen" -c "$lib/module.c" -o "$gen/module.o"
"${gcc[@]}" -nostartfiles "$gen/start.o" "$gen/module.o" "$gen/end.o" -o "$out/Libs/keyprobe.library" -lpthread
"${cc[@]}" -I"$gen" "$here/cases/qkey.c" "$gen"/keyprobe_*_stub.c -o "$out/C/qkey"
cp "$here"/scripts/*.step "$out/C/"; rm -r "$gen"
