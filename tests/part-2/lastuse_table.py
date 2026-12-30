# Original project material, MIT licence. Medians of `lastuse speed` runs. usage: python3 -I lastuse_table.py speed.txt
import re, sys, statistics as st
d = {}
for l in open(sys.argv[1]):
    m = re.match(r'(\w+) (\w+) round (\d+): others (\d+) ', l)
    if not m: continue
    for k in ('thread', 'program', 'offer and leave'):
        for v in re.findall(k + r' ([\d.]+) us', l): d.setdefault((k, int(m[4]), m[1] + ' ' + m[2]), []).append(float(v))
for k, v in sorted(d.items()): print(f'{k[0]:16}{k[1]:5} others  {k[2]:18} n {len(v):2}  median {st.median(v):8.3f}  min {min(v):8.3f}  max {max(v):8.3f} us')
