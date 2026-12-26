#!/usr/bin/env python3
"""Verdicts from the files of a campaign. MIT licence.

usage: judge.py CAMPAIGN_DIR [--runs] [--controls]
--controls shows only the controls of the complementary round, property by property.
CAMPAIGN_DIR/<system>/<test>-<case>-<n>/ as run.sh leaves it.
The rules are those of docs/*-test-set.md, fixed before the first run; what has
changed since, and why: docs/suite-versions.md. judge-tests/ tests this file.
Runs that cases.tsv of the campaign asks for and that are missing are broken.
Lines "record ..." describe internal circumstances: printed, never judged.

One rule (function) for each test. Subject, "must pass" and "wrong case" go
through the same rule. It returns, for one run, (state, facts):
  ok | differs | invalid (situation did not arise) | broken (crash, limit)
"""
import collections, os, re, statistics, sys

root = sys.argv[1]; show = '--runs' in sys.argv; only_controls = '--controls' in sys.argv
def text(p):
    try: return open(p, errors='replace').read()
    except OSError: return None
def num(s): return int(s, 16)

NOISE = 256     # bytes. Two readings of free memory around the same acts differ by up to 80 (suite 2.1)
def safe(rule):
    """A report with a missing or damaged line is a broken run, and does not stop the judge."""
    def f(r, *a):
        try: return rule(r, *a)
        except (TypeError, ValueError, KeyError, IndexError, AttributeError, OSError, ZeroDivisionError) as e:
            why = f'report missing or damaged ({type(e).__name__})'
            return ('broken', why) if a else (None, why) if rule.__name__ in PAIRS else None
    return f
PAIRS = 't10a t09ab t09cd t05 t06 t17w t19 t13'.split()     # rules that also return the report

class Run:
    def __init__(s, path, commands=None):
        s.path, s.n = path, int(path.rsplit('-', 1)[1]); s.missing = not os.path.isdir(path); files = [] if s.missing or not os.path.isdir(path + '/upper/out') else os.listdir(path + '/upper/out')
        s.out = lambda f: text(f'{path}/upper/out/{f}')
        s.trap = os.path.exists(f'{path}/trap')
        s.done = bool(s.out('done.log')) and not s.trap and not any('LOG LOCK TIMEOUT' in (s.out(f) or '') for f in files if f.endswith('.log'))
        s.log = s.out('driver.log') or ''; s.prog = s.out('prog.log') or ''
        driver = commands is not None and any(c.startswith('qdriver ') for c in commands.split(' | '))
        s.ended = s.done and ('driver ends' in s.log or not s.log and not driver) and 'error' not in s.log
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
    if 'end B' not in r.prog: return 'broken', 'B did not reach its end'
    return ('ok' if (a, b) == ('from-A\n', 'from-B\n') else 'differs'), f'file 1 {a!r}, file 2 {b!r}'

def rights(r):
    m = re.search(r'^created B ok 0*1 umask (\w+)', r.prog, re.M)
    p = re.search(r'^prot new size \w+ bits (\w+)', r.log, re.M)
    return (num(m[1]), num(p[1])) if m and p else None
def t02(r, case, ref):
    if not r.ended or not rights(r) or 'end B' not in r.prog: return 'broken', ''
    if not used(r, case): return 'invalid', 'library not used or gone'
    alone = {rights(x) for x in ref['alone'] if x.ended}
    if len(alone) != 1 or None in alone: return 'broken', 'B alone gives no single value'
    u, p = rights(r)
    return ('ok' if {(u, p)} == alone else 'differs'), f'umask {u:03o}, bits {p:x}'

def memory(r):
    m = {k: num(v) for k, v in re.findall(r'^mem (\w+) (\w+)', r.log, re.M)}
    return m if set(m) == {'start', 'unloaded', *(str(i) for i in range(1, 13))} else None
def usable(rs, case): return [memory(x) for x in rs if x.ended and memory(x) and valid03(x, case)]
def growth(m): return [m[str(i)] - m[str(i + 1)] for i in range(1, 12)]
def first(m): return m['start'] - m['1']
def valid03(r, case):
    if case in ('a', 'nothing', 'wrong') and (r.fact('loaded after-first') != 1): return False
    return case == 'nothing' or len(re.findall(r'^left P\d+ 0*1$', r.prog, re.M)) == 12
def margin(ref):
    # NOISE at least, and never more because a reference itself loses memory (t03a, t03b look at that)
    return max([NOISE] + [abs(x) for m in usable(ref['pass'], 'pass') for x in growth(m)])
def steady(ref, c): m = usable(ref[c], c); return bool(m) and all(sum(growth(x)) <= NOISE for x in m)
def t03a(r, case, ref):
    if not r.ended or not memory(r): return 'broken', ''
    if not valid03(r, case): return 'invalid', ''
    g = growth(memory(r)); lost = sum(g)
    if not steady(ref, 'pass') or not steady(ref, 'nothing'): return 'broken', 'no usable reference, or the reference itself loses memory'
    clean = all(sum(growth(x)) <= 0 for x in usable(ref['pass'], 'pass'))
    repeats = sum(x > 0 for x in g) >= 6 and clean
    return ('differs' if lost > margin(ref) or repeats else 'ok'), f'{lost / 11:.0f} bytes for each program (margin of the measurement {margin(ref)})'
def t03b(r, case, ref):
    if not r.ended or not memory(r): return 'broken', ''
    if not valid03(r, case): return 'invalid', ''
    c = 'nothing' if case in ('a', 'wrong') else 'pass'; system = [first(x) for x in usable(ref[c], c)]
    if not system or not steady(ref, c): return 'broken', 'no reference'
    # In "must pass" no library is loaded: nothing may stay.
    base = statistics.median(system) if case in ('a', 'wrong') else 0
    kept = first(memory(r)) - base; m = memory(r)
    spread = max(margin(ref), max(system) - min(system))
    return ('differs' if kept > spread else 'ok'), f"{kept:.0f} bytes of the first program stay (library's own: {base:.0f}; margin {spread}); missing after the unloading {m['start'] - m['unloaded']}"

def t04(r, case, ref):
    b, a = r.fact('psize before'), r.fact('psize after')
    if not r.ended or a is None: return 'broken', ''
    if b != 0 or not used(r, case) or (case == 'a' and r.fact('loaded after-unload') != 0): return 'invalid', f'before {b}'
    o = joined(r, 'other')      # the owner closes at the end: then the five bytes have to be there
    return ('ok' if a == 0 and o == 'bytes' else 'differs'), (f'{a} bytes reached the disk without their owner' if case != 'wrong' else f'{a} bytes on the disk') + ('' if o == 'bytes' else f'; after the owner closed: {o!r}')

