#!/bin/bash
# giveone.library and givetwo.library. MIT licence. usage: CC= SDK= [INC=] givebuild.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"; out=$(cd "$1" && pwd) gm=$(realpath "$2") g=$(mktemp -d)
mkdir -p "$g"/{proto,clib,inline,defines}; gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w ${EXTRA:-} "-I$g")
for n in one two; do cp "$here/give$n.conf" "$g/"; for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/give$n.conf" -d "$g" $m give$n library; done
  for f in start end; do "${gcc[@]}" -include give${n}_libdefs.h -c "$g/give${n}_$f.c" -o "$g/$n$f.o"; done; done
"${gcc[@]}" -c "$here/give.c" -o "$g/one.o"; "${gcc[@]}" -DTWO -c "$here/give.c" -o "$g/two.o"
"${gcc[@]}" -nostartfiles "$g/onestart.o" "$g/one.o" "$g/oneend.o" -o "$out/Libs/giveone.library"
"${gcc[@]}" -nostartfiles "$g/twostart.o" "$g/two.o" "$g"/giveone_*stub.c "$g/twoend.o" -o "$out/Libs/givetwo.library"; rm -rf "${g:?}"
