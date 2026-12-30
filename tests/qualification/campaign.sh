#!/bin/bash
# Runs every case on every system, each run in a fresh guest.
# usage: campaign.sh PROGRAMS SYSTEMS_DIR NEW_OUT RUNS JOBS [TEST...]
#   PROGRAMS     from build.sh
#   CASES        (environment) another table than cases.tsv
#   GUEST        (environment) another system image, see run.sh
#   RUNNER, LIMIT  (environment) for another target: called like run.sh; seconds for each run
#   SYSTEMS_DIR  one directory for each system, with the Libs/ it lays over the guest
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); prog=$(realpath -e "$1") sys=$(realpath -e "$2") out=$3 runs=$4 jobs=$5; shift 5
[ ! -e "$out" ] || { echo "$out exists" >&2; exit 2; }
"$here/../space.sh" check
mkdir -p "$out"; out=$(cd "$out" && pwd); export here prog sys out LINES_SHOWN=60
# What was run, with what: goes with the results.
{	echo "suite $(cat "$here/VERSION") commit $(git -C "$here" rev-parse --short HEAD)$([ -z "$(git -C "$here" status --porcelain -- .)" ] || echo ", CHANGED")"
	echo "cases $(basename "${CASES:-cases.tsv}") runs $runs guest $(basename "$(realpath "${GUEST:-${PAIR:-$HOME/aros-sdk/hosted-x86_64/current}}")") utc $(date -u +%FT%TZ)"
	for s in "$sys"/*/; do python3 -I "$here/which-base.py" "$s"; done
	(cd "$prog" && find C Libs -type f ! -name '*.step' ! -name '*.shell' -exec sha256sum {} + | sort -k2)
} > "$out/campaign.txt"
# What was asked for: the judge looks for runs that are missing.
awk -F'\t' -v t=" $* " 'NR==1 || t=="  " || index(t, " " $1 " ")' "${CASES:-$here/cases.tsv}" > "$out/cases.tsv"
one() { # SYSTEM TEST CASE N COMMANDS
	mkdir -p "$out/$1"; local r=$out/$1/$2-$3-$4 a=() c
	while IFS= read -r c; do a+=("$c"); done <<< "${5// | /$'\n'}"
	# A guest that the host could not start (no virtual display) is no run: try
	# again, and say so. Nothing else is ever repeated.
	for c in 1 2 3; do
		"${RUNNER:-$here/../reproducers/pthread-keys/run.sh}" "$r" "${LIMIT:-60}" "$prog:$sys/$1" "${a[@]}" > "$r.res" 2>&1
		! grep -q "^space: REFUSED" "$r.res" || { cat "$r.res" >&2; exit 255; }	# the rest of the campaign is not run either
		grep -q "^NOT STARTED" "$r.res" || break
		echo "$1 $2-$3-$4: not started, attempt $c" >> "$out/not-started.txt"; rm -rf "$r"
	done
	rm -rf "$r/home" "$r/xdg"
	# The copies are the same in every run; the manifest keeps their checksums.
	rm -rf "$r/inputs" "$r/upper/Libs" "$r/upper/Devs" "$r/upper/boot"; }
export -f one
for n in $(seq "$runs"); do while IFS=$'\t' read -r t c _ _ cmd; do
	[ $# = 0 ] || [[ " $* " = *" $t "* ]] || continue
	for s in "$sys"/*/; do printf '%s\0' "$(basename "$s")" "$t" "$c" "$n" "$cmd"; done
done < <(tail -n +2 "${CASES:-$here/cases.tsv}"); done | xargs -0 -n 5 -P "$jobs" bash -c 'one "$@"' _
