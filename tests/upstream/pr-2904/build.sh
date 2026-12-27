#!/bin/bash
# pertask.library of AROS and the test of upstream #2904. This script: MIT licence.
# usage: [CROSS=m68k] PAIR= SDK= INC= PERTASK= build.sh OUT GENMODULE
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); gm=$(realpath "$2"); mkdir -p "$1"; n=$(cd "$1" && pwd) g=$1/gen; rm -rf "${g:?}"; mkdir -p "$g"/{proto,clib,inline,defines} "$n"/prog/{C,Libs}
cp "${PERTASK:?}"/{pertask.conf,pertaskbase.h,getparentbase.c,pertaskvalue.c,pertaskvalue.h} "$g/"
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/pertask.conf" -d "$g" $m pertask library; done
cc=("$PAIR/crosstools/${CROSS:-x86_64}-aros-gcc" "--sysroot=$SDK" "-I${INC:?}" "-I$g" -O2 -w '-DLC_LIBDEFS_FILE="pertask_libdefs.h"')
for f in start end; do "${cc[@]}" -include pertask_libdefs.h -c "$g/pertask_$f.c" -o "$g/$f.o"; done
for f in getparentbase pertaskvalue; do "${cc[@]}" -c "$g/$f.c" -o "$g/$f.o"; done
"${cc[@]}" -nostartfiles "$g"/{start,getparentbase,pertaskvalue,end}.o -o "$n/prog/Libs/pertask.library"
"${cc[@]}" "$here/pertaskparenttest.c" -o "$n/prog/C/pertaskparenttest"
