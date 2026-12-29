#!/bin/bash
# cend.library and its clients. MIT licence. usage: CC= CXX= SDK= [INC=] [ENDS=dir with the objects of the module's end] cend.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"/{C,Libs}; out=$(cd "$1" && pwd) gm=$(realpath "$2") n=cend g=$(mktemp -d); mkdir -p "$g"/{proto,clib,inline,defines}
printf '##begin config\nbasename Cend\nversion 1.0\ndate 29.12.2026\nrellib posixc\nrellib stdc\nforcebase PosixCBase\n##end config\n##begin cdef\n#include <exec/types.h>\n##end cdef\n##begin functionlist\nIPTR Do(int what, int n)\n##end functionlist\n' > "$g/$n.conf"
f=("--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w "-I$g"); rel=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__)
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/$n.conf" -d "$g" $m $n library; done
for x in start end; do "$CC" "${f[@]}" "${rel[@]}" -include ${n}_libdefs.h -c "$g/${n}_$x.c" -o "$g/$x.o"; done; "$CXX" "${f[@]}" "${rel[@]}" -c "$here/cend.cpp" -o "$g/x.o"
"$CXX" "${f[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" ${ENDS:-} -nostdc -Wl,--start-group -lstdc++ -lposixc_rel -lstdc_rel -Wl,--end-group ${EXTRA:-} -o "$out/Libs/$n.library"
for c in cuse bare; do "$CC" "${f[@]}" "$here/$c.c" "$g"/${n}_*stub.c -o "$out/C/$c" -lpthread ${EXTRA:-}; done
rm -rf "${g:?}"
