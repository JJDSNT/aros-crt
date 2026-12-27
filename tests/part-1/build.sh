#!/bin/bash
# Builds the programs of part 1. MIT licence.
# usage: [CROSS=m68k] PAIR= SDK= INC= build.sh NEW_OR_OLD_OUTDIR     INC: headers of the new task.resource
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"
cc=("$PAIR/crosstools/${CROSS:-x86_64}-aros-gcc" "--sysroot=$SDK" -O2 -Wall -Wno-pointer-sign "-I${INC:?}")
"${cc[@]}" -fno-builtin -nostartfiles -nostdlib "$here/runraw.c" -o "$1/runraw"
for p in ownertest runtest runchild costprobe loadrace loadcross; do "${cc[@]}" "$here/$p.c" -o "$1/$p"; done
"${cc[@]}" "$here/loadtest.c" -o "$1/loadtest"; mkdir -p "$1-libs/"{C,Libs}; rm -f "$1-libs/Libs/"*; echo part-1 > "$1-libs/C/part-1.txt"
for k in 0 1 2 3 4 5 6 7 8 9; do "${cc[@]}" -w -fno-builtin -nostartfiles -nostdlib -DKIND=$k "-DNAME=\"l$k.library\"" "$here/loadlib.c" -o "$1-libs/Libs/l$k.library"; done
