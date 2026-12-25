#!/bin/bash
# usage: [TARGET=up|smp|m68k] build.sh KEYPROBE_BUILD NEW_OUTDIR
#   KEYPROBE_BUILD is an output of ../pthread-keys/build.sh for the same target
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); . "$here/../pthread-keys/target.sh"
[ ! -e "$2" ] || { echo "$2 exists" >&2; exit 2; }
mkdir -p "$2"
"${gcc[@]}" -O2 -Wall -Wno-pointer-sign -Wno-volatile-register-var -I"$1/gen" "$here/slotprobe.c" "$1"/gen/keyprobe_*_stub.c -o "$2/slotprobe"
# The same program with the ordinary and with the relbase C libraries
"${gcc[@]}" -O2 -c "$here/relprog.c" -o "$2/relprog.o"
"${gcc[@]}" "$2/relprog.o" -o "$2/plainprog"
"${gcc[@]}" -nostdc "$2/relprog.o" "$("${gcc[@]}" -print-file-name=relbases.o)" -lposixc_rel -lstdcio_rel -lstdc_rel -o "$2/relprog" ||
	echo "relprog not built" >&2
rm "$2/relprog.o"