def t11(r, case, ref):
    o = r.out('2.txt') or ''
    t = [[num(x) for x in m] for m in re.findall(r'^thread \w+ alone (\w+) overlapped (\w+) differs (\w+)', o, re.M)]
    if not r.done or len(t) != 4: return 'broken', ''
    if any(x[1] < 50 for x in t) or any(x[0] == 0 for x in t) or len({x[0] for x in t}) < 4: return 'invalid', str(t)
    return ('ok' if not sum(x[2] for x in t) else 'differs'), f'{sum(x[2] for x in t)} of 400 values wrong; each thread overlapped in at least {min(x[1] for x in t)} of 100'

def t12(r, case, ref, part):
    o = [r.out(f'{i}.txt') or '' for i in (2, 4, 5)]
    if not r.done: return 'broken', ''
    if 'variable none' not in o[0] or 'System:S\n' in o[0]: return 'invalid', o[0]
    ok = {'directory': 'directory System:S\n' in o[1] and o[2].strip() == 'System:S', 'variable': 'variable stays\n' in o[1]}[part]
    return ('ok' if ok else 'differs'), 'next command: ' + '; '.join(o[1].split('\n')[:2]) + f'; Shell: {o[2].strip()}'

def t14(r, case, ref, part):
    o = r.out('2.txt') or ''; a, b = r.out('first.txt'), r.out('second.txt')
    m = re.search(r'^child (\w+) ended (\w+) code (\w+)', o, re.M)
    if not r.done or not m or 'closed' not in o: return 'broken', ''
    if 'opened 0000000000000001' not in o or num(m[1]) != 1: return 'invalid', o
    code = num(m[3]) & 0xffffffff
    c = re.search(r'^child closed (\w+)', o, re.M)
    if part == 'child' and not c: return 'broken', 'no report'
    mark = (b or '').startswith('child\n')
    ok = {'result': num(m[2]) and code == 7, 'parent': a == 'for the first\n' and (b or '').endswith('for the second\n'), 'child': mark and c and num(c[1]) == 1}[part]
    return ('ok' if ok else 'differs'), {'result': f'code {code}', 'parent': f'file 1 {a!r}, file 2 {b!r}', 'child': f"dup2() {'worked' if mark else 'WITHOUT EFFECT'}, close() {'worked' if c and num(c[1]) == 1 else 'WITHOUT EFFECT'}"}[part]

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
    if any('step ' + x + ' FAILED' in r.prog for x in ('lib', 'signal', 'await', 'own', 'stream', 'file', 'atown')): return 'invalid'
    # A has to have held the library while B ran, or to have left it in memory.
    if case[0] == 'b' and r.test in ('T08', 'T17') and 'A step await ok' not in r.prog: return 'invalid'
    if case[0] == 'd' and r.fact('loaded after-A') != 1: return 'invalid'
    return None
def steps(r): return ', '.join(sorted(set(re.findall(r'^(\w+ step \S+ FAILED)', r.prog, re.M))))
def t07(r, case, ref, part):
    x = met(r, case)
    if x: return x, 'ended: ' + ' '.join(re.findall(r'^end (\w+)', r.prog, re.M)) + ' ' + steps(r)
    if not case.startswith('wrong') and not case.startswith('pass'):
        n = re.search(r'^B place (\w+) own (\w+)', r.prog, re.M)
        refused = re.search(r'^B number \w+ refused', r.prog, re.M)       # since suite 2.4: then the texts alone decide
        if refused: r.record = "the system refuses the library's number to the program"
        if not n or (n[1] != n[2] and not refused) or (case[0] != 'a' and r.fact('loaded after-A') != 1): return 'invalid', 'number or library'
    log, mine = r.out('log.txt'), r.out('mine.txt')
    if 'end B' in r.prog and 'B step say FAILED' in r.prog and not mine: return 'invalid', 'B itself could not write'
    alien = mine != 'B1\n' or 'B1' in (log or '') or bool(r.out('b.txt')); goes_on = log == 'A1\nL\n'
    owed = case[0] in 'apw'
    if part == 'continuation' and not owed: return 'ok' if goes_on else 'open', f'log {log!r}'
    return ('differs' if (alien if part == 'isolation' else not goes_on) else 'ok'), f"log {log!r}, B's file {mine!r}, B's output {r.out('b.txt') or ''!r} {steps(r)}".rstrip()
def t08(r, case, ref):
    x = met(r, case)
    if x: return x, steps(r)
    mine, a = r.out('mine.txt'), r.out('a.txt')
    return ('ok' if mine == 'P1\nL\nP2\n' and not a else 'differs'), f"client's file {mine!r}, A's output {a!r} {steps(r)}".rstrip()
def t17(r, case, ref):
    x = met(r, case); m = re.search(r'^B errno (\w+) (\w+)', r.prog, re.M)
    if x or not m: return x or 'broken', steps(r)
    if not num(m[1]): return 'invalid', 'own failure gives no errno'
    if re.search(r'^B step fail\w* FAILED', r.prog, re.M): return 'invalid', "the library's call did not report a failure"
    return ('ok' if m[1] == m[2] else 'differs'), f'own code {num(m[1])}, from the library {num(m[2])}'
def t18(r, case, ref):
    m = re.search(r'^failed B (\w+) errno (\w+)', r.prog, re.M); c = r.fact('changed')
    if not r.ended or c is None or not m: return 'broken', ''
    if (case == 'a' and r.fact('loaded before') != 1) or r.fact('loaded after-unload') != 0 or r.fact('owns') != 16384 or not num(m[1]): return 'invalid', ''
    if case == 'a' and r.fact('owns the place of the library') == 0: return 'invalid', 'the owner did not get the memory of the library'
    x = re.search(r'^record first change: (.*)', r.log, re.M)
    if x: r.record = 'first change at ' + re.sub(r'\b0+(?=\w)', '', x[1])
    return ('ok' if not c else 'differs'), f'{c} bytes of the owner changed; record, not judged: errno {num(m[2])}'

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
        return ({'end of data': ('differs', 'did not come')}, o) if d and x(r'old pipe (\w+)') == 1 and x(r'library stays (\w+)') == 1 and 'end of data' not in o and 'log unload' not in o and os.path.exists(f'{r.path}/upper/out/sig-late') and not r.trap else (None, o)
    if x(r'old pipe (\w+)') != 1 or (x(r'library stays (\w+)') if d else 'idle begins' in o) != 1: return False, o
    if d: return {'end of data': verdict((x(r'end of data (\w+)'), found(o, r'end of data \w+ text (\S+)'), x(r'late (\w+)')), (1, 'line', 0))}, o
    return {'end of data': verdict((x(r'end of data (\w+)'), x(r'idle saw (\w+)')), (1, 1))}, o
