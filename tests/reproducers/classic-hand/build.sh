#!/bin/bash
# Builds AmigaOS hunk files with the m68k cross compiler of AROS, for a 68000. MIT licence.
# LIBNIX: a checkout of https://github.com/adtools/libnix (used: e7bfc56). Two files of it are compiled from there; nothing of it is part of this repository.
# usage: PAIR= SDK= ELF2HUNK= LIBNIX= build.sh OUTDIR
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"; t=$(mktemp -d); mkdir "$t/inc"
printf '#define ADD2EXIT(f, p)\n#define ADD2INIT(f, p)\n' > "$t/inc/stabs.h"; cp "$LIBNIX/sources/nix/stdlib"/{malloc,free}.c "$t/"; cp "$LIBNIX/sources/headers/debuglib.h" "$t/inc/"
one() { "$PAIR/crosstools/m68k-aros-gcc" "--sysroot=$SDK" -march=68000 -O2 -w -fno-builtin -nostartfiles -nostdlib "-I$t/inc" "${@:2}" "$t/malloc.c" "$t/free.c" -lgcc -o "$1.elf"; "$ELF2HUNK" "$1.elf" "$1"; rm "$1.elf"; }
one "$1/hand68" "$here/hand68.c"; one "$1/Libs/hand68.library" -DLIB "$here/hand68.c"; rm -rf "${t:?}"
