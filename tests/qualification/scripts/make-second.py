#!/usr/bin/env python3
"""Writes the steps and cases of the second test set, and to ../cases-dw2.tsv
those of the two adapted forms of L that exist only in the line dw2. MIT licence. Run here;
it replaces its own files in scripts/ and its rows in ../cases.tsv."""
import os
os.chdir(os.path.dirname(os.path.abspath(__file__)))
F = 'freetype2.library'; O = 'SYS:out/'; rows = []
def case(test, name, role, entry, main, second=None):
    base = f'{test.lower()}-{name}'
    open(base + '.step', 'w').write('\n'.join(main) + '\n')
    cmd = ['Wait 8']
    if second:
        open(base + '-2.step', 'w').write('\n'.join(['log second'] + second) + '\n'); cmd.append(f'Run qdriver C:{base}-2.step')
    rows.append('\t'.join([test, name, role, entry, ' | '.join(cmd + [f'qdriver C:{base}.step'])]))

# T01c
A, B = 'qprog tag=A line=from-A', 'qprog tag=B line=from-B'
def t01c(a, b): return [f'shut {O}a.txt {a}'] + ([f'loaded {F} after-A'] if 'use=' in a else []) + [f'pending {O}other', b]
case('T01c', 'a', 'subject', 'QA-001', t01c(f'{A} use={F}', f'shut {O}b.txt {B}'))
case('T01c', 'pass', 'must pass', 'QA-001', t01c(A, f'shut {O}b.txt {B}'))
case('T01c', 'wrong', 'wrong case', 'QA-001', t01c(A, f'third {B}'))

# How A and B meet. a: A alone. b: A runs, B in another process. e: A has ended, other process. d: A has ended, same process.
def meet(how, lib, a, b, bfile='b.txt', prog='quse'):
    A = f'shut {O}a.txt {prog} tag=A {a}'; B = f'shut {O}{bfile} {prog} tag=B {b}'; l = [f'loaded {lib} after-A']
    if how == 'b': return [A + ' signal=go await=over'], ['await go', B, 'signal over']
    if how == 'e': return [A] + l + ['signal go', 'await over'], ['await go', B, 'signal over']
    if how == 'd': return [A] + l + [B], None

P = 'say=P1 lib-say=L say=P2'
def library(f, lib, prog='quse'):
    for kind, op, wr in (('n', 'own', 'ownwrite'), ('s', 'stream', 'ownprint')):
        for name, how in (('a', 'b'), ('b', 'e'), ('c', 'd')):
            case('T07', f'{name}{kind}_{f}', 'subject', 'QA-105 QA-054' if name == 'a' else 'QA-054',
                 *meet(how, lib, f'lib={lib} {op}={O}log.txt {wr}=A1', f'lib={lib} file={O}mine.txt atown {wr}=L say=B1', prog=prog))
    case('T07', f'pass_{f}', 'must pass', 'QA-105', [f'shut {O}b.txt {prog} tag=B lib={lib} own={O}log.txt ownwrite=A1 file={O}mine.txt ownwrite=L say=B1'])
    # since suite 2.2: controls for the stream too, and a wrong case for each form
    case('T07', f'passs_{f}', 'must pass', 'QA-105', [f'shut {O}b.txt {prog} tag=B lib={lib} stream={O}log.txt ownprint=A1 file={O}mine.txt ownprint=L say=B1'])
    for kind, op, wr in (('', 'own', 'ownwrite'), ('s', 'stream', 'ownprint')):
        if kind or f != 'one': case('T07', f'wrong{kind}_{f}', 'wrong case', 'QA-105', [f'shut {O}b.txt {prog} tag=B lib={lib} {op}={O}log.txt {wr}=A1 file={O}mine.txt say=L say=B1'])
    case('T08', f'a_{f}', 'subject', 'QA-043', [f'shut {O}a.txt {prog} tag=B lib={lib} file={O}mine.txt {P}'])
    case('T08', f'b_{f}', 'subject', 'QA-043', *meet('b', lib, f'lib={lib}', f'lib={lib} file={O}mine.txt {P}', prog=prog))
    case('T08', f'c_{f}', 'subject', 'QA-043', *meet('b', lib, f'lib={lib}', f'lib={lib} out {P}', 'mine.txt', prog))
    case('T08', f'd_{f}', 'subject', 'QA-043', *meet('d', lib, f'lib={lib}', f'lib={lib} file={O}mine.txt {P}', prog=prog))
    case('T17', f'a_{f}', 'subject', 'QA-045', [f'shut {O}a.txt {prog} tag=B lib={lib} fail'])
    case('T17', f'b_{f}', 'subject', 'QA-045', *meet('b', lib, f'lib={lib}', f'lib={lib} fail', prog=prog))
    case('T17', f'd_{f}', 'subject', 'QA-045', *meet('d', lib, f'lib={lib}', f'lib={lib} fail', prog=prog))
    case('T17', f'wrong_{f}', 'wrong case', 'QA-045', [f'shut {O}a.txt {prog} tag=B lib={lib} failquiet'])
