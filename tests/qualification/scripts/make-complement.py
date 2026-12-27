#!/usr/bin/env python3
"""Writes the steps and cases of the complementary round
(docs/complementary-test-set.md) to ../cases-complement.tsv. MIT licence."""
import os
os.chdir(os.path.dirname(os.path.abspath(__file__)))
LIB = 'freetype2.library'; O = 'SYS:out/'; rows = []
def row(test, name, role, entry, cmd): rows.append('\t'.join([test, name, role, entry, ' | '.join(['Wait 8'] + cmd)]))
def step(base, lines, first=()):
    lines = list(first) + lines
    assert all(len(l) < 158 for l in lines) and len(lines) <= 40    # the driver's limits
    open(base + '.step', 'w').write('\n'.join(lines) + '\n')
def case(test, name, role, entry, main, *others):
    """main: steps of the first process; others: steps of further ones"""
    base = f'{test.lower()}-{name}'; step(base, main); cmd = []
    for i, o in enumerate(others, 2):
        step(f'{base}-{i}', o, [f'log driver{i}']); cmd.append(f'Run qdriver C:{base}-{i}.step')
    row(test, name, role, entry, cmd + [f'qdriver C:{base}.step'])
ROLE = {'real': 'subject', 'pass': 'must pass', 'wrong': 'wrong case'}
def name(kind, c): return c if kind == 'real' else f'{kind}_{c}'
rows += ['S0\tempty\tself-check\t-\tWait 8 | Echo ready', 'S0\talone\tself-check\t-\tWait 8 | qdriver C:s0-alone.step']
A, B = f'{O}a.txt', f'{O}b.txt'
for k in ROLE:
    for c, prog in (('o', 't20'), ('r', 't20r')):
        if c == 'r' and k == 'wrong': continue      # the controls are those of o
        case('T20', 'r0' if (k, c) == ('pass', 'r') else name(k, c), 'subject' if c == 'r' else ROLE[k], 'QA-026 QA-028 QA-029 QA-030 QA-031 QA-041', [f'shut {A} {prog} {k}'])
    for form in ('one', 'each'):
        way = {'real': 'thread=lib-say', 'pass': 'lib-say=L', 'wrong': 'say=l'}[k]
        case('T20', name(k, 'l_' + form), ROLE[k], 'QA-043', [f'shut {A} quset tag=B lib=q{form}.library file={O}mine.txt say=P1 {way} say=P2'])
    for c in 'pqfktr':
        if c == 'r' and k != 'real': continue       # its controls are those of q
        case('T21', name(k, c), ROLE[k], 'QA-037', [f"shut {A} {'t21r q' if c == 'r' else 't21 ' + c} {k} {300 if c == 'r' else 5000}"])
    for c in 'ab': case('T22', name(k, c), ROLE[k], 'QA-038' if c == 'a' else 'QA-087 QA-060', [f'shut {A} t22 {c} {k}'])
case('T22', 'c', 'subject', 'QA-087', [f'shut {A} slotprobe cross qeach.library 1'])
case('T22', 'pass_c', 'must pass', 'QA-087', [f'shut {A} slotprobe cross qeach.library 1 clean'])
case('T22', 'wrong_c', 'wrong case', 'QA-087', [f'shut {A} slotprobe victim qeach.library new'])
side = lambda how: [[f'shut {O}{i}.txt t23 {i} 3 {how}'] for i in (1, 2, 3)]
s = side('side')       # the first driver ends last
case('T23', 'p', 'subject', 'QA-074 QA-102', s[0] + ['await d2', 'await d3', 'wait 25'], s[1] + ['signal d2'], s[2] + ['signal d3'])
case('T23', 'n', 'subject', 'QA-074 QA-102', [f'shut {O}1.txt t23 1 3 nested'])
case('T23', 'pass', 'must pass', 'QA-074 QA-102', [f'shut {O}1.txt t23 1 1 alone'])
case('T23', 'wrong', 'wrong case', 'QA-074 QA-102', [f'shut {O}1.txt t23 1 1 wrong'])
for form in ('one', 'each'):
    q = lambda t, *w: f'shut {O}{t}.txt quse tag={t.upper()} lib=q{form}.library file={O}{t}-file.txt ' + ' '.join(w)
    case('T23', 'c_' + form, 'subject', 'QA-043 QA-045', [q('a', 'umask=021 lib-say=A1 signal=1 await=2 say=a1 lib-say=A2 fail signal=3 await=4 mask'), 'await d2', 'wait 25'],
         [q('b', 'umask=042 await=1 lib-say=B1 signal=2 await=3 say=b1 lib-say=B2 fail signal=4 mask'), 'signal d2'])
    case('T23', 'passc_' + form, 'must pass', 'QA-043 QA-045', [q('a', 'umask=021 lib-say=A1 say=a1 lib-say=A2 fail mask')])
    case('T23', 'wrongc_' + form, 'wrong case', 'QA-043 QA-045', [q('a', f'umask=021 lib-say=A1 say=a1 file={O}other.txt lib-say=A2 failquiet umask=0 mask')])
