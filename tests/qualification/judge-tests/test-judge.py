#!/usr/bin/env python3
"""Tests the judge, not AROS: records whose right verdict is known go in, the
verdicts have to come out. MIT licence.

usage: test-judge.py [JUDGE.PY]        default ../judge.py
The records are those of a real campaign (records-*.json.gz). Each entry of
known.py changes them as a known fault would, or takes them as they are, and
says which verdict is right. Entries marked "history" were judged wrongly once."""
import glob, gzip, json, os, re, shutil, subprocess, sys, tempfile
here = os.path.dirname(os.path.abspath(__file__)); judge = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else here + '/../judge.py')
sys.dont_write_bytecode = True; sys.path.insert(0, here); from known import KNOWN
store = {}; table = {tuple(l.split('\t')[:2]): l for f in glob.glob(here + '/../cases*.tsv') if 'dw2' not in f for l in open(f).read().rstrip('\n').split('\n')[1:]}
def records(base):
    if base not in store: store[base] = json.loads(gzip.open(f'{here}/records-{base}.json.gz').read())[base]
    return store[base]
def write(d, base, tests, change):
    runs = {n: json.loads(json.dumps(r)) for n, r in records(base).items() if n.split('-')[0] in tests}
    for op in change:
        kind, where = op[0], op[1]; hit = [n for n in runs if re.fullmatch(where, n)]
        assert hit, f'nothing matches {where}'
        for n in hit:
            f = runs[n]['files']
            if kind == 'lose': del runs[n]                                    # the run never took place
            elif kind == 'crash': runs[n]['trap'] = True
            elif kind == 'unfinished': f.pop('done.log', None)
            elif kind == 'drop': f.pop(op[2], None)                           # one file is missing
            elif kind == 'put': f[op[2]] = op[3]
            elif kind == 'sub':
                new, k = re.subn(op[3], op[4], f[op[2]], flags=re.M); assert k, f'{op} changes nothing in {n}'; f[op[2]] = new
            else: raise SystemExit(f'unknown {kind}')
    for n, r in runs.items():
        u = f'{d}/{base}/{n}/upper/out'; os.makedirs(u)
        for x, t in r['files'].items(): open(f'{u}/{x}', 'w').write(t)
        if r['trap']: open(f'{d}/{base}/{n}/trap', 'w').write('TRAP\n')
    # what was meant to run: tells the judge about runs that are missing
    rows = ['test\tcase\trole\tentry\tcommands'] + [table[c] for c in sorted({tuple(n.split('-')[:2]) for n in records(base) if n.split('-')[0] in tests})]
    open(f'{d}/cases.tsv', 'w').write('\n'.join(rows) + '\n'); open(f'{d}/campaign.txt', 'w').write('cases cases.tsv runs 2 guest none utc none\n')
bad = 0
for name, base, tests, change, want in KNOWN:
    d = tempfile.mkdtemp()
    try:
        write(d, base, ['S0'] + tests.split(), change)
        p = subprocess.run([sys.executable, '-I', judge, d], capture_output=True, text=True)
        for key, right in want.items():
            m = re.findall(rf'^{re.escape(key)}: (.*)$', p.stdout, re.M); got = m[0] if m else '(no verdict)'
            if p.returncode: got = 'the judge stopped: ' + p.stderr.strip().split('\n')[-1]
            if not re.match(right, got): bad += 1; print(f'WRONG  {name}\n       {key}: {got[:150]}\n       right: {right}')
    finally: shutil.rmtree(d)
n = sum(len(k[4]) for k in KNOWN); print(f'{n - bad} of {n} right, {len(KNOWN)} entries, {os.path.basename(judge)}')
sys.exit(bad != 0)
