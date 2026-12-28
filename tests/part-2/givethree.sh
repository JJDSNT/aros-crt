#!/bin/bash
# givethree.library. MIT licence. usage: CC= SDK= [INC=] givethree.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"; out=$(cd "$1" && pwd) gm=$(realpath "$2") g=$(mktemp -d)
mkdir -p "$g"/{proto,clib,inline,defines}; gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w ${EXTRA:-} "-I$g"); cp "$here/givethree.conf" "$g/"
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/givethree.conf" -d "$g" $m givethree library; done
for f in start end; do "${gcc[@]}" -include givethree_libdefs.h -c "$g/givethree_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" -c "$here/givethree.c" -o "$g/three.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/three.o" "$g/end.o" -o "$out/Libs/givethree.library"; rm -rf "${g:?}"
