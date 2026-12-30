#!/bin/bash
# Space on the disks, before and after a run. Original project material, MIT licence. The rules: section 6 of the storage policy in aros-sdk.
# usage: space.sh check          refuses (exit 3) if a disk is below its floor. Run it before each build and each run. More than the project's budget is a note, no refusal
#        space.sh count          measures the project's working directory again (minutes); `check` does it itself when the last count is older than a day
#        space.sh used DIR       adds what a finished run left to the last count
#        space.sh clean RUNDIR   takes out of a finished run what was only copied in. Logs, manifest and what the guest wrote in out/ stay. KEEP=1: nothing
# AROS_DISK_MIN_GIB (50), AROS_HOST_MIN_GIB (20): floors of disk-check.sh. PROJECT_GIB (50): budget, a sign to look for waste, no command to delete what is of use. WORK: the directory that is counted
set -uo pipefail; top=$(cd "$(dirname "$0")/.." && pwd); work=${WORK:-$top/.work}; note=$work/.space; check=${DISK_CHECK:-$HOME/aros-sdk/tools/disk-check.sh}; budget=${PROJECT_GIB:-50}
no() { echo "space: REFUSED: $*" >&2; exit 3; }
count() { local k; k=$(ls -A "$work" | while IFS= read -r e; do printf '%s\0' "$work/$e"; done | xargs -0 -r -n 1 -P 6 du -xsk | awk '{s += $1} END {print int(s)}'); [ -n "$k" ] || return 1; echo "$(date +%s) $k" > "$note.new" && mv "$note.new" "$note"; }
case ${1:-} in
check)
	[ -x "$check" ] || no "$check is missing"
	# disk-check.sh passes over the host's disk if it is not there: inside WSL that is no reason to go on
	if grep -qi microsoft /proc/version && ! mountpoint -q /mnt/c; then no "the host's disk (/mnt/c) can not be seen"; fi
	"$check" >&2 || no "a disk is below its floor"
	[ -d "$work" ] || exit 0
	if [ ! -s "$note" ] || [ $(($(date +%s) - $(head -1 "$note" | cut -d' ' -f1))) -gt 86400 ]; then echo "space: counting $work" >&2; count || no "$work can not be counted"; fi
	used=$(awk 'NR == 1 {s = $2} NR > 1 {s += $1} END {print int(s / 1048576)}' "$note")
	[ "$used" -lt "$budget" ] || echo "space: note: the project uses $used GiB, more than $budget: each large environment needs a reason (docs/storage-incident-2026-12-30.md)" >&2 ;;
count) count && awk '{printf "%.1f GiB\n", $2 / 1048576}' "$note" ;;
used) [ ! -s "$note" ] || du -xsk "${2:?}" | cut -f1 >> "$note" ;;
clean)
	r=${2:?}; [ -f "$r/manifest.txt" ] || { echo "space: $r is no run" >&2; exit 2; }
	[ -z "${KEEP:-}" ] || exit 0
	mountpoint -q "$r/merged" && { echo "space: $r is in use" >&2; exit 2; }
	chmod -R u+rwx "$r/ovl-work" 2> /dev/null; rm -rf "${r:?}"/{inputs,ovl-work,home,xdg,merged} "${r:?}"/upper/{Libs,Devs,boot,C}
	# a file that the guest only opened lies in the upper layer as a copy of the image's
	i=$(sed -n 's/.* image=\([^ ]*\).*/\1/p' "$r/manifest.txt" | head -1); [ -d "$i" ] && [ -d "$r/upper" ] || exit 0
	(cd "$r/upper" && find . -path ./out -prune -o -type f -print0 | while IFS= read -r -d '' f; do [ ! -f "$i/$f" ] || ! cmp -s "$f" "$i/$f" || rm -f "$f"; done; find . -mindepth 1 -depth -type d -empty -not -path ./out -delete); exit 0 ;;
*) sed -n '3,8s/^# //p' "$0"; exit 2 ;;
esac
