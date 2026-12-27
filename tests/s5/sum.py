#!/usr/bin/env python3
"""Facts of repeated T31 runs, by case. MIT licence.   usage: sum.py DIR...   (each as run.sh leaves it)"""
import collections, glob, os, re, sys
t = lambda p: open(p, errors='replace').read() if os.path.exists(p) else ''
R = collections.defaultdict(list)
for d in sys.argv[1:]:
    for r in glob.glob(d + '/*/manifest.txt'):
        r = os.path.dirname(r); s, k = os.path.basename(r).rsplit('-', 1); o = t(r + '/upper/out/t31.log'); f = []
        if os.path.exists(r + '/trap'): f.append('CRASH')
        elif not t(r + '/upper/out/done.log'): f.append('NO END')
        for a, b in re.findall(r"(\w (?:read|copy|step) got) \w+ text (\w+)", o): f.append(f'{a[0]}:{b[0] if b != "none" else "error"}')
        f += ['same number ' + str(int(x, 16)) for x in re.findall(r'as held (\w+)|held number (\w+)', o) for x in x if x]
        f += ["held free " + str(int(x, 16)) for x in re.findall(r'^held free (\w+)', o, re.M)] + ["A's file free " + str(int(x, 16)) for x in re.findall(r"A's file free (\w+)", o)]
        f += ['unload there ' + ','.join(str(int(x, 16)) for x in re.findall(r'unload: there (\w+)', o))] if k in ('held', 'b') else []
        f += [f'state errno {int(e, 16)} umask {int(u, 16):03o} {w.strip()}' for e, u, w in re.findall(r'^state errno (\w+) umask (\w+) directory (.*)', o, re.M)]
        m = {a: int(b, 16) for a, b in re.findall(r'^mem (\w+) (\w+)', t(r + '/upper/out/driver.log'), re.M)}
        if 'after' in m: f.append(f"missing {round((m['start'] - m['after']) / 1000)}k while the worker lives, {round((m['start'] - m.get('end', 0)) / 1000)}k at the end")
        R[s, k].append(' '.join(f))
for (s, k), v in sorted(R.items()):
    for x, n in collections.Counter(v).most_common(): print(f'{s:22} {k:5} {n}x {x}')
