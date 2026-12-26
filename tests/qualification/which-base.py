#!/usr/bin/env python3
"""which-base.py SYSTEM_DIR : names the base by the checksums of its libraries
(bases.tsv), not by the name of the directory. MIT licence."""
import collections, csv, hashlib, os, sys
here = os.path.dirname(os.path.abspath(__file__)); d = sys.argv[1]
known = collections.defaultdict(dict)
for r in csv.DictReader(open(f'{here}/bases.tsv'), delimiter='\t'): known[r['base']][r['file']] = r['sha256']
have = {'Libs/' + f: hashlib.sha256(open(f'{d}/Libs/{f}', 'rb').read()).hexdigest() for f in sorted(os.listdir(f'{d}/Libs'))}
name = next((b for b, f in known.items() if f == have), 'UNKNOWN: ' + ' '.join(f'{k}={v[:12]}' for k, v in have.items()))
print(f'system {os.path.basename(os.path.normpath(d))} base {name}')