THIRD = [('T10', 'a', t10a), ('T09', 'a', t09ab), ('T09', 'b', t09ab), ('T09', 'c', t09cd), ('T09', 'd', t09cd), ('T09', 'e', t09cd)]
def title(test, case, k): return f'{test} {case}, {k}' if k else f'{test} {case}'
def third(runs):
    for test, case, rule in THIRD:
        if not runs[test][case]: continue
        table = collections.defaultdict(lambda: collections.defaultdict(list)); names = []; records = collections.Counter()
        for c in (f'pass_{case}', f'wrong_{case}', case):
            for r in runs[test][c]:
                r.case = c; got, o = safe(rule)(r)
                if c == case and r.record: records[r.record] += 1
                if isinstance(got, dict):
                    for k, v in got.items():
                        table[c][k].append(v)
                        if k not in names: names.append(k)
                else: table[c][None].append(('broken' if got is None else 'invalid', o.strip().split('\n')[-1]))
        for k in names or ['']:
            row = lambda c: table[c][k] + table[c][None]
            good, wrong = combine(row(f'pass_{case}')), row(f'wrong_{case}'); seen = bool(wrong) and all(s == 'differs' for s, _ in wrong)
            v = combine(row(case)); note = '' if good.startswith('pass') and seen else f"INCONCLUSIVE, controls: must pass {good}, wrong case {'reported' if seen else 'NOT reported'}; "
            print(f"{title(test, case, k)}: {note}{v}\n    " + ' | '.join(f'{n}x {f}' if n > 1 else str(f) for f, n in collections.Counter(f for _, f in row(case)).items()))
        for k, n in records.items(): print(f'    record, not judged: {k} ({n})')

# The fourth set (docs/fourth-test-set.md)
def second(r): return 'driver ends' in (r.out('second.log') or '')
def t05(r):
    o = r.out('t05.log') or ''; f = lambda p: (lambda v: v if v is None else num(v))(found(o, p))
    if not r.ended or f(r'ended (\w+)') is None: return None, o
    if f(r'held (\w+)') != 1 or f(r'held \w+ blocked (\w+)') != 1 or (r.case[0] in 'pw' and f(r'joined (\w+)') != 1): return False, o
    left = f(r'thread remains (\w+)')      # since suite 2.2
    if left not in (None, 0, 1) or (left is not None and f(r'worker \w+ known (\w+)') != 1): return False, o
    return {'ends': ('differs', 'did not end within 10 s') if not f(r'ended (\w+)') else ('differs', 'the program ended, its thread is still there') if left else ('ok', 'ended'),
            'file': ('ok', 'deleted') if f(r'deleted (\w+)') else ('differs', f"cannot be deleted, error {f(r'deleted .* ioerr (.*)')}")}, o
def t06(r):
    o = r.out('t06.log') or ''; g = lambda p: num(found(o, p) or '0')
    if not r.ended or 'done' not in o: return None, o
    m, f, w = g(r'G marks (\w+)'), g(r'F marks (\w+)'), g(r'copier .* marks (\w+)')
    r.record = f"rounds {g(r'rounds (\w+)')}, tries {g(r'copier tries (\w+)')}, copies {g(r'copier .* copies (\w+)')}, marks written {w}, found in F {f}, {g(r'ticks (\w+)') / 50:.0f} s"
    # A violation that was seen counts, whatever else went wrong. Only "ok" needs the whole situation.
    whole_ = g(r'rounds (\w+)') and not g(r'rounds \w+ failed (\w+)') and not g(r'rounds .* leftout (\w+)') and w
    out = {'foreign file': ('differs', f'{m} marks in G') if m else ('ok', 'no mark in G') if whole_ else ('invalid', 'rounds failed or left out, or no mark written')}
    if 'form mixed' in o:       # since suite 2; before, the program had no such line
        c = g(r'copier .* copies (\w+)')
        # Marks that were written and are missing in F are a record: two handles that append at once may overwrite each other.
        out['own file'] = ('differs', f'of {c} copies granted, {c - w} could not be written to') if c != w else ('ok', f'every copy could be written to') if whole_ and c >= 20 else ('invalid', f'only {c} copies, or rounds failed or left out')
    return out, o
def t17w(r):
    m = found(r.prog, r'B thread (\w+) (\w+) main (\w+)', 3)
    if not m or not r.ended or 'end B' not in r.prog or (r.case[0] == 'x' and not second(r)): return None, r.prog
    if not num(m[0]) or 'step order FAILED' in r.prog or 'step thread FAILED' in r.prog or (r.case[0] == 'x' and 'A step await ok' not in r.prog) or 'step lib FAILED' in r.prog: return False, r.prog
    return {'thread': ('ok' if m[0] == m[1] else 'differs', f'own code {num(m[0])}, from the library {num(m[1])}'), 'main': verdict(num(m[2]), 77)}, r.prog
def t13(r):
    m = found(r.prog, r'B swapped \w+ bad (\w+) missing (\w+)', 2); case = r.case[0]
    if not m:       # decided with QA-044: a crash in the exchange itself is its failure
        return ({'exchange': ('differs', 'crash during the exchange')}, r.prog) if r.trap and 'B step lib ok' in r.prog and (case != 'b' or 'A step signal ok' in r.prog) else (None, r.prog)
    if not r.ended or (case == 'b' and not second(r)): return None, r.prog
    if case == 'b' and 'A step await ok' not in r.prog: return False, r.prog
    v = num(m[1]); v -= (v >> 63) << 64
    a, b, u = r.fact('mem before'), r.fact('mem after'), r.fact('mem unloaded')
    if None not in (a, b, u): r.record = f'missing after the end {a - b}, after the unloading {a - u}'
    return {'exchange': ('ok' if not num(m[0]) and v <= NOISE else 'differs', f'bad {num(m[0])}, missing after 1000 more rounds {v}')}, r.prog
