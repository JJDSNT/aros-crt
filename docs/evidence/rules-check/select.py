"""Chooses the cases of the rules check. usage: python3 -I select.py ../../qualification/catalogue.tsv ../meta-qualification/package/scenarios.tsv
A case is a scenario in one model. Strata and sizes are fixed here; within a stratum the order is that of sha256(case + SALT)."""
import csv, hashlib, sys
SALT = 'aros-crt rules check 2026-12-25'
h = lambda s: hashlib.sha256((s + SALT).encode()).hexdigest()
KNOWN = [  # stratum, size, candidates: every case of comparison.tsv that belongs to the rule; K5: same verdict by both evaluators and the place in the source confirmed
    ('K1 unused mechanism', 1, 'QA-001:A QA-003:A QA-010:A'), ('K1 unused mechanism, B', 1, 'QA-087:B'),
    ('K2 violation and extent', 2, 'QA-019:B QA-028:A QA-037:A QA-060:A QA-086:A QA-086:B'),
    ('K3 scope', 1, 'QA-044:A QA-047:A QA-051:A QA-051:B QA-055:B'), ('K4 condition', 1, 'QA-014:B QA-079:A QA-079:B HO-1:A'),
    ('K5 reference', 2, 'QA-006:A QA-006:B QA-019:A QA-025:B QA-043:A QA-043:B')]
read = lambda p: list(csv.DictReader(open(p), delimiter='\t', quoting=csv.QUOTE_NONE))
used = {r['id'] for r in read(sys.argv[2])}
for name, size, c in KNOWN:
    for x in sorted(c.split(), key=h)[:size]: print(x, name, sep='\t')
new = [r['id'] for r in read(sys.argv[1]) if r['id'] not in used and r['status'] == 'grounded' and r['role'] in ('fault', 'keep')]
print('QA-008:A', 'N1 new, unused mechanism, tried by experiment', sep='\t')
for x in ('NW-1:own', 'NW-2:own'): print(x, 'N1 new, corrected afterwards by its maintainers', sep='\t')
print(sorted(['QA-088:B', 'QA-090:A', 'QA-102:B'], key=h)[0], 'N2 new, source alone hardly suffices', sep='\t')
new = [x for x in sorted(new, key=h) if x not in ('QA-008', 'QA-088', 'QA-090', 'QA-102')]
for x, m in zip(new, 'BAB'): print(x + ':' + m, 'N3 new, drawn', sep='\t')
print('pair', 'P one new pair of revisions, for R5', sep='\t')
