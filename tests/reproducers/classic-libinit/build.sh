#!/bin/bash
# Builds AmigaOS hunk files with the m68k cross compiler of AROS, for a 68000. MIT licence.
# usage: PAIR= SDK= ELF2HUNK= build.sh OUTDIR
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"
one() { "$PAIR/crosstools/m68k-aros-gcc" "--sysroot=$SDK" -march=68000 -O2 -Wall -Wno-pointer-sign -fno-builtin -nostartfiles -nostdlib "${@:2}" -o "$1.elf"; "$ELF2HUNK" "$1.elf" "$1"; rm "$1.elf"; }
one "$1/libinit" "$here/main.c"; one "$1/Libs/f69a.library" -DA "$here/lib.c"; one "$1/Libs/f69b.library" "$here/lib.c"
