#!/bin/bash
# ask.sh FAMILY FOLDER HOME PROMPT_FILE REPORT : one turn; goes on with the session if there is one
set -u; here=$(cd "$(dirname "$0")" && pwd); fam=$1 f=$2 h=$3 p=$(realpath "$4") out=$(realpath -m "$5")
if [ "$fam" = claude ]; then
	cd "$f" || exit 2; r=(); [ ! -s "$h/session" ] || r=(--resume "$(cat "$h/session")")
	claude -p "${r[@]}" --safe-mode --restricted --tools "Read,Grep,Glob" --allowedTools "Read(./**)" Grep Glob --permission-mode dontAsk --model claude-opus-5-6 --effort high --output-format json < "$p" > "$h/last.json" 2> "$h/err"
	python3 -I -c 'import json,sys; d=json.load(open(sys.argv[1])); open(sys.argv[2],"w").write(d["result"]); open(sys.argv[3],"w").write(d["session_id"]); print(d.get("subtype"), d.get("num_turns"), d.get("duration_ms"))' "$h/last.json" "$out" "$h/session"
else
	r=(--no-subagents); [ ! -s "$h/session" ] || r=(resume "$(cat "$h/session")")
	bash "$here/codex-box.sh" "$f" "$h" exec -m gpt-6.1-sol -c model_reasoning_effort='"high"' -c web_search='"disabled"' -c approval_policy='"never"' -c sandbox_mode='"workspace-write"' "${r[@]}" --skip-git-repo-check -o /work/report.md - < "$p" > "$h/log" 2>&1
	[ -s "$h/session" ] || sed -n 's/^session id: //p' "$h/log" | head -1 > "$h/session"; mv "$f/report.md" "$out"; tail -1 "$h/log" | cut -c1-80
fi
wc -w "$out"
