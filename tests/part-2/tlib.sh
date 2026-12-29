#!/bin/bash
# tlib.library. MIT licence. usage: CC= SDK= tlib.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"; out=$(cd "$1" && pwd) gm=$(realpath "$2") g=$(mktemp -d)
mkdir -p "$g"/{proto,clib,inline,defines}; gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w "-I$g"); cp "$here/tlib.conf" "$g/tlib.conf"
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/tlib.conf" -d "$g" $m tlib library; done
for f in start end; do "${gcc[@]}" -include tlib_libdefs.h -c "$g/tlib_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" -c "$here/tlib.c" -o "$g/x.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" -lpthread -o "$out/Libs/tlib.library"; rm -rf "${g:?}"
