#!/usr/bin/env python3
"""Writes the steps and cases of the fourth test set (docs/fourth-test-set.md)
to ../cases-fourth.tsv. MIT licence. usage: make-fourth.py ROUNDS_OF_T06"""
import os, sys
os.chdir(os.path.dirname(os.path.abspath(__file__))); ROUNDS = int(sys.argv[1])
F = 'freetype2.library'; O = 'SYS:out/'; rows = []
def case(test, name, role, entry, main, second=None):
    assert all(len(l) < 158 for l in main + (second or [])) # the driver's limit
    base = f'{test.lower()}-{name}'; cmd = ['Wait 8']
    open(base + '.step', 'w').write('\n'.join(main) + '\n')
    if second:
        open(base + '-2.step', 'w').write('\n'.join(['log second'] + second) + '\n'); cmd.append(f'Run qdriver C:{base}-2.step')
    rows.append('\t'.join([test, name, role, entry, ' | '.join(cmd + [f'qdriver C:{base}.step'])]))
ROLE = {'real': 'subject', 'pass': 'must pass', 'wrong': 'wrong case'}
def name(kind, c): return c if kind == 'real' else f'{kind}_{c}'
rows += ['S0\tempty\tself-check\t-\tWait 8 | Echo ready', 'S0\talone\tself-check\t-\tWait 8 | qdriver C:s0-alone.step']
for c in 'abc':
    for k in ROLE:
        case('T05', name(k, c), ROLE[k], 'QA-036', ['await ready', 'wait 500', f'shut {O}w.txt t05 watch'], [f'shut {O}a.txt t05 {k} {c}', 'signal ended'])
for c in 'ab':
    for k in ROLE: case('T06', name(k, c), ROLE[k], 'QA-081', [f'shut {O}a.txt t06 {k} {c} {ROUNDS}'])
    case('T06', f'lose_{c}', 'wrong case', 'QA-081', [f'shut {O}a.txt t06 lose {c} {ROUNDS}'])
    open(f'diag-t06-alone_{c}.step', 'w').write(f'shut {O}a.txt t06 real {c} {ROUNDS} alone\n')      # the form of suite 1
# T13 and T17: B is the program that is looked at; A holds L in another process.
def both(test, name_, role, entry, lib, step, other):
    run = f'shut {O}b.txt quset tag=B lib={lib}.library {step}'
    if other: case(test, name_, role, entry, [f'shut {O}a.txt quset tag=A lib={lib}.library signal=go await=over'], ['await go', run, 'signal over'])
    else: case(test, name_, role, entry, ['mem before', run, 'mem after', f'unload {lib}.library', 'mem unloaded'])
for form in ('one', 'each'):
    lib = 'q' + form
    both('T13', f'a_{form}', 'reported', 'QA-044', lib, 'swap=1000', False)
    both('T13', f'b_{form}', 'reported', 'QA-044', lib, 'swap=1000', True)
    both('T13', f'w_{form}', 'reported', 'QA-044', lib, 'thread=swap=1000', False)
    both('T13', f'pass_{form}', 'must pass', 'QA-044', lib, 'swapown=1000', False)
    both('T13', f'wrong_{form}', 'wrong case', 'QA-044', lib, 'swaplose=1000', False)
    both('T17', f'w_{form}', 'subject', 'QA-045 QA-025', lib, 'thread=fail', False)
    both('T17', f'x_{form}', 'subject', 'QA-045 QA-025', lib, 'thread=fail', True)
    both('T17', f'passw_{form}', 'must pass', 'QA-045 QA-025', lib, 'thread=failown', False)
    both('T17', f'wrongw_{form}', 'wrong case', 'QA-045 QA-025', lib, 'thread=failquiet', False)
case('T19', 'a', 'subject', 'QA-003', [f'shut {O}a.txt t19 set', f'loaded {F} after-A', f'shut {O}b.txt t19 report'])
case('T19', 'n', 'subject', 'QA-003', [f'shut {O}a.txt t19 nest', f'loaded {F} after-A'])
case('T19', 'pass', 'must pass', 'QA-003', [f'shut {O}b.txt t19 report'])
case('T19', 'wrong', 'wrong case', 'QA-003', [f'shut {O}b.txt t19 wrong', f'loaded {F} after-A'])
open('../cases-fourth.tsv', 'w').write('test\tcase\trole\tentry\tcommands\n' + '\n'.join(rows) + '\n')
