#!/usr/bin/env python3
"""Verdicts from the files of a campaign. MIT licence.

usage: judge.py CAMPAIGN_DIR [--runs]
CAMPAIGN_DIR/<system>/<test>-<case>-<n>/ as run.sh leaves it.
The rules are those of docs/first-test-set.md, fixed before the first run.
Lines "record ..." describe internal circumstances: printed, never judged.

One rule (function) for each test. Subject, "must pass" and "wrong case" go
through the same rule. It returns, for one run, (state, facts):
  ok | differs | invalid (situation did not arise) | broken (crash, limit)
"""
import collections, os, re, statistics, sys

root = sys.argv[1]; show = '--runs' in sys.argv
def text(p):
    try: return open(p, errors='replace').read()
    except OSError: return None
def num(s): return int(s, 16)

class Run:
    def __init__(s, path):
        s.path, s.n = path, int(path.rsplit('-', 1)[1])
        s.out = lambda f: text(f'{path}/upper/out/{f}')
        s.trap = os.path.exists(f'{path}/trap')
        s.done = bool(s.out('done.log')) and not s.trap
        s.log = s.out('driver.log') or ''; s.prog = s.out('prog.log') or ''
        s.ended = s.done and ('driver ends' in s.log or not s.log) and 'error' not in s.log
        m = re.findall(r'^record handle used again (\w+)', s.log, re.M); s.record = f'handle used again: {num(m[0])}' if m else ''
        t = re.findall(r'^record \w+ (task \w+ stack \w+)', s.prog, re.M)
        if len(t) > 1: s.record = 'same task and stack: ' + ('yes' if len(set(t)) == 1 else 'no')
    def fact(s, key):
        m = re.findall(rf'^{re.escape(key)} ([0-9A-Fa-f]+)', s.log, re.M); return num(m[-1]) if m else None

def used(r, case, *more):
    """The library was used by A and stayed, where the case has one."""
    if case not in ('a', 'b', 'nothing'): return True
    return r.fact('loaded after-A') == 1 and re.search(r'^used \w+ 0*1$', r.prog, re.M) is not None

def t01(r, case, ref):
    if not r.ended: return 'broken', 'begun: ' + ' '.join(re.findall(r'^begin (\w+)', r.prog, re.M)) + '; ended: ' + ' '.join(re.findall(r'^end (\w+)', r.prog, re.M))
    a, b = r.out('a.txt'), r.out('b.txt')
    if not used(r, case): return 'invalid', 'library not used or gone'
    return ('ok' if (a, b) == ('from-A\n', 'from-B\n') else 'differs'), f'file 1 {a!r}, file 2 {b!r}'

def rights(r):
    m = re.search(r'^created B ok 0*1 umask (\w+)', r.prog, re.M)
    p = re.search(r'^prot new size \w+ bits (\w+)', r.log, re.M)
    return (num(m[1]), num(p[1])) if m and p else None
def t02(r, case, ref):
    if not r.ended or not rights(r): return 'broken', ''
    if not used(r, case): return 'invalid', 'library not used or gone'
    alone = {rights(x) for x in ref['alone'] if x.ended}
    if len(alone) != 1 or None in alone: return 'broken', 'B alone gives no single value'
    u, p = rights(r)
    return ('ok' if {(u, p)} == alone else 'differs'), f'umask {u:03o}, bits {p:x}'

def memory(r):
    m = {k: num(v) for k, v in re.findall(r'^mem (\w+) (\w+)', r.log, re.M)}
    return m if len(m) == 14 else None
def growth(m): return [m[str(i)] - m[str(i + 1)] for i in range(1, 12)]
def first(m): return m['start'] - m['1']
def valid03(r, case):
    if case in ('a', 'nothing', 'wrong') and (r.fact('loaded after-first') != 1): return False
    return case == 'nothing' or len(re.findall(r'^left P\d+ 0*1$', r.prog, re.M)) == 12
def margin(ref):
    steps = [abs(x) for c in ('pass', 'nothing') for r in ref[c] if memory(r) for x in growth(memory(r))]
    return max(steps, default=0)
