#!/bin/bash
# hears.library. MIT licence. usage: CC= SDK= [INC=] hears.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"; out=$(cd "$1" && pwd) gm=$(realpath "$2") g=$(mktemp -d)
mkdir -p "$g"/{proto,clib,inline,defines}; gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w ${EXTRA:-} "-I$g"); cp "$here/hears.conf" "$g/"
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/hears.conf" -d "$g" $m hears library; done
for f in start end; do "${gcc[@]}" -include hears_libdefs.h -c "$g/hears_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" -c "$here/hears.c" -o "$g/hears.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/hears.o" "$g/end.o" -o "$out/Libs/hears.library"; rm -rf "${g:?}"