def alone_signal(r):      # C leaves open whether a signal is SIG_DFL or SIG_IGN at the start: as in B alone
    x = found(text(os.path.join(os.path.dirname(r.path), 'T19-pass-1/upper/out/t19.log')) or '', r'B errno \w+ default (\w+)'); return None if x is None else num(x)
def t19(r):
    eighth = 12345          # A: srand(12345), then 7 numbers
    for _ in range(8): eighth = (eighth * 1103515245 + 12345) & 0xffffffff
    eighth %= 0x7fffffff
    o = r.out('t19.log') or ''; case = r.case
    if not r.ended or 'B ends' not in o: return None, o
    if case != 'pass' and (r.fact('loaded after-A') != 1 or 'library 0000000000000001' not in o or 'locale 0000000000000001' not in o): return False, o
    e, d, n = (num(v) for v in found(o, r'B errno (\w+) default (\w+) random (\w+)', 3))
    out = {'errno': verdict(e, 0), 'locale': verdict(found(o, r'B locale (\S+)'), 'C'), 'signal': ('broken', 'B alone unknown') if alone_signal(r) is None else ('ok' if d == alone_signal(r) else 'differs', f"{'default' if d else 'not default'}, alone {'default' if alone_signal(r) else 'not default'}"), 'random': ('differs', "goes on with A's sequence") if n == eighth else ('ok', "not A's sequence (whether it is that of srand(1) is not judged)")}
    if case != 'n':
        before = o[:o.index('B errno')].count('exit A'); after = o.count('exit A') - before
        out['exit'] = verdict((before, after), (0, 0) if case == 'pass' else (1, 0))
    return out, o
def fourth(runs):
    def table(label, test, rule, case, good, wrong, absent=None, other={}):     # other: property -> its own wrong case
        if not runs[test][case]: return
        rows = {}
        for c in (good, wrong, *other.values(), case):
            rows[c] = []
            for r in runs[test][c]: r.case = c; rows[c].append(safe(rule)(r))
        names = next((n for n in (list(dict.fromkeys(k for g, _ in rows[c] if g for k in g)) for c in (case, good)) if n), [''])
        for k in names:
            row = lambda c: [g.get(k, ('broken', 'no report')) if g else ('invalid' if g is False else 'broken', o.strip().split('\n')[-1]) for g, o in rows[c]]
            p, w, v = combine(row(good)), row(other.get(k, wrong)), combine(row(case)); seen = bool(w) and all(s == 'differs' for s, _ in w)
            if absent and v.startswith('pass'): v = v.replace('pass', absent)
            note = '' if p.startswith('pass') and seen else f"INCONCLUSIVE, controls: must pass {p}, wrong case {'reported' if seen else 'NOT reported'}; "
            print(f'{title(test, label, k)}: {note}{v}\n    ' + ' | '.join(f'{n}x {f}' for f, n in collections.Counter(f for _, f in row(case)).items()))
        rec = [r.record for r in runs[test][case] if r.record]
        for x in rec if test in ('T06', 'T13') else []: print(f'    record, not judged: {x}')
    for c in 'abc': table(c, 'T05', t05, c, f'pass_{c}', f'wrong_{c}')
    for c in 'ab':
        table(c, 'T06', t06, c, f'pass_{c}', f'wrong_{c}', 'not reproduced', {'own file': f'lose_{c}'})
    for f in ('one', 'each'):
        for c in 'wx': table(f'{c}_{f}', 'T17', t17w, f'{c}_{f}', f'passw_{f}', f'wrongw_{f}')
    for c in 'an': table(c, 'T19', t19, c, 'pass', 'wrong')
    for f in ('one', 'each'):
        for c in 'abw': table(f'{c}_{f}', 'T13', t13, f'{c}_{f}', f'pass_{f}', f'wrong_{f}')

# The complementary round (docs/complementary-test-set.md). A rule returns
# {property: (state, facts)}, False (situation did not arise) or None (broken).
def pick(o):
    def f(p, n=1):
        x = found(o, p, n)
        return x if x is None or n > 1 or not re.fullmatch(r'[0-9A-Fa-f]{16}', x) else num(x)
    return f
def once(o): return verdict(re.findall(r'^exit function (\w+)', o, re.M), ['after'])
def crashed(r):
    d = f'{r.path}/upper/out'; more = [f for f in (os.listdir(d) if os.path.isdir(d) else []) if re.fullmatch(r'driver\d+\.log', f)]
    return not r.ended or not all((r.out(f) or '').rstrip().endswith('driver ends') for f in more)
def t20c(r):
    if '_l_' in '_' + r.case:
        if crashed(r) or 'end B' not in r.prog: return None
        if re.search(r'^B step (lib|file) FAILED', r.prog, re.M) or found(r.prog, r'B step say (\w+)') != 'ok': return False     # the first "say" comes before L
        return {'descriptor': verdict(whole(r, 'mine.txt'), 'P1 L P2')}
    o = r.out('t20.log') or ''; f = pick(o)
    if crashed(r) or 'main ends' not in o: return None
    if f(r'made .* registered (\w+)') != 1 or f(r'made (\w+) \w+ \w+') != 1 or f(r'made \w+ (\w+) \w+') != 1 or f(r'made \w+ \w+ (\w+)') != 1 or f(r'ready locale (\S+)') != 'C.UTF-8': return False
    return {'descriptor': verdict(whole(r, 'fd.txt'), 'thread main'), 'stream': verdict(whole(r, 'closed.txt'), 'thread main'),
            'stream at exit': verdict(whole(r, 'left.txt'), 'thread main'), 'mask': ('ok' if f(r'mask (\w+)') & 0o77 == 0 else 'differs', f"{f(r'mask (\w+)'):03o}"),
            'locale': verdict(f(r'locale (\S+)'), 'C.UTF-8'), 'random': verdict(f(r'random (\w+)'), 1), 'handler': verdict(f(r'handler (\w+)'), 1), 'exit function': once(o)}
def t21c(r, limit=8):     # below the smallest piece of memory; the number of threads is large enough to exceed a pool's 64 KiB
    m = found(r.out('t21.log') or '', r'result failed (\w+) good (\w+) destroyed (\w+) lost (\w+) count (\w+)', 5)
    if crashed(r) or not m: return None
    bad, good, gone, lost, count = (num(x) for x in m); lost -= (lost >> 63) << 64
    if bad: return False
    out = {'memory': ('ok' if lost < limit * count else 'differs', f'{lost / count:.0f} bytes for each of {count}')}
    r.record = f'C functions gave the right results in {good} of {count + 20}'
    if r.case[-1] == 'p': out['destructor'] = verdict(gone, count + 20)
    return out
