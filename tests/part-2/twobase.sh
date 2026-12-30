#!/bin/bash
# twobase, byhand, byhand.library. MIT licence. usage: CC= SDK= twobase.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"/{C,Libs}; out=$(cd "$1" && pwd) gm=$(realpath "$2") g=$(mktemp -d)
mkdir -p "$g"/{proto,clib,inline,defines}; cc=("$CC" "--sysroot=$SDK" -O2 -w "-I$g"); cp "$here/byhand.conf" "$g/"
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/byhand.conf" -d "$g" $m byhand library; done
for f in start end; do "${cc[@]}" -include byhand_libdefs.h -c "$g/byhand_$f.c" -o "$g/$f.o"; done; "${cc[@]}" -c "$here/byhandlib.c" -o "$g/x.o"
"${cc[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" -o "$out/Libs/byhand.library"
"${cc[@]}" "$here/byhand.c" "$g"/byhand_*stub.c -o "$out/C/byhand"; "${cc[@]}" "$here/twobase.c" -o "$out/C/twobase" -lpthread; rm -rf "${g:?}"
