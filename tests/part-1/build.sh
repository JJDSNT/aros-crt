#!/bin/bash
# Builds the programs of part 1. MIT licence.
# usage: PAIR= SDK= INC= build.sh NEW_OR_OLD_OUTDIR     INC: headers of the new task.resource
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"
cc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$SDK" -O2 -Wall -Wno-pointer-sign "-I${INC:?}")
"${cc[@]}" -fno-builtin -nostartfiles -nostdlib "$here/runraw.c" -o "$1/runraw"
for p in ownertest runtest runchild; do "${cc[@]}" "$here/$p.c" -o "$1/$p"; done
