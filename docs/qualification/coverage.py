#!/usr/bin/env python3
"""coverage.tsv -> coverage.md: what is covered, by architectural responsibility.
MIT licence. Run here after editing coverage.tsv."""
import collections, csv, re
cat = {r['id']: r for r in csv.DictReader(open('catalogue.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
rows = list(csv.DictReader(open('coverage.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
ids = [r['id'] for r in rows]
assert sorted(ids) == sorted(cat) and len(set(ids)) == len(ids), set(cat) ^ set(ids)
AREA = [l.rstrip('\n').split('\t') for l in open('responsibilities.tsv')]
COV = {'T': 'test', 'P': 'part', 'E': 'evidence', 'N': 'none', 'O': 'open'}
GAP = {'-': '', 'C': 'before', 'D': 'during', 'A': 'before acceptance', 'W': 'decision', 'I': 'independent'}
for r in rows:
    assert r['coverage'] in COV and r['gap'] in GAP and r['area'] in {a[0] for a in AREA}, r
    c = cat[r['id']]['class']
    assert r['coverage'] != 'O' or c in ('unresolved', 'trial', 'quality', 'withdrawn', 'proposed', 'preserve'), r
o = ['# Coverage by architectural responsibility', '',
     '**Generated** by `coverage.py` from `coverage.tsv` and `responsibilities.tsv`; edit those. Reading and conclusions: [coverage review](../coverage-review.md).', '',
     '| Coverage | Meaning |', '| --- | --- |',
     '| **test** | an executable test with both controls judges what the scenario asks, on the present base. *Not:* that it passes |',
     '| **part** | such a test judges a part; the rest is named |',
     '| **evidence** | reproducible evidence exists (our experiments, upstream tests that we ran), but it looks inside, is from an older base, or has no wrong case |',
     '| **none** | nothing that was run; at most a prediction from the source |',
     '| **open** | no judgement is possible or owed: open, trial, quality, withdrawn |', '',
     '| Gap | When it has to be closed |', '| --- | --- |',
     '| **before** | without it a comparison of alternatives would be blind at a point where they differ, or where a correction is known to move a defect |',
     '| **during** | each candidate needs it, but it does not help to choose between lines |',
     '| **before acceptance** | belongs to the qualification of a finished solution |',
     '| **independent** | the fault or gap can be treated under any architecture |',
     '| **decision** | waits for a decision on the contract, not for a test |', '',
     '## Overview', '', '| Responsibility | Scenarios | mandatory | test | part | evidence | none | open | gaps to close *before* |', '| --- | --- | --- | --- | --- | --- | --- | --- | --- |']
tot = collections.Counter(); mt = collections.Counter()
def anchor(a, title): return re.sub(r'[^\w -]', '', f'{a}. {title}'.lower()).replace(' ', '-')
def man(r): return cat[r['id']]['class'] in ('mandatory', 'conditional')
for a, title, *_ in AREA:
    x = [r for r in rows if r['area'] == a]; n = collections.Counter(r['coverage'] for r in x); tot.update(n); mt.update(r['coverage'] for r in x if man(r))
    o.append(f"| [**{a}** {title}](#{anchor(a, title)}) | {len(x)} | {sum(map(man, x))} | " + ' | '.join(str(n[c] or '') for c in COV) + ' | ' + ', '.join(r['id'][3:] for r in x if r['gap'] == 'C') + ' |')
o.append(f"| **All** | {len(rows)} | {sum(map(man, rows))} | " + ' | '.join(str(tot[c]) for c in COV) + f" | {sum(r['gap'] == 'C' for r in rows)} |")
o.append(f"| *mandatory or conditional only* | | {sum(map(man, rows))} | " + ' | '.join(str(mt[c]) for c in COV) + f" | {sum(r['gap'] == 'C' and man(r) for r in rows)} |")
for a, title, asks in AREA:
    o += ['', f'## {a}. {title}', '', asks, '', '| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |', '| --- | --- | --- | --- | --- | --- |']
    for r in rows:
        if r['area'] == a: o.append(f"| [{r['id']}](catalogue.md#{r['id'].lower()}) {cat[r['id']]['title']} | {cat[r['id']]['class']} | {COV[r['coverage']]} | {r['by']} | {GAP[r['gap']]} | {r['note']} |")
open('coverage.md', 'w').write('\n'.join(o) + '\n')
print(dict(tot), 'mandatory', dict(mt), 'before', [r['id'] for r in rows if r['gap'] == 'C'])
