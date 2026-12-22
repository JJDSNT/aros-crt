#!/bin/sh
# Run every scenario REPEAT times against one pair and judge the logs.
# usage: run-all.sh PAIR LABEL [REPEAT [JOBS]]
# LABEL names the run set, .work/runs/LABEL.  PROGRAMS=DIR uses probes built
# before (for example with the other pair) instead of building them.
set -eu
here=$(CDPATH= cd -P -- "$(dirname -- "$0")" && pwd)
work=$(CDPATH= cd -P -- "$here/../../.." && pwd)/.work
pair=$(realpath -e "$1"); label=$2; repeat=${3:-5}; jobs=${4:-3}
[ ! -e "$work/runs/$label" ] || { echo "$work/runs/$label exists" >&2; exit 2; }
"$HOME/aros-sdk/tools/disk-check.sh" "$work"
programs=${PROGRAMS:-$work/bin/$label}
[ -n "${PROGRAMS:-}" ] || "$here/build-probes.sh" "$pair" "$programs"
for scenario in "$here"/scenarios/*; do
	for n in $(seq "$repeat"); do echo "$(basename "$scenario")/$n $scenario"; done
done | xargs -P "$jobs" -L 1 sh -c \
	'"$0/run-guest.sh" "$1" "$2" "$3/$4" "$5" "${R0_TIMEOUT:-30}"' \
	"$here" "$pair/guest" "$programs" "$label" > "$work/$label.out"
grep -c ' complete' "$work/$label.out" || true
python3 "$here/analyse.py" "$work/runs/$label" --json "$work/$label.json"
