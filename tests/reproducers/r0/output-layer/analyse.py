#!/usr/bin/env python3
"""Judge the logs of run.py.  Part of aros-crt, MIT licensed.
usage: analyse.py EVIDENCE_DIR"""
import collections, re, sys
from pathlib import Path


def records(text):
    for m in re.finditer(r"@R0 (\S+) ([^\n]*)", text):
        yield m[1], dict(re.findall(r"(\w+)=(\S*)", m[2]))


cells = collections.defaultdict(collections.Counter)
for path in sorted(Path(sys.argv[1]).glob("*.serial.log")):
    kind, lib, root, device, _ = path.name.split(".")[0].split("-")
    text = path.read_text(errors="replace")
    c = cells[kind, lib, root, device]
    c["runs"] += 1
    c["result " + re.search(r"@HOST result=(\w+)", text)[1]] += 1
    outputs, holder, retained, stale, last = {}, None, set(), set(), None
    for name, r in records(text):
        if name == "state" and r["tag"] in ("A", "B1", "B2"):
            assert r["handler"] == {"SYS": "EMU", "RAM": "RAM"}[device], (path, r)
            outputs[r["tag"]] = r["output"]
            c["programs"] += 1
            if holder and (r["posixc"], r["task"]) == (holder["posixc"], holder["task"]):
                c["retained base"] += 1
                retained.add(r["tag"])
                c["  fd1 is the ended program's handle"] += r["fd1"] == holder["output"]
                if r["fd1"] != r["output"]:
                    c["  fd1 != Output()"] += 1
                    stale.add(r["tag"])
            else:
                c["own base"] += 1
                c["  own base, fd1 == Output()"] += r["fd1"] == r["output"]
            this = r
        elif name == "hold" and lib != "control":
            holder = this
        elif name == "dos" and r["tag"] != "D":
            c["dos Write() complete"] += r["written"] == r["size"]
            c["dos Write() calls"] += 1
        elif name in ("stdio-begin", "stdio-end", "open-begin", "open-end"):
            last = (name, r["tag"])
            if name == "open-end":
                c["large file opened"] += 1
        elif name == "file" and r["tag"] in outputs:
            tag, group = r["tag"], "stale fd1" if r["tag"] in stale else "right fd1"
            c[f"file, {group}"] += 1
            c[f"  {group}: DOS line present"] += f"{tag}-dos|" in r["text"]
            c[f"  {group}: stdio line present"] += f"{tag}-stdio|" in r["text"]
    if "result=complete" not in text and last:
        c[f"stopped in {last[0]}, {'stale' if last[1] in stale else 'right'} fd1"] += 1
for key, c in sorted(cells.items()):
    print(" / ".join(key)); print("\n".join(f"    {n:4} {k}" for k, n in c.items()))
