#!/bin/bash
# chainx.library. MIT licence. usage: CC= SDK= [INC=] chainx.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"; out=$(cd "$1" && pwd) gm=$(realpath "$2") g=$(mktemp -d)
mkdir -p "$g"/{proto,clib,inline,defines}; gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w ${EXTRA:-} "-I$g"); cp "$here/chain.conf" "$g/chainx.conf"
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/chainx.conf" -d "$g" $m chainx library; done
for f in start end; do "${gcc[@]}" -include chainx_libdefs.h -c "$g/chainx_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" -c "$here/chainlib.c" -o "$g/x.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" -o "$out/Libs/chainx.library"; rm -rf "${g:?}"