def t22c(r):
    if r.case.endswith('c'):
        o = r.out('a.txt') or ''
        if 'opens it' not in o: return False if 'not reached' in o or 'not given back' in o else None
        return {'task': ('ok', 'survives') if 'survived' in o and not crashed(r) else ('differs', 'crash')} if r.trap or not crashed(r) else None
    o = r.out('t22.log') or ''; f = pick(o)
    if crashed(r) or 'done' not in o: return None
    if r.case.endswith('b') and f(r'unloaded (\w+)') != 1 or f(r'stored (\w+)') != (2 if r.case.endswith('a') else 1): return False
    if r.case.endswith('a'): r.record = 'the new key has the number of the old one: ' + ('yes' if f(r'record same number (\w+)') else 'NO, reuse not examined')
    out = {'other task': verdict(f(r'other (\w+)'), 0)}
    if r.case.endswith('a'): out['main'] = verdict(f(r'main (\w+)'), 0)
    return out
def t23c(r):
    if 'c_' in r.case:
        if crashed(r): return None
        who = 'ab' if r.case[0] == 'c' else 'a'; out = {}
        if any(f'end {w.upper()}' not in r.prog for w in who): return None
        if any(f'{w.upper()} step {x} FAILED' in r.prog for w in who for x in ('lib', 'file', 'signal', 'await')): return False
        out['descriptor'] = verdict(tuple(whole(r, w + '-file.txt') for w in who), tuple(f'{w.upper()}1 {w}1 {w.upper()}2' for w in who))
        out['own mask'] = verdict(tuple(pick(r.prog)(rf'{w.upper()} mask (\w+)') for w in who), (0o21, 0o42)[:len(who)])
        e = [found(r.prog, rf'{w.upper()} errno (\w+) (\w+)', 2) for w in who]
        if any(not x or not num(x[0]) for x in e): return False
        if len(e) == 2 and num(e[0][0]) == num(e[1][0]): return False       # two different errors, or a shared errno would not show
        out['errno'] = ('ok' if all(a == b for a, b in e) else 'differs', f'{[tuple(num(v) for v in x) for x in e]}')
        return out
    ids = [1, 2, 3] if r.case in 'pn' else [1]; logs = {i: r.out(f't23-{i}.log') or '' for i in ids}; f = {i: pick(logs[i]) for i in ids}
    if crashed(r) or any('main ends' not in x for x in logs.values()): return None
    if any(f[i](r'set (\w+)') != 1 for i in ids) or (r.case == 'p' and any(f[i](r'all there (\w+)') != 1 for i in ids)) or (r.case == 'n' and (f[1](r'inner result (\w+)'), f[2](r'inner result (\w+)')) != (42, 43)): return False
    each = lambda p, want: verdict([f[i](p) for i in ids], [want(i) for i in ids]); one = lambda i: 1
    text_ = 'out 1 out 2 out 3 end 3 end 2 end 1' if r.case == 'n' else None
    r.record = 'character tables ' + ('unchanged' if all(f[i](r'record tables (\w+)') == 1 for i in ids) else 'CHANGED')
    return {'mask': each(r'mask (\w+)', one), 'errno': each(r'errno (\w+)', one), 'memory': each(r'memory (\w+)', one), 'strtok()': each(r'word (\S+)', lambda i: f'y{i}'),
            'stream': verdict([whole(r, f't23-{i}.txt') for i in ids], [f'file {i} end {i}' for i in ids]),
            'output': verdict(whole(r, '1.txt'), text_) if text_ else verdict([whole(r, f'{i}.txt') for i in ids], [f'out {i} end {i}' for i in ids]),
            'exit function': verdict([re.findall(r'^exit function (\w+)', logs[i], re.M) for i in ids], [['after']] * len(ids))}
def t24c(r):
    d, w = pick(r.out('t24-d.log') or ''), pick(r.out('t24-w.log') or ''); f = pick(r.out('t24-o.log') or '')
    if r.case.endswith('b'):
        if crashed(r) or f(r'next errno (\w+)') is None: return None
        return {'next command': verdict((f(r'next errno (\w+)'), f(r'next errno \w+ mask (\w+)')), (55, 0o26))} if f(r'spawned (\w+)') == 1 and f(r'late (\w+)') == 1 else False
    if crashed(r) or w(r'deleted (\w+)') is None: return None
    if d(r'begins (\w+)') != 1 or (d(r'other had run (\w+)') == 1 and f(r'begun (\w+)') != 1) or (r.case != 'wrong_a' and d(r'other had run (\w+)') == 1 and d(r'shell known (\w+)') != 1) or (r.case == 'a' and d(r'other had run (\w+)') == 1 and d(r'shell known \w+ ended (\w+)') != 1): return False
    return {'returns': verdict(d(r'other had run (\w+)'), 1),
            'works on': verdict((d(r'own errno (\w+)'), d(r'own errno \w+ mask (\w+)'), d(r'own errno \w+ mask \w+ locale (\S+)'), w(r'file (\S+)')), (77, 0o27, 'C.UTF-8', 'one/two/')),
            'end': verdict((w(r'gone (\w+)'), w(r'gone \w+ left (\w+)'), w(r'deleted (\w+)'), re.findall(r'^exit function (\w+)', r.out('t24-d.log') or '', re.M)), (1, 0, 1, ['after'])),
            'other': verdict((f(r'other finds errno (\w+)'), f(r'other finds errno \w+ mask (\w+)'), f(r'other finds errno \w+ mask \w+ locale (\S+)'), f(r'other keeps errno (\w+)'), f(r'other keeps errno \w+ mask (\w+)')), (0, 0o22, 'C', 55, 0o77))}
def alone_mask(r):        # umask of B alone, in run 1 of "must pass" of the same system: C does not set a value
    m = re.search(r'^B mask (\w+)', text(os.path.join(os.path.dirname(r.path), 'T25-pass-1/upper/out/t25.log')) or '', re.M)
    return num(m[1]) if m else None
