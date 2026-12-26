#!/usr/bin/env python3
"""which-base.py SYSTEM_DIR [--sums] : names the base by the contents of its
libraries (bases.tsv), not by the name of the directory. AROS writes the date
of the build into each library; it is masked, so that the same sources built
on another day are the same base. MIT licence."""
import collections, csv, hashlib, os, re, sys
here = os.path.dirname(os.path.abspath(__file__)); d = sys.argv[1]
def total(path):
    b = open(path, 'rb').read()
    return hashlib.sha256(re.sub(rb'(\$VER: [^\0\n]{1,80}?\()\d{1,2}\.\d{1,2}\.\d{4}\)', rb'\1date)', b)).hexdigest()
have = {'Libs/' + f: total(f'{d}/Libs/{f}') for f in sorted(os.listdir(f'{d}/Libs'))}
if '--sums' in sys.argv:
    for f, h in have.items(): print(f, h)
    sys.exit()
known = collections.defaultdict(dict)
for r in csv.DictReader(open(f'{here}/bases.tsv'), delimiter='\t'): known[r['base']][r['file']] = r['dateless']
name = next((b for b, f in known.items() if f == have), 'UNKNOWN: ' + ' '.join(f'{k}={v[:12]}' for k, v in have.items()))
print(f'system {os.path.basename(os.path.normpath(d))} base {name}')
