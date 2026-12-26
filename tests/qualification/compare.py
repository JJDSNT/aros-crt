#!/usr/bin/env python3
"""compare.py FILE:SYSTEM FILE:SYSTEM : two outputs of judge.py, verdict by
verdict. Counts of runs are ignored; measured values and records are not
compared. Prints what differs and what only one side has. MIT licence."""
import re, sys
def read(arg):
    path, system = arg.rsplit(':', 1); out, on = {}, False
    for l in open(path):
        if l.startswith('== '): on = l[3:].strip() == system; continue
        m = re.match(r'((?:[TP]\d+\w*|S0|I1)[^:]*): (.*)', l) if on else None
        if not m or 'reported, bytes' in l or 'QA-041' in l: continue
        v = re.sub(r'\([^)]*\)', '', m[2]); v = re.sub(r'\s{2,}.*', '', v)
        out[m[1]] = re.sub(r'\s+', ' ', v).strip(' ,;')
    assert out, f'nothing for {arg}'
    return out
a, b = map(read, sys.argv[1:3]); same = 0
for k in list(a) + [k for k in b if k not in a]:
    if k in a and k in b and a[k] == b[k]: same += 1
    else: print(f'{k}: {a.get(k, "-")}  ->  {b.get(k, "-")}')
print(f'{same} the same, {len(a)} and {len(b)} verdicts')
