#!/bin/bash
# The core's own tests of the prototype R.1, on each system given.
# usage: SDK=... PAIR=... run.sh NEW_OUT SYSTEM...   (systems from make-base.sh)
# Prints the facts. What is expected: README.md. MIT licence.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); out=$1; shift
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
mkdir -p "$out"/prog/{C,Libs}; out=$(cd "$out" && pwd)
"$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")" -O2 -Wall -Wno-pointer-sign "$here/core.c" -o "$out/prog/C/core" -lpthread
cp "$out/prog/C/core" "$out/prog/Libs/"	# run.sh wants something there
for s in "$@"; do n=$(basename "$s")
	{ "$here/../reproducers/pthread-keys/run.sh" "$out/$n" 60 "$out/prog:$s" "Wait 8" core > "$out/$n.res" 2>&1 || true
	  rm -rf "$out/$n"/{home,xdg,inputs,upper/Libs}; } &
done; wait
for s in "$@"; do n=$(basename "$s"); echo "== $n"; tail -n +2 "$out/$n.res" | cut -c1-120; tr -cd '\11\12\40-\176' < "$out/$n/upper/out/core.log" || echo "no report"; done