def t03a(r, case, ref):
    if not r.ended or not memory(r): return 'broken', ''
    if not valid03(r, case): return 'invalid', ''
    g = growth(memory(r)); lost = sum(g)
    clean = all(sum(growth(memory(x))) <= 0 for x in ref['pass'] if memory(x))
    repeats = sum(x > 0 for x in g) >= 6 and clean
    return ('differs' if lost > margin(ref) or repeats else 'ok'), f'{lost / 11:.0f} bytes for each program (margin of the measurement {margin(ref)})'
def t03b(r, case, ref):
    if not r.ended or not memory(r): return 'broken', ''
    if not valid03(r, case): return 'invalid', ''
    system = [first(memory(x)) for x in ref['nothing' if case in ('a', 'wrong') else 'pass'] if memory(x)]
    if not system: return 'broken', 'no reference'
    # In "must pass" no library is loaded: nothing may stay.
    base = statistics.median(system) if case in ('a', 'wrong') else 0
    kept = first(memory(r)) - base; m = memory(r)
    spread = max(margin(ref), max(system) - min(system))
    return ('differs' if kept > spread else 'ok'), f"{kept:.0f} bytes of the first program stay (library's own: {base:.0f}; margin {spread}); missing after the unloading {m['start'] - m['unloaded']}"

def t04(r, case, ref):
    b, a = r.fact('psize before'), r.fact('psize after')
    if not r.ended or a is None: return 'broken', ''
    if b != 0 or not used(r, case) or (case == 'a' and r.fact('loaded after-unload') != 0): return 'invalid', f'before {b}'
    return ('ok' if a == 0 else 'differs'), f'{a} bytes reached the disk without their owner' if case != 'wrong' else f'{a} bytes on the disk'

def t11(r, case, ref):
    o = r.out('2.txt') or ''
    t = [[num(x) for x in m] for m in re.findall(r'^thread \w+ alone (\w+) overlapped (\w+) differs (\w+)', o, re.M)]
    if not r.done or len(t) != 4: return 'broken', ''
    if any(x[1] < 50 for x in t) or any(x[0] == 0 for x in t) or len({x[0] for x in t}) < 4: return 'invalid', str(t)
    return ('ok' if not sum(x[2] for x in t) else 'differs'), f'{sum(x[2] for x in t)} of 400 values wrong; each thread overlapped in at least {min(x[1] for x in t)} of 100'

def t12(r, case, ref):
    o = [r.out(f'{i}.txt') or '' for i in (2, 4, 5)]
    if not r.done: return 'broken', ''
    if 'variable none' not in o[0] or 'System:S\n' in o[0]: return 'invalid', o[0]
    ok = 'directory System:S\n' in o[1] and 'variable stays\n' in o[1] and o[2].strip() == 'System:S'
    return ('ok' if ok else 'differs'), 'next command: ' + '; '.join(o[1].split('\n')[:2]) + f'; Shell: {o[2].strip()}'

def t14(r, case, ref):
    o = r.out('2.txt') or ''; a, b = r.out('first.txt'), r.out('second.txt')
    m = re.search(r'^child (\w+) ended (\w+) code (\w+)', o, re.M)
    if not r.done or not m or 'closed' not in o: return 'broken', ''
    if 'opened 0000000000000001' not in o or num(m[1]) != 1: return 'invalid', o
    code = num(m[3]) & 0xffffffff
    return ('ok' if num(m[2]) and code == 7 and (a, b) == ('for the first\n', 'for the second\n') else 'differs'), f'code {code}, file 1 {a!r}, file 2 {b!r}'

def joined(r, name):
    d = f'{r.path}/upper/out'
    return ''.join(text(f'{d}/{f}') or '' for f in sorted(os.listdir(d)) if f.startswith(name))
def t01c(r, case, ref):
    if not r.ended: return 'broken', 'ended: ' + ' '.join(re.findall(r'^end (\w+)', r.prog, re.M))
    if not used(r, case): return 'invalid', 'library not used or gone'
    a, b, o = r.out('a.txt'), r.out('b.txt') or '', joined(r, 'other')
    return ('ok' if (a, b, o) == ('from-A\n', 'from-B\n', 'bytes') else 'differs'), f'A {a!r}, B {b!r}, third party {o!r}'

