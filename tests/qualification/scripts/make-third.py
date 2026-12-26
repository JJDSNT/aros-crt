#!/usr/bin/env python3
"""Writes the steps and cases of the third test set (docs/third-test-set.md) to
../cases-third.tsv. MIT licence. Run here."""
import os
os.chdir(os.path.dirname(os.path.abspath(__file__)))
F = 'freetype2.library'; O = 'SYS:out/'; rows = []
def case(test, name, role, entry, main, second=None):
    assert all(len(l) < 158 for l in main), max(main, key=len)     # the driver's limit
    base = f'{test.lower()}-{name}'
    open(base + '.step', 'w').write('\n'.join(main) + '\n'); cmd = ['Wait 8']
    if second:
        open(base + '-2.step', 'w').write('\n'.join(['log second'] + second) + '\n'); cmd.append(f'Run qdriver C:{base}-2.step')
    rows.append('\t'.join([test, name, role, entry, ' | '.join(cmd + [f'qdriver C:{base}.step'])]))
ROLE = {'real': 'subject', 'wrong': 'wrong case', 'pass': 'must pass'}
def name(kind, c): return c if kind == 'real' else f'{kind}_{c}'
for kind in ROLE:
    case('T10', name(kind, 'a'), ROLE[kind], 'QA-010', [f'shut {O}a.txt t10 {kind}'])
nest = f'nest=C:qprog+tag=N+use={F}'
def b(middle): return [f'shut {O}a.txt quse tag=B file={O}mine.txt say=P1 {middle} say=P2', f'loaded {F} after-A']
case('T10', 'b', 'subject', 'QA-010 QA-043', b(f'{nest} lib=qeach.library lib-say=L'))
case('T10', 'pass_b', 'must pass', 'QA-010 QA-043', b('lib=qeach.library lib-say=L'))
case('T10', 'wrong_b', 'wrong case', 'QA-010 QA-043', b(f'{nest} lib=qeach.library own={O}l ownwrite=L'))
for c in 'ab':
    for kind in ROLE: case('T09', name(kind, c), ROLE[kind], 'QA-019 QA-020', [f'shut {O}a.txt t09 {kind} {c}'])
for kind in ROLE: case('T09', name(kind, 'c'), ROLE[kind], 'QA-019', [f'shut {O}a.txt t09 {kind} c'])
for c in 'de':
  for kind in ROLE:
    case('T09', name(kind, c), ROLE[kind], 'QA-019', [f'shut {O}a.txt t09 {kind} {c}'], ['await go', 'wait 750', 'signal late', f'unload {F}'])
open('../cases-third.tsv', 'w').write('test\tcase\trole\tentry\tcommands\nS0\tempty\tself-check\t-\tWait 8 | Echo ready\nS0\talone\tself-check\t-\tWait 8 | qdriver C:s0-alone.step\n' + '\n'.join(rows) + '\n')