open('t24-a.shell', 'w').write('t24d begin\nt24 other\n'); open('t24-pass.shell', 'w').write('t24 begin\n')
open('t24-wrong.shell', 'w').write('t24 never\n')
row('T24', 'a', 'subject', 'QA-069', ['Run Execute C:t24-a.shell', 't24 watch'])
row('T24', 'pass_a', 'must pass', 'QA-069', ['Run Execute C:t24-pass.shell', 'Wait 2', 't24 other', 't24 watch'])
row('T24', 'wrong_a', 'wrong case', 'QA-069', ['Run Execute C:t24-wrong.shell', 'Wait 2', 't24 otherwrong', 't24 watch'])
for k, a, b in (('b', 'spawn', 'next'), ('pass_b', 'quiet', 'next'), ('wrong_b', 'quiet', 'nextwrong')):
    case('T24', k, {'b': 'reported', 'p': 'must pass', 'w': 'wrong case'}[k[0]], 'QA-014', [f'shut {A} t24 {a}', f'shut {B} t24 {b}', 'wait 50'])
for c in 'eus': case('T25', c, 'subject', 'QA-009' if c == 'u' else 'QA-008', [f'shut {A} t25 set {c}', f'shut {B} t25 report', 'dir after'])
case('T25', 'pass', 'must pass', 'QA-008 QA-009', [f'shut {B} t25 report'])
case('T25', 'wrong', 'wrong case', 'QA-008 QA-009', [f'shut {B} t25 wrong'])
for k, v in (('l', LIB), ('pass_l', 'none')):
    case('T25', k, 'subject' if k == 'l' else 'must pass', 'QA-004 QA-005 QA-006', ['dir before', f'shut {A} t25 leave {v}', 'dir after', f'loaded {LIB} after-A', 'signal gone', 'await looked', 'wait 25'],
         ['await gone', f'shut {B} t25 look', 'signal looked'])
case('T25', 'wrong_l', 'wrong case', 'QA-004 QA-005 QA-006', ['dir before', f'shut {A} t25 leave still', 'dir after'], ['await gone', f'shut {B} t25 look', 'signal looked'])
for k in ROLE: case('T26', name(k, 'a'), ROLE[k], 'QA-011', [f'shut {A} t26 use {LIB}', f'shut {B} t26 {k} {LIB}'])
for k, mid in (('d', f'unload {LIB}'), ('pass_d', 'wait 5'), ('wrong_d', 'cd T:')):
    case('T26', k, 'reported' if k == 'd' else ROLE[k[:-2]], 'QA-013', [f'shut {A} t26 use {LIB}', f'loaded {LIB} before', 'signal used', 'await done', 'wait 25'],
         ['await used', 'cd S:', 'dir before', 'outp before', mid, f'loaded {LIB} after', 'dir after', 'outp after', 'signal done'])
for form in ('one', 'each'):
    lib = f'q{form}.library'; fill = [f'shut {O}{i}.txt qprog tag=F{i} leave=200' for i in range(3)]
    client = lambda t, w: f'shut {O}{t}.txt quse tag={t.upper()} lib={lib} {w}'
    case('T27', 'm_' + form, 'reported', 'QA-053', [client('a', 'keep=mine'), f'loaded {lib} after-A'] + fill + [client('b', 'kept')])
    case('T27', 'pass_m_' + form, 'must pass', 'QA-053', [client('b', 'keep=mine kept')])
    case('T27', 'wrong_m_' + form, 'wrong case', 'QA-053', [client('b', 'keep=mine keepnot kept')])
    for c in 'xq':
        for k in ROLE: case('T27', name(k, f'{c}_{form}'), 'reported' if k == 'real' else ROLE[k], 'QA-101', [f'shut {A} t27 {c} {k} {lib}'])
row('P1', 'a', 'subject', 'QA-100', ['p1'])
open('../cases-complement.tsv', 'w').write('test\tcase\trole\tentry\tcommands\n' + '\n'.join(rows) + '\n')
