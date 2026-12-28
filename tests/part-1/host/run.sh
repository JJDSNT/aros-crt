#!/bin/bash
# The rules of rom/task/owner_core.c on this machine, with real threads. MIT licence.
# usage: run.sh AROS_SOURCE_TREE [ROUNDS]      a tree with patches/part-1 and part-2 applied
# First the code as it is (ThreadSanitizer, then AddressSanitizer), then with each of
# twelve faults put in; a fault that no case notices is reported as MISSED.
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd); src=$(realpath -e "$1")/rom/task; rounds=${2:-2000}
d=$(mktemp -d); trap 'rm -rf "${d:?}"' EXIT
prepare() { # DIR FAULT
	mkdir -p "$d/$1/resources"; cp "$src"/owner_core.[ch] "$here"/owner_place.h "$here"/owner_test.c "$d/$1"; cp "$src/task.h" "$d/$1/resources/"
	python3 -I "$here/faults.py" "$d/$1/owner_core.c" "$2"
}
build() { gcc -std=gnu11 -O1 -g -Wall -Werror -fsanitize="$2" -I"$d/$1" -I"$here/stubs" "$d/$1"/owner_{core,test}.c -o "$d/$1/$2" -lpthread; }
cases() { # DIR SANITIZER ROUNDS
	local c r=0
	for c in "rules" "held" "h1 8 $3 1" "h1 8 $3 2" "h1 3 $3 3" "h2 2 $(($3 / 10)) 1" "h3 2 $(($3 / 10)) 1" "h4 2 $3 1"; do
		timeout 120 setarch -R "$d/$1/$2" $c > "$d/$1/log" 2>&1; local x=$?
		if [ $x = 0 ]; then echo "  $c: right"; else r=1; echo "  $c: exit $x, $(grep -m1 -oE 'WRONG line.*|(Thread|Address)Sanitizer: [a-z-]+( [a-z]+)?' "$d/$1/log" || echo 'no message')"; fi
	done; return $r
}
prepare good 0; bad=0
for s in thread address; do build good $s || exit 1; echo "as it is, $s sanitizer"; cases good $s "$rounds" || bad=1; done
one() { # FAULT; three at a time
	local f=$1; prepare "f$f" $f && build "f$f" address || { echo "fault $f: NOT BUILT"; touch "$d/bad"; return; }
	{ echo "fault $f: $(python3 -I "$here/faults.py" - $f)"; if cases "f$f" address "$((rounds / 4))"; then echo "  MISSED"; touch "$d/bad"; fi; } > "$d/f$f.txt"
}
for f in 1 4 7 10; do for k in 0 1 2; do one $((f + k)) & done; wait; for k in 0 1 2; do cat "$d/f$((f + k)).txt"; done; done
[ ! -e "$d/bad" ] || bad=1
exit $bad