# The library set. All programs have to reach their end; a step that fails is a result.
def met(r, case):
    """broken / invalid / None"""
    if not r.ended or 'end B' not in r.prog or 'error' in (r.out('second.log') or ''): return 'broken'
    if any('step ' + x + ' FAILED' in r.prog for x in ('lib', 'signal', 'await', 'own', 'stream', 'file')): return 'invalid'
    return None
def steps(r): return ', '.join(sorted(set(re.findall(r'^(\w+ step \S+ FAILED)', r.prog, re.M))))
def t07(r, case, ref):
    x = met(r, case)
    if x: return x, 'ended: ' + ' '.join(re.findall(r'^end (\w+)', r.prog, re.M)) + ' ' + steps(r)
    if case not in ('wrong',) and not case.startswith('pass'):
        n = re.search(r'^B place (\w+) own (\w+)', r.prog, re.M)
        if not n or n[1] != n[2] or (case[0] != 'a' and r.fact('loaded after-A') != 1 and 'each' not in case): return 'invalid', 'number or library'
    log, mine = r.out('log.txt'), r.out('mine.txt')
    alien = mine != 'B1\n' or 'B1' in (log or ''); goes_on = log == 'A1\nL\n'
    owed = case[0] in 'apw'
    return ('differs' if alien or (owed and not goes_on) else 'ok'), f"isolation {'VIOLATED' if alien else 'kept'}, own file {'goes on' if goes_on else 'DOES NOT GO ON' if owed else 'does not go on (not judged)'}: log {log!r}, B's file {mine!r} {steps(r)}".rstrip()
def t08(r, case, ref):
    x = met(r, case)
    if x: return x, steps(r)
    if case == 'd_one' and r.fact('loaded after-A') != 1: return 'invalid', 'library gone'
    mine, a = r.out('mine.txt'), r.out('a.txt')
    return ('ok' if mine == 'P1\nL\nP2\n' and not a else 'differs'), f"client's file {mine!r}, A's output {a!r} {steps(r)}".rstrip()
def t17(r, case, ref):
    x = met(r, case); m = re.search(r'^B errno (\w+) (\w+)', r.prog, re.M)
    if x or not m: return x or 'broken', steps(r)
    if not num(m[1]): return 'invalid', 'own failure gives no errno'
    return ('ok' if m[1] == m[2] else 'differs'), f'own code {num(m[1])}, from the library {num(m[2])}'
def t18(r, case, ref):
    m = re.search(r'^failed B (\w+) errno (\w+)', r.prog, re.M); c = r.fact('changed')
    if not r.ended or c is None or not m: return 'broken', ''
    if (case == 'a' and r.fact('loaded before') != 1) or r.fact('loaded after-unload') != 0 or r.fact('owns') != 16384 or not num(m[1]): return 'invalid', ''
    x = re.search(r'^record first change: (.*)', r.log, re.M)
    if x: r.record = 'first change at ' + re.sub(r'\b0+(?=\w)', '', x[1])
    return ('ok' if not c and num(m[2]) == 9 else 'differs'), f'{c} bytes of the owner changed; errno read: {num(m[2])}'

# The third set. One run answers for several properties: {property: (state, facts)}
def found(o, pattern, n=1):
    m = re.search(rf'^{pattern}', o, re.M)
    return None if not m else m[1] if n == 1 else m.groups()
def verdict(x, right): return ('broken', 'no report') if x is None else ('ok' if x == right else 'differs', f'{x}')
def whole(r, name): return (r.out(name) or '').replace('\n', ' ').strip()
def t10a(r):
    o = r.out('t10.log') or ''
    if not r.ended or 'A ends' not in o: return None, o
    if num(found(o, r'A ready (\w+)') or '0') != 1 or (r.case != 'pass_a' and ('B ends' not in o or num(found(o, r'library stays (\w+)') or '0') != 1)): return False, o
    x = lambda p: (lambda v: v if v is None else num(v))(found(o, p))
    was, now = found(o, r'A locale (?!after|was)(\S+)'), found(o, r'A locale after (\S+)')
    order = [l for l in o.split('\n') if l in ('exit A', 'exit B', 'A ends', 'B ends')]
    return {'mask': verdict(x(r'A mask (\w+)'), 0o27), 'locale': ('invalid', 'the system has no other locale') if was in (None, 'C') else verdict(now, was),
            'errno': verdict(x(r'A goes on, errno (\w+)'), 77), 'signal': verdict(x(r'A handler own (\w+)'), 1),
            'file': verdict((whole(r, 'file.txt'), whole(r, 'stream.txt')), ('before after',) * 2),
            'exit': verdict(' / '.join(order), 'A ends / exit A' if r.case == 'pass_a' else 'B ends / exit B / A ends / exit A')}, o
