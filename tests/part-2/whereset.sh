#!/bin/bash
# whereset and its two libraries. MIT licence. usage: CC= SDK= [LIBS=] whereset.sh PROGDIR GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"/{C,Libs}; out=$(cd "$1" && pwd) gm=$(realpath "$2")
for k in 1 2; do n=wherese$k g=$(mktemp -d); mkdir -p "$g"/{proto,clib,inline,defines}
printf '##begin config\nbasename Wherese%s\nversion 1.0\ndate 29.12.2026\n##end config\n##begin cdef\n#include <exec/types.h>\n##end cdef\n##begin functionlist\nIPTR Seen(int which)\n##end functionlist\n' $k > "$g/$n.conf"
c=("$CC" "--sysroot=$SDK" -O2 -w -fno-builtin "-I$g" -DLIBRARY); [ $k = 1 ] || c+=(-DSECOND)
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/$n.conf" -d "$g" $m $n library; done
for f in start end; do "${c[@]}" -include ${n}_libdefs.h -c "$g/${n}_$f.c" -o "$g/$f.o"; done; "${c[@]}" -c "$here/whereset.c" -o "$g/x.o"
"${c[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" -o "$out/Libs/$n.library"; rm -rf "${g:?}"; done
"$CC" "--sysroot=$SDK" -O2 -w -fno-builtin -fno-toplevel-reorder -nostartfiles -nostdlib "$here/whereset.c" -o "$out/C/whereset" ${LIBS:-}