library('one', 'qone.library'); library('each', 'qeach.library')
case('T07', 'wrong', 'wrong case', 'QA-105', [f'shut {O}b.txt quse tag=B lib=qone.library own={O}log.txt ownwrite=A1 file={O}mine.txt say=L say=B1'])
z = 'z1.library'
case('T08', 'a_z1', 'subject', 'QA-043', [f'shut {O}a.txt qz tag=B file={O}mine.txt {P}'])
case('T08', 'b_z1', 'subject', 'QA-043', *meet('b', z, f'file={O}azfile.txt lib-say=A', f'file={O}mine.txt {P}', prog='qz'))
case('T08', 'c_z1', 'subject', 'QA-043', *meet('b', z, f'file={O}azfile.txt lib-say=A', f'out {P}', 'mine.txt', prog='qz'))
case('T08', 'd_z1', 'subject', 'QA-043', *meet('d', z, f'file={O}azfile.txt lib-say=A', f'file={O}mine.txt {P}', prog='qz'))
case('T08', 'pass', 'must pass', 'QA-043', [f'shut {O}a.txt quse tag=B lib=qone.library file={O}mine.txt say=P1 say=L say=P2'])
case('T08', 'wrong', 'wrong case', 'QA-043', [f'shut {O}a.txt quse tag=B lib=qone.library own={O}log.txt file={O}mine.txt say=P1 ownwrite=L say=P2'])

# T18
open('t18-unload.step', 'w').write(f'log unload\nunload {F}\n')
def t18(use, b): return ([f'openclose {F}', f'loaded {F} before'] if use else []) + [f'shut {O}f.txt qdriver C:t18-unload.step', f'loaded {F} after-unload', 'own 8192', f'shut {O}b.txt qprog tag=B fail{b}', 'check']
case('T18', 'a', 'subject', 'QA-106', t18(True, '')); case('T18', 'pass', 'must pass', 'QA-106', t18(False, '')); case('T18', 'wrong', 'wrong case', 'QA-106', t18(False, ' poke=@own'))

mine = {r.split('\t')[0] for r in rows}
old = [l for l in open('../cases.tsv').read().rstrip('\n').split('\n') if l.split('\t')[0] not in mine]
open('../cases.tsv', 'w').write('\n'.join(old + rows) + '\n')

# dw2 only. share: L takes over the state of a client that allows it. half: the
# same L with an ordinary client.
rows = []
library('share', 'qshare.library', 'qallow')
H = f'shut {O}a.txt quse tag=B lib=qshare.library'
case('T08', 'a_half', 'subject', 'QA-043', [f'{H} file={O}mine.txt {P}'])
case('T17', 'a_half', 'subject', 'QA-045', [f'{H} fail'])
case('T17', 'wrong_half', 'wrong case', 'QA-045', [f'{H} failquiet'])
open('../cases-dw2.tsv', 'w').write('test\tcase\trole\tentry\tcommands\n' + '\n'.join(rows) + '\n')
