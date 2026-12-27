#!/bin/bash
# Probes of step 0. MIT licence. usage: CC=gcc SDK= INC= STDC=directory with __stdc_intbase.h build.sh NEW_OUT PROGRAM...
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); out=$1; shift; mkdir -p "$out"/prog/{C,Libs}
for p in "$@"; do $CC "--sysroot=$SDK" ${INC:+-I$INC} "-I$STDC" -O2 -Wall -Wno-pointer-sign -Wno-unused -fno-builtin -fno-toplevel-reorder -nostartfiles -nostdlib "$here/$p.c" -o "$out/prog/C/$p" ${LIBS:-}; done
