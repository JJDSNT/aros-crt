"""Chooses the scenarios of the meta-qualification by a rule fixed beforehand. usage: python3 -I sample.py ../../qualification/catalogue.tsv
Strata use the columns role and today; the order within a stratum is that of sha256(id + SALT), nobody's choice.
In that order a scenario is taken at once if it brings something new (condition, first tag, class, status, strength);
the remaining places of the stratum are filled in the same order."""
import csv, hashlib, sys
SALT = 'aros-crt meta-qualification 2026-12-25'
QUOTA = [  # name, size, test
    ('known insufficiency', 9, lambda r: r['today'] in ('failed', 'reported') and r['role'] == 'fault'),
    ('predicted insufficiency', 6, lambda r: r['today'] == 'predicted' and r['role'] == 'fault'),
    ('legitimate behaviour', 10, lambda r: r['role'] == 'keep' and r['class'] != 'quality'),
    ('contract open', 4, lambda r: r['role'] in ('decide', 'bound')),
    ('state unknown', 2, lambda r: r['role'] == 'fault' and r['today'] == 'unknown'),
    ('quality', 1, lambda r: r['class'] == 'quality')]
rows = [r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE) if r['class'] not in ('trial', 'withdrawn')]
rows.sort(key=lambda r: hashlib.sha256((r['id'] + SALT).encode()).hexdigest())
seen = set()
def brings(r):
    return {('c', c) for c in r['conditions'].split(',')} | {('t', r['tags'].split(',')[0]), ('k', r['class']), ('s', r['status'] + r['strength'])}
for name, size, test in QUOTA:
    pool = [r for r in rows if test(r)]; got = []
    for new_only in (True, False):
        for r in pool:
            if len(got) < size and r not in got and (not new_only or brings(r) - seen):
                got.append(r); seen |= brings(r)
    for r in sorted(got, key=lambda r: r['id']): print(r['id'], name, sep='\t')