def t25c(r):
    o = r.out('t25.log') or ''; f = pick(o); where = lambda x: found(r.log, rf'dir {x} (.*)')
    if r.case.endswith('l'):
        if crashed(r) or f(r'deleted (\w+)') is None: return None
        if 'A set ' + ' '.join([f'{1:016X}'] * 4) not in o.upper().replace('A SET', 'A set') or (r.case == 'l' and r.fact('loaded after-A') != 1): return False
        return {'directory': verdict(where('after'), where('before')), 'lock': verdict(f(r'lock (\w+)'), 1), 'data': verdict(f(r'data (\w+)'), 1), 'file': verdict(f(r'deleted (\w+)'), 1)}
    if crashed(r) or 'B ends' not in o: return None
    if r.case != 'pass' and (f(r'A set locale (\w+)') != 1 or f(r'A set locale \w+ directory (\w+)') != 1): return False
    r.record = f"directory of the process afterwards: {where('after')}"
    return {'mask': verdict(f(r'B mask (\w+)'), alone_mask(r)), 'errno': verdict(f(r'B errno (\w+)'), 0), 'locale': verdict(f(r'B locale (\S+)'), 'C'), 'handler': verdict(f(r'B default (\w+)'), 1)}
def t26c(r):
    o = r.out('t26.log') or ''; f = pick(o)
    if r.case.endswith('d'):
        d = r.out('driver2.log') or ''; g = pick(d)
        if crashed(r) or g(r'output after (\w+)') is None: return None
        if f(r'A used (\w+)') != 1 or r.fact('loaded before') != 1 or g(r'loaded after (\w+)') != (0 if r.case == 'd' else 1): return False
        r.record = 'standard output ' + ('unchanged' if g(r'output after (\w+)') == g(r'output before (\w+)') else 'CHANGED')
        return {'directory': verdict(found(d, r'dir after (.*)'), found(d, r'dir before (.*)'))}
    if 'unloading' in o and r.trap and 'loaded before' not in o: r.record = 'CRASH during the unloading'
    if crashed(r) or f(r'memory (\w+)') is None: return None
    if f(r'registered (\w+)') != 1 or f(r'A used (\w+)') != 1 or f(r'loaded before (\w+)') != 1 or f(r'loaded before \w+ after (\w+)') != (0 if r.case == 'a' else 1): return False
    return {'mask': verdict(f(r'mask (\w+)'), 0o26), 'locale': verdict(f(r'locale (\S+)'), 'C.UTF-8'), 'errno': verdict(f(r'errno (\w+)'), 77), 'allocation': verdict(f(r'memory (\w+)'), 1),
            'stream': verdict(whole(r, 'stream.txt'), 'before after'), 'ends': once(o)}
def t27c(r):
    o = r.out('t27.log') or ''; f = pick(o)
    if '_m_' in '_' + r.case:
        k = pick(r.prog)(r'B kept (\w+)')
        if crashed(r) or k is None: return None
        if 'FAILED' in r.prog or (r.case[0] == 'm' and r.fact('loaded after-A') != 1): return False
        return {"library's memory": ('ok', 'intact: no loss seen') if k == 1 else ('differs', f'{k}')}
    if crashed(r): return None
    if '_q_' in '_' + r.case:
        if f(r'sorted (\w+)') is None: return None
        return {'result': verdict(f(r'sorted (\w+)'), 1), 'context': verdict((f(r'context mask (\w+)'), f(r'context mask \w+ stream (\w+)'), whole(r, 'stream.txt')), (0o26, 1, 'before after'))} if r.case[0] != 'q' or f(r'sorted \w+ calls (\w+)') else False
    if f(r'first ran, calls (\w+)') is None or (r.case[0] == 'x' and not f(r'first ran, calls (\w+)')): return False
    return {'status': verdict(f(r'status (\w+)'), 5)}
def t30c(r):       # a block that L gave to the program
    o = r.out('t30.log') or ''; f = pick(o); part = r.case[0] if r.case[1] == '_' else r.case[-1]; signed = lambda v: v - ((v >> 63) << 64)
    if part == 'v':
        if f(r'whole (\w+)') is None: return None
        if f(r'taken (\w+)') != 1 or (r.case[1] == '_' and f(r'gone (\w+)') != 1) or (f(r'others (\w+)') or 0) < 24: return False
        out = {'valid': verdict(f(r'whole (\w+)'), 1), 'grown and freed': verdict((f(r'grown (\w+)'), f(r'freed (\w+)')), (1, 1))}
        return None if (crashed(r) or 'main ends' not in o) and all(s == 'ok' for s, _ in out.values()) else out
    if crashed(r) or r.fact('loop failed') or 'no library' in o or 'taken 0000000000000000' in o: return None
    if part == 'u':
        if r.case[1] == '_' and 'gone 0000000000000000' in o: return False
        lost = signed(num(re.search(r'^loop runs \w+ missing (\w+)', r.log, re.M)[1])) / 10
    else:
        a, b, u = (r.fact('mem ' + x) for x in ('start', 'after', 'unloaded'))
        if None in (a, b, u): return None
        if r.fact('loaded end') != 0: return False
        lost = (a - u) / 10; r.record = f'bytes for each program while the library stays: {round((a - b) / 10, -2):.0f}'
    return {'comes back': ('ok' if lost < 10000 else 'differs', f'{round(lost, -2):.0f} bytes missing for each program, the block has 20000')}
def t29c(r):       # the client's file lies on the number of the library's log, and the client passes that number to L
    o = r.prog
    if crashed(r) or 'end B' not in o: return None
    n = re.search(r'^B place (\w+) own (\w+)', o, re.M); refused = re.search(r'^B number \w+ refused', o, re.M)
    if any('step ' + x + ' FAILED' in o for x in ('lib', 'own', 'file', 'atown')) or (r.case[0] == 'c' and not n) or (r.case[0] == 'c' and n[1] != n[2] and not refused): return False
    if r.case[0] == 'c' and r.fact('loaded after-A') != 1: return False
    if refused: r.record = "the system refuses the library's number to the program"
    return {"client's file": verdict(r.out('mine.txt'), 'C\nB1\n')}
def t28c(r):       # a line is kept when a later step crashes: damage that was seen counts
    f = pick(r.out('t28.log') or '')
    if f(r'ran (\w+)') is None: return None
    if f(r'ran (\w+)') != 1 or f(r'ran \w+ thread gone (\w+)') != 1 or (f(r'others (\w+)') or 0) < 24: return False
    out = {"the program's block": verdict((f(r'mine (\w+)'), f(r'mine \w+ (\w+)')), (1, 1)), "the thread's block": verdict(f(r'theirs (\w+)'), 1),
           'new block': verdict(f(r'new (\w+)'), 1), 'realloc()': verdict(f(r'grown (\w+)'), 1)}
    if (crashed(r) or f(r'(main ends)') is None and 'main ends' not in (r.out('t28.log') or '')) and all(s == 'ok' for s, _ in out.values()): return None
    return out
