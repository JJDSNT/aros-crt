#!/bin/bash
# usage: [TARGET=up|m68k|raspi] build.sh KEYPROBE_BUILD NEW_OUTDIR
#   KEYPROBE_BUILD is an output of ../pthread-keys/build.sh for the same target
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); . "$here/../pthread-keys/target.sh"
[ ! -e "$2" ] || { echo "$2 exists" >&2; exit 2; }
mkdir -p "$2"
"${gcc[@]}" -O2 -Wall -Wno-pointer-sign -I"$1/gen" "$here/r1child.c" "$1"/gen/keyprobe_*_stub.c -o "$2/r1child"
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib "$here/r1driver.c" -o "$2/r1driver"