def t09ab(r):
    o = r.out('t09.log') or ''; fork = r.case[-1] == 'a'
    if not r.ended or 'new stream' not in o or (fork and 'parent ends' not in o): return None, o
    if num(found(o, r'old files (\w+)') or '0') != 1 or 'FAILED' in o: return False, o
    x = lambda p: (lambda v: v if v is None else num(v))(found(o, p))
    n = [m.start() for m in re.finditer('exit function', o)]; end = o.find('parent ends') if fork else len(o); early = sum(i < end for i in n)
    out = {'mask': verdict(x(r'new mask (\w+)'), 0o27), 'directory': verdict(found(o, r'new directory (\S+)'), 'System:S'),
           'variable': verdict(found(o, r'new variable (\S+)'), 'kept'), 'open': verdict(whole(r, 'kept.txt'), 'old new parent' if fork else 'old new'),
           'closed': verdict(tuple(num(v) for v in found(o, r'new marked (\w+) errno (\w+)', 2)), (0, 9)),
           'ignored': verdict(x(r'new ignored (\w+)'), 1), 'caught': verdict(x(r'new ignored \w+ caught (\w+)'), 0),
           'exit functions': verdict(early, 0), 'flushed data': verdict(whole(r, 'flushed.txt'), 'flushed new'),
           'result': verdict(x(r'old result (\w+)') if fork else r.fact('ran t09 rc'), 7)}
    if fork: out['parent'] = verdict((x(r'parent mask (\w+)'), x(r'parent mask \w+ marked (\w+)'), found(o, r'parent directory (\S+)'), f'exit function {len(n) - early} times'), (0o27, 1, 'System:S', 'exit function 1 times'))
    r.record = f'data that was not written out: file {whole(r, "pending.txt")!r}'
    return out, o
def t09cd(r):
    o = r.out('t09.log') or ''; d = r.case[-1] in 'de'
    x = lambda p: (lambda v: v if v is None else num(v))(found(o, p))
    if not r.ended or 'parent ends' not in o:
        # The watchdog spoke and the end of data had not come: that is a result.
        return ({'end of data': ('differs', 'did not come')}, o) if d and 'end of data' not in o and 'log unload' not in o and os.path.exists(f'{r.path}/upper/out/sig-late') and not r.trap else (None, o)
    if x(r'old pipe (\w+)') != 1 or (x(r'library stays (\w+)') if d else 'idle begins' in o) != 1: return False, o
    if d: return {'end of data': verdict((x(r'end of data (\w+)'), found(o, r'end of data \w+ text (\S+)'), x(r'late (\w+)')), (1, 'line', 0))}, o
    return {'end of data': verdict((x(r'end of data (\w+)'), x(r'idle saw (\w+)')), (1, 1))}, o
THIRD = [('T10', 'a', t10a), ('T09', 'a', t09ab), ('T09', 'b', t09ab), ('T09', 'c', t09cd), ('T09', 'd', t09cd), ('T09', 'e', t09cd)]
def third(runs):
    for test, case, rule in THIRD:
        if not runs[test][case]: continue
        table = collections.defaultdict(lambda: collections.defaultdict(list)); names = []; records = collections.Counter()
        for c in (f'pass_{case}', f'wrong_{case}', case):
            for r in runs[test][c]:
                r.case = c; got, o = rule(r)
                if c == case and r.record: records[r.record] += 1
                if isinstance(got, dict):
                    for k, v in got.items():
                        table[c][k].append(v)
                        if k not in names: names.append(k)
                else: table[c][None].append(('broken' if got is None else 'invalid', o.strip().split('\n')[-1]))
        for k in names:
            row = lambda c: table[c][k] + table[c][None]
            good, wrong = combine(row(f'pass_{case}')), row(f'wrong_{case}'); seen = bool(wrong) and all(s == 'differs' for s, _ in wrong)
            v = combine(row(case)); note = '' if good.startswith('pass') and seen else f"INCONCLUSIVE, controls: must pass {good}, wrong case {'reported' if seen else 'NOT reported'}; "
            print(f"{test} {case}, {k}: {note}{v}\n    " + ' | '.join(f'{n}x {f}' if n > 1 else str(f) for f, n in collections.Counter(f for _, f in row(case)).items()))
        for k, n in records.items(): print(f'    record, not judged: {k} ({n})')