def p1c(r):
    f = pick(r.out('p1.log') or '')
    return None if not r.done or f(r'ask (\w+)') is None else {'mask': ('ok' if (f(r'block (\w+)'), f(r'ask (\w+)'), f(r'ask \w+ errno \w+ blocked (\w+)')) == (0, 0, 1) else 'differs', f"returns {f(r'block (\w+)') & 0xffffffff:#x}, errno {f(r'block \w+ errno (\w+)')}")}
def complement(runs):
    def table(test, case, rule, good, wrong, reported=False):
        if only_controls:
            for c in filter(None, (good, wrong)):
                for r in runs[test][c]:
                    r.case = c; g = safe(rule)(r)
                    print(f'  {test} {c}-{r.n}: ' + (', '.join(f'{k} {s}' for k, (s, _) in g.items()) if g else 'SITUATION DID NOT ARISE' if g is False else 'BROKEN'))
            return
        if not runs[test][case]: return
        rows = {}
        for c in (good, wrong, case):
            rows[c] = []
            for r in runs[test][c] if c else (): r.case = c; rows[c].append(safe(rule)(r))
        names = next((n for n in (list(dict.fromkeys(k for g in rows[c] if g for k in g)) for c in (good or case, case)) if n), [''])
        for k in names:
            row = lambda c: [g.get(k, ('broken', 'no report')) if g else ('invalid', 'situation did not arise') if g is False else ('broken', 'crashed or did not end') for g in rows[c]]
            p, w, v = combine(row(good)), row(wrong), combine(row(case)); seen = bool(w) and all(s == 'differs' for s, _ in w)
            if reported: v = v.replace('FAIL', 'DIFFERS').replace('pass', 'as expected') + ', reported, no verdict'
            note = '' if good is None or p.startswith('pass') and seen else f"INCONCLUSIVE, controls: must pass {p}, wrong case {'reported' if seen else 'NOT reported'}; "
            print(f'{title(test, case, k)}: {note}{v}\n    ' + ' | '.join(f'{n}x {f}' for f, n in collections.Counter(str(f) for _, f in row(case)).items()))
        for k, n in collections.Counter(r.record for r in runs[test][case] if r.record).items(): print(f'    record, not judged: {k} ({n})')
    for c in ('o', 'r0', 'r'): table('T20', c, t20c, 'pass_o', 'wrong_o')
    for c in ('l_one', 'l_each'): table('T20', c, t20c, 'pass_' + c, 'wrong_' + c)
    for c in 'pqfktr': table('T21', c, t21c, 'pass_' + (c if c != 'r' else 'q'), 'wrong_' + (c if c != 'r' else 'q'))
    for a, b in zip(sorted(runs['T20']['o'], key=lambda r: r.n), sorted(runs['T20']['r'], key=lambda r: r.n)):
        if only_controls: break
        a.case, b.case = 'o', 'r'; x, y = safe(t20c)(a), safe(t20c)(b)
        print(f'T20 QA-041, run {a.n}: ' + ('not comparable' if not x or not y else 'both forms alike' if all(x[k][0] == y[k][0] for k in x) else 'the forms DIFFER in: ' + ', '.join(k for k in x if x[k][0] != y[k][0])))
    for c in 'abc': table('T22', c, t22c, 'pass_' + c, 'wrong_' + c)
    for c in 'pn': table('T23', c, t23c, 'pass', 'wrong')
    for c in ('one', 'each'): table('T23', 'c_' + c, t23c, 'passc_' + c, 'wrongc_' + c)
    table('T24', 'a', t24c, 'pass_a', 'wrong_a'); table('T24', 'b', t24c, 'pass_b', 'wrong_b', True)
    for c in 'eus': table('T25', c, t25c, 'pass', 'wrong')
    table('T25', 'l', t25c, 'pass_l', 'wrong_l'); table('T26', 'a', t26c, 'pass_a', 'wrong_a'); table('T26', 'd', t26c, 'pass_d', 'wrong_d', True)
    for c in 'mxq':
        for f in ('one', 'each'): table('T27', f'{c}_{f}', t27c, f'pass_{c}_{f}', f'wrong_{c}_{f}', True)
    for c in ('join', 'detach'): table('T28', c, t28c, 'pass', 'wrong')
    for c in 'vue':
        for f in ('one', 'each'): table('T30', f'{c}_{f}', t30c, f'pass_{c}', f'wrong_{c}')
    for f in ('one', 'each'): table('T29', f'c_{f}', t29c, f'pass_{f}', f'wrong_{f}')
    table('P1', 'a', p1c, None, None)

def loss(r, case, ref):
    m = re.search(r'^loop runs (\w+) missing (\w+)', r.log, re.M)
    if not r.ended or not m: return 'broken', ''
    if r.fact('loop failed'): return 'invalid', ''
    # T15: another task must hold the library, or every program counts as its first thread.
    if 'T15-a' in r.path and 'serving 0000000000000001' not in (r.out('server.log') or ''): return 'invalid', ''
    v = num(m[2]); v -= (v >> 63) << 64
    return 'value', v / num(m[1])

def s0(r, case, ref):
    if case == 'empty': return ('ok' if r.done and (r.out('2.txt') or '').strip() == 'ready' else 'differs'), ''
    if not r.ended: return 'broken', ''
    x = rights(r)
    return ('ok' if r.out('b.txt') == 'from-B\n' and x else 'differs'), f'umask {x[0]:03o}, bits {x[1]:x}' if x else ''

asked, RUNS = {}, 0       # what the campaign was told to run
if text(f'{root}/cases.tsv'):
    for l in text(f'{root}/cases.tsv').rstrip('\n').split('\n')[1:]: l = l.split('\t'); asked[l[0], l[1]] = l[4]
    RUNS = int(re.search(r'^cases .* runs (\d+)', text(f'{root}/campaign.txt'), re.M)[1])
