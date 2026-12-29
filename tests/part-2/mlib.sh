#!/bin/bash
# mlib.library (one base, relative C library, as freetype2.conf) and its clients muse and musedos. MIT licence. usage: CC= SDK= [INC=] [NOZ=1: without z1.library and the case g] mlib.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"/{C,Libs}; out=$(cd "$1" && pwd) gm=$(realpath "$2") n=mlib g=$(mktemp -d); mkdir -p "$g"/{proto,clib,inline,defines}; nl=$'\n'; z="rellib z1$nl"; [ -z "${NOZ:-}" ] || { z=; DZ=-DNOZ; }
printf '##begin config\nbasename Mlib\nversion 1.0\ndate 29.12.2026\n%srellib posixc\nrellib stdc\nforcebase PosixCBase\n##end config\n##begin cdef\n#include <exec/types.h>\n##end cdef\n##begin functionlist\nint Do(int what, int n, const char *t)\n##end functionlist\n' "$z" > "$g/$n.conf"
gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w "-I$g"); rel=(-D__Z1_RELLIBBASE__ -D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__)
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/$n.conf" -d "$g" $m $n library; done
for f in start end; do "${gcc[@]}" "${rel[@]}" -include ${n}_libdefs.h -c "$g/${n}_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" "${rel[@]}" ${DZ:-} -c "$here/mlib.c" -o "$g/x.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" -nostdc -lpthread -Wl,--start-group $([ -n "${DZ:-}" ] || echo -lz1_rel) -lposixc_rel -lstdc_rel -Wl,--end-group ${EXTRA:-} -o "$out/Libs/$n.library"
"${gcc[@]}" "$here/muse.c" "$g"/${n}_*stub.c -o "$out/C/muse" -lpthread ${EXTRA:-}
"${gcc[@]}" "$here/abrt.c" "$g"/${n}_*stub.c -o "$out/C/abrt" -lpthread ${EXTRA:-}
for f in "$here/muse.c" "$g"/${n}_*stub.c; do "${gcc[@]}" -DDOSONLY -fno-builtin -c "$f" -o "$g/d_$(basename "$f" .c).o"; done
"${gcc[@]}" -nostartfiles -nostdc "$g"/d_*.o -o "$out/C/musedos" -lamiga -lexec -ldos -lutility ${EXTRA:-}
rm -rf "${g:?}"