# The fourth set (docs/fourth-test-set.md)
def second(r): return 'driver ends' in (r.out('second.log') or '')
def t05(r):
    o = r.out('t05.log') or ''; f = lambda p: (lambda v: v if v is None else num(v))(found(o, p))
    if not r.ended or f(r'ended (\w+)') is None: return None, o
    if f(r'held (\w+)') != 1 or f(r'held \w+ blocked (\w+)') != 1 or (r.case[0] in 'pw' and f(r'joined (\w+)') != 1): return False, o
    return {'ends': ('ok', 'ended') if f(r'ended (\w+)') else ('differs', 'did not end within 10 s'),
            'file': ('ok', 'deleted') if f(r'deleted (\w+)') else ('differs', f"cannot be deleted, error {f(r'deleted .* ioerr (.*)')}")}, o
def t06(r):
    o = r.out('t06.log') or ''; g = lambda p: num(found(o, p) or '0')
    if not r.ended or 'done' not in o: return None, o
    if g(r'rounds (\w+)') == 0 or g(r'rounds \w+ failed (\w+)') or g(r'rounds .* leftout (\w+)') or not g(r'copier .* marks (\w+)'): return False, o
    m, f, w = g(r'G marks (\w+)'), g(r'F marks (\w+)'), g(r'copier .* marks (\w+)')
    r.record = f"rounds {g(r'rounds (\w+)')}, tries {g(r'copier tries (\w+)')}, copies {g(r'copier .* copies (\w+)')}, marks written {w}, found in F {f}, {g(r'ticks (\w+)') / 50:.0f} s"
    return {'foreign file': ('differs', f'{m} marks in G') if m else ('ok', 'no mark in G')}, o
def t17w(r):
    m = found(r.prog, r'B thread (\w+) (\w+) main (\w+)', 3)
    if not m or not (second(r) or r.ended): return None, r.prog
    if not num(m[0]) or 'step lib FAILED' in r.prog: return False, r.prog
    return {'thread': ('ok' if m[0] == m[1] else 'differs', f'own code {num(m[0])}, from the library {num(m[1])}'), 'main': verdict(num(m[2]), 77)}, r.prog
def t19(r):
    eighth = 12345          # A: srand(12345), then 7 numbers
    for _ in range(8): eighth = (eighth * 1103515245 + 12345) & 0xffffffff
    eighth %= 0x7fffffff
    o = r.out('t19.log') or ''; case = r.case
    if not r.ended or 'B ends' not in o: return None, o
    if case != 'pass' and (r.fact('loaded after-A') != 1 or 'library 0000000000000001' not in o or 'locale 0000000000000001' not in o): return False, o
    e, d, n = (num(v) for v in found(o, r'B errno (\w+) default (\w+) random (\w+)', 3))
    out = {'errno': verdict(e, 0), 'locale': verdict(found(o, r'B locale (\S+)'), 'C'), 'signal': ('ok', 'default') if d else ('differs', 'not default'), 'random': ('differs', "goes on with A's sequence") if n == eighth else ('ok', "not A's sequence")}
    if case != 'n':
        before = o[:o.index('B errno')].count('exit A'); after = o.count('exit A') - before
        out['exit'] = verdict((before, after), (0, 0) if case == 'pass' else (1, 0))
    return out, o
