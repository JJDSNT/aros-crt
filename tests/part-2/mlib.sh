#!/bin/bash
# mlib.library (one base, relative C library, as freetype2.conf) and its clients muse and musedos. MIT licence. usage: CC= SDK= [INC=] mlib.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"/{C,Libs}; out=$(cd "$1" && pwd) gm=$(realpath "$2") n=mlib g=$(mktemp -d); mkdir -p "$g"/{proto,clib,inline,defines}
printf '##begin config\nbasename Mlib\nversion 1.0\ndate 29.12.2026\nrellib z1\nrellib posixc\nrellib stdc\nforcebase PosixCBase\n##end config\n##begin cdef\n#include <exec/types.h>\n##end cdef\n##begin functionlist\nint Do(int what, int n, const char *t)\n##end functionlist\n' > "$g/$n.conf"
gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w "-I$g"); rel=(-D__Z1_RELLIBBASE__ -D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__)
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/$n.conf" -d "$g" $m $n library; done
for f in start end; do "${gcc[@]}" "${rel[@]}" -include ${n}_libdefs.h -c "$g/${n}_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" "${rel[@]}" -c "$here/mlib.c" -o "$g/x.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" -nostdc -lpthread -Wl,--start-group -lz1_rel -lposixc_rel -lstdc_rel -Wl,--end-group -o "$out/Libs/$n.library"
"${gcc[@]}" "$here/muse.c" "$g"/${n}_*stub.c -o "$out/C/muse" -lpthread
"${gcc[@]}" -DDOSONLY -fno-builtin -nostartfiles -nostdc "$here/muse.c" "$g"/${n}_*stub.c -o "$out/C/musedos" -lamiga -lexec -ldos -lutility
rm -rf "${g:?}"
