#!/bin/bash
# The whole suite: all tables, verdicts, comparison with the stored verdicts.
# usage: run-suite.sh PROGRAMS SYSTEMS NEW_OUT [RUNS [JOBS]]
#   PROGRAMS  from build.sh      SYSTEMS  from make-base.sh, or your own
#   RUNS      for each case, default 2; results that are to count need 5
#   JOBS      guests at once, default: processors but two, at most 6
#   TABLES    (environment) default: instrument cases third fourth complement
# About 220 cases for each system; 10 to 60 s for each run. MIT licence.
set -euo pipefail
main() {	# read as a whole, so that a change of this file does not disturb a run
here=$(cd "$(dirname "$0")" && pwd); [ $# -ge 3 ] || { sed -n '2,8s/^# //p' "$0"; exit 2; }
"$here/check-host.sh" || exit 2
prog=$(realpath -e "$1") sys=$(realpath -e "$2") runs=${4:-2}; n=$(($(nproc) - 2)); n=$((n < 1 ? 1 : n > 6 ? 6 : n)); jobs=${5:-$n}
[ ! -e "$3" ] || { echo "$3 exists" >&2; exit 2; }
mkdir -p "$3"; out=$(cd "$3" && pwd); suite=$(cat "$here/VERSION"); all=0
for t in ${TABLES:-instrument cases third fourth complement}; do
	f=$here/cases-$t.tsv; [ "$t" != cases ] || f=$here/cases.tsv
	echo "[$(date +%T)] $t"; CASES=$f "$here/campaign.sh" "$prog" "$sys" "$out/$t" "$runs" "$jobs"
	python3 -I "$here/judge.py" "$out/$t" > "$out/verdicts-$t.txt"
	for s in "$sys"/*/; do s=$(basename "$s"); base=$(python3 -I "$here/which-base.py" "$sys/$s"); base=${base##* base }; base=${base%% (*}
		want=$here/expected/$suite/$t.txt
		if ! grep -qxF "== $base" "$want" 2> /dev/null; then echo "  $s ($base): nothing stored to compare with"; continue; fi
		d=$(python3 -I "$here/compare.py" "$want:$base" "$out/verdicts-$t.txt:$s"); echo "$d" | sed "s/^/  $s: /"
		[ "$(echo "$d" | wc -l)" = 1 ] || all=1
	done
done
cat "$out"/*/not-started.txt 2> /dev/null | sed 's/^/started again, no display: /' || true
[ $all = 0 ] && echo "All verdicts as stored for suite $suite." || echo "DIFFERENCES from the stored verdicts, see above. T01b and T26 d change by chance now and then, see docs/suite-maturity.md."
exit $all
}
main "$@"