def fourth(runs):
    def table(label, test, rule, case, good, wrong, absent=None):
        if not runs[test][case]: return
        rows = {}
        for c in (good, wrong, case):
            rows[c] = []
            for r in runs[test][c]: r.case = c; rows[c].append(rule(r))
        names = next((n for n in (list(dict.fromkeys(k for g, _ in rows[c] if g for k in g)) for c in (case, good)) if n), [''])
        for k in names:
            row = lambda c: [g.get(k, ('broken', 'no report')) if g else ('invalid' if g is False else 'broken', o.strip().split('\n')[-1]) for g, o in rows[c]]
            p, w, v = combine(row(good)), row(wrong), combine(row(case)); seen = bool(w) and all(s == 'differs' for s, _ in w)
            if absent and v.startswith('pass'): v = v.replace('pass', absent)
            note = '' if p.startswith('pass') and seen else f"INCONCLUSIVE, controls: must pass {p}, wrong case {'reported' if seen else 'NOT reported'}; "
            print(f'{test} {label}, {k}: {note}{v}\n    ' + ' | '.join(f'{n}x {f}' for f, n in collections.Counter(f for _, f in row(case)).items()))
        rec = [r.record for r in runs[test][case] if r.record]
        for x in rec if test == 'T06' else []: print(f'    record, not judged: {x}')
    for c in 'abc': table(c, 'T05', t05, c, f'pass_{c}', f'wrong_{c}')
    for c in 'ab': table(c, 'T06', t06, c, f'pass_{c}', f'wrong_{c}', 'not reproduced')
    for f in ('one', 'each'):
        for c in 'wx': table(f'{c}_{f}', 'T17', t17w, f'{c}_{f}', f'passw_{f}', f'wrongw_{f}')
    for c in 'an': table(c, 'T19', t19, c, 'pass', 'wrong')
    for case in sorted(runs['T13']):
        x = []
        for r in runs['T13'][case]:
            m = found(r.prog, r'B swapped \w+ bad (\w+) missing (\w+)', 2); a, b, u = r.fact('mem before'), r.fact('mem after'), r.fact('mem unloaded')
            if m: v = num(m[1]); v -= (v >> 63) << 64
            x.append(('crash: ' if r.trap else '') + (f'bad {num(m[0])}, missing after 1000 more rounds {v}' if m else 'did not finish') + (f', after the end {a - b}, after the unloading {a - u}' if None not in (a, b, u) else '') + ('' if r.ended and (second(r) or r.out('second.log') is None) else ', NOT ENDED'))
        print(f'T13 {case}: reported\n    ' + ' | '.join(f'{n}x {f}' for f, n in collections.Counter(x).items()))

def loss(r, case, ref):
    m = re.search(r'^loop runs (\w+) missing (\w+)', r.log, re.M)
    if not r.ended or not m: return 'broken', ''
    # T15: another task must hold the library, or every program counts as its first thread.
    if 'T15-a' in r.path and 'serving 0000000000000001' not in (r.out('server.log') or ''): return 'invalid', ''
    v = num(m[2]); v -= (v >> 63) << 64
    return 'value', v / num(m[1])

def s0(r, case, ref):
    if case == 'empty': return ('ok' if r.done and (r.out('2.txt') or '').strip() == 'ready' else 'differs'), ''
    if not r.ended: return 'broken', ''
    x = rights(r)
    return ('ok' if r.out('b.txt') == 'from-B\n' and x else 'differs'), f'umask {x[0]:03o}, bits {x[1]:x}' if x else ''

def load(system):
    runs = collections.defaultdict(lambda: collections.defaultdict(list)); d = f'{root}/{system}'
    for x in sorted(os.listdir(d)):
        m = re.fullmatch(r'(\w+)-(\w+)-(\d+)', x)
        if m: runs[m[1]][m[2]].append(Run(f'{d}/{x}'))
    return runs

def combine(rows):
    c = collections.Counter(s for s, _ in rows)
    if not rows: return 'not run'
    if c['differs']: return f"FAIL ({c['differs']} of {len(rows)}" + (f", {c['broken']} crashed" if c['broken'] else '') + (f", {c['invalid']} invalid" if c['invalid'] else '') + ')'
    if c['broken']: return f"INCONCLUSIVE ({c['broken']} of {len(rows)} crashed or did not end)"
    if c['invalid']: return f"INVALID ({c['invalid']} of {len(rows)})"
    return f'pass ({len(rows)} of {len(rows)})'

RULES = [('T01a', 'T01', 'a', t01), ('T01b', 'T01', 'b', t01), ('T02', 'T02', 'a', t02), ('T03a', 'T03', 'a', t03a), ('T03b', 'T03', 'a', t03b),
         ('T04', 'T04', 'a', t04), ('T11', 'T11', 'a', t11), ('T12', 'T12', 'a', t12), ('T14', 'T14', 'a', t14)]
