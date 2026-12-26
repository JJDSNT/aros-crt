#!/usr/bin/env python3
"""pack.py OUT.json.gz SYSTEM=NAME DIR... : what the judge reads of finished
campaigns, in one file: every run's text files and whether it crashed. MIT."""
import gzip, json, os, re, sys
out, rule, dirs = sys.argv[1], sys.argv[2].split('='), sys.argv[3:]; o = {}
for d in dirs:
    for r in sorted(os.listdir(f'{d}/{rule[0]}')):
        p = f'{d}/{rule[0]}/{r}'; u = p + '/upper/out'
        if not re.fullmatch(r'\w+-\w+-\d+', r) or not os.path.isdir(p) or r in o: continue
        f = {x: open(f'{u}/{x}', errors='replace').read() for x in sorted(os.listdir(u)) if os.path.isfile(f'{u}/{x}')} if os.path.isdir(u) else {}
        o[r] = {'trap': os.path.exists(p + '/trap'), 'files': f}
t = json.dumps({rule[1]: o}, sort_keys=True); assert '/' + 'home/' not in t
gzip.GzipFile(out, 'wb', mtime=0).write(t.encode()); print(len(o), 'runs', os.path.getsize(out), 'bytes')
