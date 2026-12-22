#!/usr/bin/env python3
"""Judge R0 runs from their logs.  Part of aros-crt, MIT licensed.

usage: analyse.py RUNS_DIR [--json FILE]

RUNS_DIR/<scenario>/<repetition>/ as written by run-guest.sh.  The same rules
apply to every pair.  A check is PASS, FAIL, or N/A when the run did not
create the condition it needs: in particular a program that got another
return address than the retained base says nothing about base reuse.

Checks
  completed  the guest ran the whole script (otherwise CRASH or HANG)
  isolation  a program that meets a retained base of an ended program with its
             own task and return address gets a base of its own
  umask      every program starts with the default umask 022
  stdout     each program's printf() line is in its own output file
  fd1        descriptor 1 is the program's own Output()
  bindings   posixc's stdc base is the program's stdc base
  stable     reopening posixc.library gives a program the base it started with
  memory     memory a program did not free is released when it ends
  recovered  expunging the retaining library from the driver releases the
             memory that ended programs left behind (scenarios with a flush)

The report groups them: CONTEXT (isolation, umask, memory, recovered), STDIO
(stdout, fd1), BASES (bindings, stable) and CRASH (completed).  Memory that
the flush gives back was not lost: its owner outlived the program.  What stays
missing after the quiet period, beyond the controls, is a leak.  A crash ends a
run early, so the checks of the programs after it are missing, not passed.
"""
import argparse
import collections
import json
import re
import sys
from pathlib import Path

DEFAULT_UMASK = 0o022
LEAK_TOLERANCE = 0.5    # share of the leaked size that may stay allocated
GROUPS = {"CRASH": ("completed",), "CONTEXT": ("isolation", "umask", "memory", "recovered"),
          "STDIO": ("stdout", "fd1"), "BASES": ("bindings", "stable")}


def parse(path):
    records = []
    if path.exists():
        for line in path.read_text(errors="replace").splitlines():
            kind, *fields = line.split()
            record = {"kind": kind}
            for field in fields:
                key, _, value = field.partition("=")
                if key not in ("tag", "when", "child", "library"):
                    value = int(value or "0", 16)
                record[key] = value
            records.append(record)
    return records


def verdict(bad, tested):
    return "FAIL" if bad else "PASS" if tested else "N/A"


