#!/usr/bin/env python3
"""which-base.py SYSTEM_DIR [--sums] : names the base by the contents of its
libraries (bases.tsv), not by the name of the directory. AROS writes the date
of the build into each library; it is masked, so that the same sources built
on another day are the same base. A build in another directory differs all the
same (a source path in posixc, the banner in dos). make-base.sh therefore leaves
built.tsv, with the recipe and the sums of what it built; if they still fit, the
base is named by that. MIT licence."""
import collections, csv, hashlib, os, re, sys
here = os.path.dirname(os.path.abspath(__file__)); d = sys.argv[1]
def total(path):
    b = open(path, 'rb').read()
    return hashlib.sha256(re.sub(rb'(\$VER: [^\0\n]{1,80}?\()\d{1,2}\.\d{1,2}\.\d{4}\)', rb'\1date)', b)).hexdigest()
have = {f'{x}/{f}': total(f'{d}/{x}/{f}') for x in ('Libs', 'Devs') if os.path.isdir(f'{d}/{x}') for f in sorted(os.listdir(f'{d}/{x}'))}
if '--sums' in sys.argv:
    for f, h in have.items(): print(f, h)
    sys.exit()
known = collections.defaultdict(dict)
for r in csv.DictReader(open(f'{here}/bases.tsv'), delimiter='\t'): known[r['base']][r['file']] = r['dateless']
name = next((b for b, f in known.items() if f == have), None)
try: built = [l.rstrip('\n').split('\t') for l in open(f'{d}/built.tsv')]
except OSError: built = []
if not name and built and {f: h for b, f, h in built} == have: name = built[0][0] + ' (built by recipe)'
if not name: name = ('UNKNOWN: ' + ' '.join(f'{k}={v[:12]}' for k, v in have.items()))
print(f'system {os.path.basename(os.path.normpath(d))} base {name}')
