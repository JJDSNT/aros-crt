#!/bin/bash
# The notification hooks called without a lock, under a referee. MIT licence. usage: run.sh NOTIFY_CORE_DIR [SECONDS]     the directory has notify_core.[ch]
set -uo pipefail; here=$(cd "$(dirname "$0")" && pwd); src=$(realpath -e "$1"); s=${2:-3}; d=$(mktemp -d); trap 'rm -rf "${d:?}"' EXIT
mk() { mkdir "$d/$1"; cp "$here"/*.[ch] "$src"/notify_core.[ch] "$d/$1"; [ -z "$3" ] || python3 -I - "$d/$1/notify_core.c" "$3" "$4" <<'P' || return 1
import sys
p, a, b = sys.argv[1:]; s = open(p).read(); assert s.count(a) == 1, (a, s.count(a)); open(p, 'w').write(s.replace(a, b))
P
	(cd "$d/$1" && gcc -O1 -g -w -fsanitize=$2 -DGONE="${5:-notify_TaskGone}" ${6:-} notify_core.c notify_test.c -o t -pthread); }
one() { local n=$1 san=$2 text=$3; shift 3; { echo "$text"; mk $n $san "$@" || { echo "   NOT BUILT"; return; }
	for m in rules "race $s"; do ASAN_OPTIONS=detect_leaks=0 timeout $((s + 6)) setarch -R "$d/$n/t" $m > "$d/$n/o" 2>&1; r=$?; if [ $r = 0 ]; then cat "$d/$n/o"; else echo "   ${m% *}: exit $r$([ $r = 124 ] && echo ' DOES NOT END'), $(grep -m1 -oE 'WRONG.*|(Address|Thread)Sanitizer: [a-zSEGV -]*|stack smashing' "$d/$n/o")"; fi; done; } > "$d/$n.txt" 2>&1; }
one a address "as it is, address sanitizer" "" "" &
one t thread "as it is, thread sanitizer" "" "" &
one f1 address "fault put in: does not wait for a call in progress" "if (!others) break;" "break;" & wait
one f2 address "fault put in: who goes on is not told that the next one has gone" "if (c->nc_Next == hook) c->nc_Next = after(c, hook);" "" &
one f3 address "fault put in: the end of the telling is not moved" "if (c->nc_Stop == hook) c->nc_Stop = c->nc_Back ? hook->mln_Succ : hook->mln_Pred;" "" &
one f4 address "fault put in: what a stopped teller leaves is not taken away" "" "" "(void)" & wait
one f5 address "fault put in: who waits is not woken when the teller is stopped" "cut_(n); if (was) wake(np, was); }" "cut_(n); }" &
one f6 address "fault put in: waits for itself, as RemTaskNotifyHook() does today" "mine = TRUE; else others = TRUE;" "others = TRUE; else others = TRUE;" &
one f7 thread "fault put in: the stack of a stopped teller is used again before his record is taken away" "" "" "notify_TaskGone" -DLATE=1; wait
for x in a t f1 f2 f3 f4 f5 f6 f7; do cat "$d/$x.txt"; done