def load(system):
    runs = collections.defaultdict(lambda: collections.defaultdict(list)); d = f'{root}/{system}'
    there = {(m[1], m[2], int(m[3])) for m in (re.fullmatch(r'(\w+)-(\w+)-(\d+)', x) for x in os.listdir(d)) if m}
    for t, c, n in sorted(there | {(t, c, n + 1) for t, c in asked for n in range(RUNS)}):
        r = Run(f'{d}/{t}-{c}-{n}', asked.get((t, c))); r.test = t; runs[t][c].append(r)
    return runs

def combine(rows):
    c = collections.Counter(s for s, _ in rows)
    if not rows: return 'not run'
    if c['differs']: return f"FAIL ({c['differs']} of {len(rows)}" + (f", {c['broken']} crashed" if c['broken'] else '') + (f", {c['invalid']} invalid" if c['invalid'] else '') + ')'
    if c['broken']: return f"INCONCLUSIVE ({c['broken']} of {len(rows)} crashed or did not end)"
    if c['invalid']: return f"INVALID ({c['invalid']} of {len(rows)})"
    return f'pass ({len(rows)} of {len(rows)})'

def part(rule, p): return lambda r, case, ref: rule(r, case, ref, p)
RULES = [('T01a', 'T01', 'a', t01), ('T01b', 'T01', 'b', t01), ('T02', 'T02', 'a', t02), ('T03a', 'T03', 'a', t03a), ('T03b', 'T03', 'a', t03b),
         ('T04', 'T04', 'a', t04), ('T11', 'T11', 'a', t11), *((f'T12, {p}', 'T12', 'a', part(t12, p)) for p in ('directory', 'variable')), *((f'T14, {p}', 'T14', 'a', part(t14, p)) for p in ('parent', 'result', 'child'))]
# test, its rule, and which "must pass" and "wrong case" belong to a subject
SECOND = [('T01c', t01c, ''), ('T07', part(t07, 'isolation'), 'isolation'), ('T07', part(t07, 'continuation'), 'continuation'), ('T08', t08, ''), ('T17', t17, ''), ('T18', t18, '')]
def control(cases, kind, case):
    form = case.split('_')[-1]
    if case[1:2] == 's' and f'{kind}s_{form}' in cases: return f'{kind}s_{form}'      # T07 with a stream
    return f'{kind}_{form}' if f'{kind}_{form}' in cases else kind if kind in cases else None
for system in sorted(d for d in os.listdir(root) if os.path.isdir(f'{root}/{d}')):
    runs = load(system); print(f'== {system}')
    lost = [f'{t}-{c}-{r.n}' for t in runs for c in runs[t] for r in runs[t][c] if r.missing]
    if lost: print(f'MISSING, {len(lost)} runs that were asked for, counted as crashed: ' + ', '.join(lost))
    if not asked: print('no table of cases with these records: missing runs cannot be noticed')
    def rows(rule, test, case): return [safe(rule)(r, case, runs[test]) for r in runs[test][case]]
    def facts(rs):
        return ' | '.join(f'{n}x {f}' if n > 1 else str(f) for f, n in collections.Counter(f for _, f in rs).items())
    ok = True
    for case in list(runs['S0']):
        v = combine(rows(s0, 'S0', case)); ok &= v.startswith('pass'); print(f'S0 {case}: {v}  {facts(rows(s0, "S0", case))}')
    if not runs['S0']: print('S0 not in this campaign: take it from one with the same programs and systems')
    elif not ok: print('S0 FAILED: no verdicts'); continue
    for name, test, case, rule in RULES:
        if not runs[test][case]: continue
        rs = rows(rule, test, case); v = combine(rs)
        # B can get the handle of A again and then writes to the right file by accident. T01c excludes that.
        if name == 'T01b' and v.startswith('pass'): v = 'INCONCLUSIVE, right but perhaps by accident' + v[4:]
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
    for test, rule, what in SECOND:
        for case in sorted(c for c in runs[test] if not c.startswith(('pass', 'wrong')) and c[0] not in 'wx'):
            rs = rows(rule, test, case); v = combine(rs); p, w = control(runs[test], 'pass', case), control(runs[test], 'wrong', case)
            good = not p or combine(rows(rule, test, p)).startswith('pass')
            seen = bool(w) and all(s == 'differs' for s, _ in rows(rule, test, w))
            note = '' if good and seen else 'INCONCLUSIVE, controls: ' + ('' if good else f'{p} {combine(rows(rule, test, p))} {facts(rows(rule, test, p))} ') + ('' if seen else f'{w} not reported ')
            if what == 'continuation' and case[0] not in 'ap': print(f'{test} {case}, {what}: open, reported: {facts(rs)}'); continue
            print(f'{title(test, case, what)}: {note}{v}\n    {facts(rs)}')
            rec = collections.Counter(r.record for r in runs[test][case] if r.record)
            if rec: print('    record, not judged: ' + ', '.join(f'{k} ({n})' for k, n in rec.items()))
    third(runs); fourth(runs); complement(runs)
    for case in runs['I1']:     # the instrument: every record of four writers, once and whole
        x = []
        for r in runs['I1'][case]:
            want = collections.Counter(f'line {w} {i:016X} end' for w in 'abcd' for i in range(200)); got = collections.Counter(l if l[:4] != 'line' else l[:7] + l[7:23].upper() + l[23:] for l in r.prog.split('\n') if l)
            x.append(('broken', 'did not end') if not r.done else ('ok', 'all records whole') if got == want else ('differs', 'records lost or damaged'))
        print(f"I1 {case}: {combine(x)}   {facts(x)}; " + ('expected: pass' if case == 'locked' else 'expected: FAIL in every run'))
    if runs['T10']['b']:
        rs, p, w = (rows(t08, 'T10', c) for c in ('b', 'pass_b', 'wrong_b')); good = combine(p); seen = bool(w) and all(x == 'differs' for x, _ in w)
        there = all(r.fact('loaded after-A') == 1 and 'end N' in r.prog for r in runs['T10']['b'])
        note = '' if good.startswith('pass') and seen and there else f"INCONCLUSIVE, controls: must pass {good}, wrong case {'reported' if seen else 'NOT reported'}, situation {'arose' if there else 'DID NOT ARISE'}; "
        print(f"T10 b, library: {note}{combine(rs)}\n    {facts(rs)}")
    for test in ('T15', 'T16'):
        for case in runs[test]:
            v = [f if s == 'value' else s for s, f in rows(loss, test, case)]
            print(f"{test} {case}: reported, bytes for each program: {', '.join(x if isinstance(x, str) else f'{x:.0f}' for x in v)}")
