#!/bin/bash
# Builds libpthread.a from a copy of upstream's compiler/pthread.
# usage: [TARGET=up|smp|m68k] build-pthread.sh SOURCE_DIR NEW_OUTDIR
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); . "$here/target.sh"
[ ! -e "$2" ] || { echo "$2 exists" >&2; exit 2; }
mkdir -p "$2"; out=$(cd "$2" && pwd); cd "$1"
for f in *.c; do "${gcc[@]}" -O2 -Wall -Wno-pointer-sign -I. -c "$f" -o "$out/${f%.c}.o"; done
"$ar" rcs "$out/libpthread.a" "$out"/*.o
