#!/bin/bash
# Tests of step 4: own.library and its clients. MIT licence.
# usage: [CROSS=m68k] PAIR= SDK= INC= build.sh NEW_OUT GENMODULE PTHREAD_SOURCE      the last two: unchanged or changed
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); x=$PAIR/crosstools/${CROSS:-x86_64}-aros; gm=$(realpath "$2") pt=$(realpath "$3")
mkdir -p "$1"; out=$(cd "$1" && pwd) g=$1/gen; mkdir -p "$g"/{proto,clib,inline,defines} "$out"/{obj,prog/C,prog/Libs}; cp "$here/own.conf" "$g/"
gcc=("$x-gcc" "--sysroot=$SDK" "-I${INC:?}"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-unused-value)
for f in "$pt"/*.c; do "${gcc[@]}" -O2 -w -I"$pt" -c "$f" -o "$out/obj/$(basename "$f" .c).o"; done; rm -f "$out/obj/libpthread.a"; "$x-ar" rcs "$out/obj/libpthread.a" "$out/obj"/*.o
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/own.conf" -d "$g" $m own library; done
for f in start end; do "${gcc[@]}" -O2 -w -I"$g" -include own_libdefs.h -c "$g/own_$f.c" -o "$g/$f.o"; done
"${cc[@]}" -c "$here/own.c" -o "$g/own.o"; "${gcc[@]}" -nostartfiles "$g/start.o" "$g/own.o" "$out/obj/libpthread.a" "$g/end.o" -o "$out/prog/Libs/own.library" -lpthread
"${gcc[@]}" -O2 -Wall -Wno-pointer-sign -fno-builtin -fno-toplevel-reorder -nostartfiles -nostdlib -I"$g" "$here/ouse.c" "$g"/own_*_stub.c -o "$out/prog/C/ouse"
"${cc[@]}" "$here/othread.c" "$out/obj/libpthread.a" -o "$out/prog/C/othread" -lpthread