def analyse(run):
    out = run / "upper/out"
    records = parse(out / "probe.log")
    serial = (run / "serial.log").read_text(errors="replace")
    states = [r for r in records if r["kind"] == "state"]
    starts = [r for r in states if r["when"] == "start"]
    notes = []
    result = {}

    if (out / "done.log").exists():
        result["completed"] = "PASS"
    else:
        crash = re.search(r"crashed: alert (\w+)|Trap signal (\d+)|Program failed", serial)
        result["completed"] = "CRASH" if crash else "HANG"
        notes.append(crash.group(0) if crash else "no crash report before the timeout")

    # Programs that ended, and those that retain a library's opens, in order.
    first = {r["tag"]: r for r in starts}
    holders = [r["tag"] for r in records
               if r["kind"] == "hold" and r["after"] and not r["before"]]
    order = [r["tag"] for r in starts]
    active_parents = {r["tag"] for r in records if r["kind"] in ("nest", "share")}
    # In a crashed run the driver may not have logged its first nest yet.
    active_parents |= {t for t in order if t == "D"}

    tested = bad = 0
    for holder in holders:
        flushed = False
        a = first[holder]
        held = records.index(next(r for r in records if r["kind"] == "hold" and r["tag"] == holder))
        for r in records[held:]:
            if r["kind"] == "flush" and not r["after"]:
                flushed = True
            if (r["kind"] != "state" or r["when"] != "start" or flushed
                    or r["tag"] == holder or r["tag"] in active_parents):
                continue
            if (r["task"], r["retaddr"]) != (a["task"], a["retaddr"]):
                continue
            tested += 1
            if r["posixc"] == a["posixc"]:
                bad += 1
                notes.append(f"{r['tag']} was given {holder}'s posixc base")
    result["isolation"] = verdict(bad, tested)

    wrong = [r["tag"] for r in starts if r["umask"] != DEFAULT_UMASK]
    result["umask"] = verdict(wrong, starts)
    if wrong:
        notes.append("inherited umask: " + " ".join(wrong))

    lines = collections.defaultdict(list)
    for file in out.glob("*.txt"):
        for tag in re.findall(r"^(\w+): printf line$", file.read_text(errors="replace"), re.M):
            lines[tag].append(file.stem)
    # A program that was running when the guest crashed had not flushed yet.
    shared = {r["child"] for r in records if r["kind"] == "share"}   # no file of their own
    shared |= {r["tag"] for r in records if r["kind"] == "silent"}
    if shared:
        shared.add("D")
    ended = [t for t in order if t not in shared and ( result["completed"] == "PASS" or t != order[-1] and t not in active_parents)]
    wrong = [t for t in ended if lines[t] != [t]]
    result["stdout"] = verdict(wrong, ended)
    if wrong:
        notes.append("printf line lost or misplaced: "
                     + " ".join(f"{t}->{','.join(lines[t]) or 'nowhere'}" for t in wrong))

    for name, left, right in (("fd1", "fd1", "output"),
                              ("bindings", "posixc_stdc", "stdc"),
                              ("stable", "reopen", "posixc")):
        judged = [r for r in states if r[left] or name != "stable"]    # 0: passive
        wrong = [f"{r['tag']}/{r['when']}" for r in judged if r[left] != r[right]]
        result[name] = verdict(wrong, judged)
        if wrong:
            notes.append(f"{name}: " + " ".join(wrong))

    # Free memory seen by the driver after each child, relative to the state
    # after the last child that ended before a library was retained.
    driver = [(i, r) for i, r in enumerate(records) if r["kind"] == "state" and r["tag"] == "D"]
    leaks = [(i, r) for i, r in enumerate(records) if r["kind"] == "leak" and r["tag"] != "D"]
    series = []
    kept_by = []
    for i, r in leaks:
        before = [s for k, s in driver if k < i]
        after = [s for k, s in driver if k > i]
        if not before or not after:
            continue
        kept = before[-1]["free"] - after[0]["free"]
        if r["tag"] in holders:     # the library itself stays loaded: use the program's own view
            own = [s for k, s in enumerate(records[:i]) if s["kind"] == "state" and s["tag"] == r["tag"]]
            kept = own[-1]["free"] - after[0]["free"]
        series.append((r["tag"], kept))
        if kept > r["size"] * LEAK_TOLERANCE:
            kept_by.append(r["tag"])
    result["memory"] = verdict(kept_by, series)
    if kept_by:
        notes.append("memory kept after the end of: " + " ".join(kept_by))
    metrics = {"kept_kib": [(t, round(k / 1024)) for t, k in series]}
    # Levels of free memory in the driver: before a library is retained (after
    # P0), after the last command, after the flush and after a quiet period.
    # Shortfalls are relative to the first; compare them with the controls.
    if series:      # root open counts seen by the driver: posixc/stdc/stdcio
        metrics["opens"] = ["/".join(str(r["opens_" + n]) for n in ("posixc", "stdc", "stdcio"))
                            for _, r in driver]
    flush = next((i for i, r in enumerate(records) if r["kind"] == "flush" and r["tag"] == "D"), None)
    first_hold = next((i for i, r in enumerate(records) if r["kind"] == "hold"), None)
    if flush is not None and first_hold is not None:
        base = [s for k, s in driver if k < first_hold][-1]["free"]
        last = [s for k, s in driver if k < flush][-1]["free"]
        after = [s for k, s in driver if k > flush]
        metrics["free_kib"] = {"before_retention": round(base / 1024)}
        metrics["shortfall_kib"] = {"after_last_command": round((base - last) / 1024)}
        for state in after:
            metrics["shortfall_kib"]["after_" + state["when"]] = round((base - state["free"]) / 1024)
        if after and kept_by:
            residual = base - after[-1]["free"]
            result["recovered"] = verdict(residual > leaks[0][1]["size"] * LEAK_TOLERANCE, True)
    return result, notes, metrics


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("runs", type=Path)
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()
    report = {}
    for scenario in sorted(p for p in args.runs.iterdir() if p.is_dir()):
        runs = sorted(p for p in scenario.iterdir() if (p / "serial.log").exists())
        if not runs:
            continue
        counts = collections.defaultdict(collections.Counter)
        notes = collections.Counter()
        metrics = {}
        for run in runs:
            result, remarks, measured = analyse(run)
            for check, value in result.items():
                counts[check][value] += 1
            notes.update(remarks)
            metrics[run.name] = measured
        report[scenario.name] = {"runs": len(runs), "checks": counts, "notes": notes, "metrics": metrics}
        print(f"{scenario.name} ({len(runs)} runs)")
        for group, checks in GROUPS.items():
            print(f"  {group:8}" + "; ".join(
                f"{c}: " + ", ".join(f"{v} {n}" for v, n in counts[c].most_common())
                for c in checks if counts[c]))
        for note, n in notes.most_common():
            print(f"    [{n}x] {note}")
        for name, measured in metrics.items():
            if measured["kept_kib"]:
                print(f"    run {name}: KiB kept " + " ".join(f"{t}={k}" for t, k in measured["kept_kib"])
                      + (f"; shortfall {measured['shortfall_kib']}" if "shortfall_kib" in measured else ""))
                print("      opens posixc/stdc/stdcio: " + " ".join(measured["opens"]))
    if args.json:
        args.json.write_text(json.dumps(report, indent=1) + "\n")
    return 0 if report else 1


if __name__ == "__main__":
    sys.exit(main())
