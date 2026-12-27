#!/bin/bash
# A library that stays: one such program in each guest, the last. Runs 1, 2: lib; 3, 4: doslib; odd: Write().
# What a program printed comes before what the owner of its output writes next. MIT licence.
# usage: . sdk.env; run.sh NEW_OUT SYSTEM...      right: "progown"; raw with Write() has to be wrong
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); out=$1; shift; [ ! -e "$out" ]; mkdir -p "$out"/prog/{C,Libs}; touch "$out/prog/Libs/none"; out=$(cd "$out" && pwd)
gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")")
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib "$here/owner.c" -o "$out/prog/C/owner"; "${gcc[@]}" -O2 -Wall "$here/kid.c" -o "$out/prog/C/kid"
one() { r=$out/$(basename "$1")-$2; a=("Wait 8"); for m in raw dos dossel plain exit sel; do for w in w f; do a+=("owner $m-$w $m $w"); done; done; [ $(($2 % 2)) = 1 ] && w=w || w=f; a+=("owner $3-$w $3 $w")
	"$here/../../pthread-keys/run.sh" "$r" 60 "$out/prog:$1" "${a[@]}" > "$r.res" 2>&1 || true; rm -rf "$r"/{home,xdg,inputs,upper/Libs,upper/Devs,upper/boot}; }
export -f one; export here out
for n in 1 2 3 4; do for y; do printf '%s\0' "$(realpath "$y")" $n $([ $n -le 2 ] && echo lib || echo doslib); done; done | xargs -0 -n3 -P"${JOBS:-3}" bash -c 'one "$@"' _
printf '%-24s' ""; for m in raw dos dossel plain exit sel lib doslib; do printf ' %-12s %-12s' "$m Write" "$m FPuts"; done; echo
for y; do for n in 1 2 3 4; do r=$out/$(basename "$y")-$n; printf '%-24s' "$(basename "$y")"; for m in raw dos dossel plain exit sel lib doslib; do for w in w f; do printf ' %-12s' "$(cat "$r/upper/out/$m-$w.txt" 2>/dev/null || echo "-")"; done; done; [ ! -e "$r/trap" ] || printf ' CRASH'; echo; done; done