# test, its rule, and which "must pass" and "wrong case" belong to a subject
SECOND = [('T01c', t01c), ('T07', t07), ('T08', t08), ('T17', t17), ('T18', t18)]
def control(cases, kind, case):
    form = case.split('_')[-1]
    return f'{kind}_{form}' if f'{kind}_{form}' in cases else kind if kind in cases else None
for system in sorted(d for d in os.listdir(root) if os.path.isdir(f'{root}/{d}')):
    runs = load(system); print(f'== {system}')
    def rows(rule, test, case): return [rule(r, case, runs[test]) for r in runs[test][case]]
    def facts(rs):
        return ' | '.join(f'{n}x {f}' if n > 1 else str(f) for f, n in collections.Counter(f for _, f in rs).items())
    ok = True
    for case in list(runs['S0']):
        v = combine(rows(s0, 'S0', case)); ok &= v.startswith('pass'); print(f'S0 {case}: {v}  {facts(rows(s0, "S0", case))}')
    if not ok or not runs['S0']: print('S0 FAILED: nothing below counts')
    for name, test, case, rule in RULES:
        if not runs[test][case]: continue
        rs = rows(rule, test, case); v = combine(rs)
        good = combine(rows(rule, test, 'pass')) if runs[test]['pass'] else 'in the test itself'
        wrong = rows(rule, test, 'wrong'); seen = bool(wrong) and all(s == 'differs' for s, _ in wrong)
        controls = seen and (good == 'in the test itself' or good.startswith('pass'))
        print(f"{name}: {v if controls else 'INCONCLUSIVE, controls: ' + v}\n    controls: must pass: {good}; wrong case: {'reported in all ' + str(len(wrong)) if seen else 'NOT REPORTED ' + combine(wrong)}\n    observed: {facts(rs)}")
        if name == 'T01b' and any(s == 'broken' for s, _ in rs): print('    crashes of T01b have a known origin (R0), but this run does not show it by itself')
        rec = collections.Counter(r.record for r in runs[test][case] if r.record)
        if rec: print('    record, not judged: ' + ', '.join(f'{k} ({n})' for k, n in rec.items()))
        if show:
            for c in runs[test]:
                for r, (s, f) in zip(runs[test][c], rows(rule, test, c)): print(f'      {c}-{r.n}: {s} {f}')
    for test, rule in SECOND:
        for case in sorted(c for c in runs[test] if not c.startswith(('pass', 'wrong')) and c[0] not in 'wx'):
            rs = rows(rule, test, case); v = combine(rs); p, w = control(runs[test], 'pass', case), control(runs[test], 'wrong', case)
            good = not p or combine(rows(rule, test, p)).startswith('pass')
            seen = bool(w) and all(s == 'differs' for s, _ in rows(rule, test, w))
            note = '' if good and seen else 'INCONCLUSIVE, controls: ' + ('' if good else f'{p} {combine(rows(rule, test, p))} {facts(rows(rule, test, p))} ') + ('' if seen else f'{w} not reported ')
            print(f'{test} {case}: {note}{v}\n    {facts(rs)}')
            rec = collections.Counter(r.record for r in runs[test][case] if r.record)
            if rec: print('    record, not judged: ' + ', '.join(f'{k} ({n})' for k, n in rec.items()))
    third(runs); fourth(runs)
    if runs['T10']['b']:
        rs, p, w = (rows(t08, 'T10', c) for c in ('b', 'pass_b', 'wrong_b')); good = combine(p); seen = bool(w) and all(x == 'differs' for x, _ in w)
        there = all(r.fact('loaded after-A') == 1 and 'end N' in r.prog for r in runs['T10']['b'])
        note = '' if good.startswith('pass') and seen and there else f"INCONCLUSIVE, controls: must pass {good}, wrong case {'reported' if seen else 'NOT reported'}, situation {'arose' if there else 'DID NOT ARISE'}; "
        print(f"T10 b, library: {note}{combine(rs)}\n    {facts(rs)}")
    for test in ('T15', 'T16'):
        for case in runs[test]:
            v = [f if s == 'value' else s for s, f in rows(loss, test, case)]
            print(f"{test} {case}: reported, bytes for each program: {', '.join(x if isinstance(x, str) else f'{x:.0f}' for x in v)}")
