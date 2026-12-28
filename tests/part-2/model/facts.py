#!/usr/bin/env python3
"""Original project material, MIT licence. Which FACTS does each failure of issue 2100 need to be known, whoever knows them and wherever that stands?
No solution is assumed: every set of facts is tried against every history up to N events. One Shell, programs one after another in its task, one library L that keeps
its C library, one thread that L makes. A 'base' is an instance of the C library: heap, streams, errno. Facts:
 R  one run of a program is told from the next (known to dos)            E  the end of a run is told, Exit() too: what is noted for it is closed (dos)
 M  what a library opens in its SET-UP is noted for the library (lddemon) C  the same in a CALL (only the library's code, or whoever generates its entry)
 T  a new task is told for whom it works (who makes it)                   X  the end of a task is told: what is noted for it is closed (exec)
And one way that asks for no fact: O  each opening makes a base of its own, and who opened it keeps the address himself (norootrellibs; per opener).
Without a fact, things are noted for the task that runs, as in AROS today and in 1997. A model: it shows what follows from what, not what AROS does.
usage: facts.py [events, 7]"""
import sys, itertools
N = int(sys.argv[1]) if len(sys.argv) > 1 else 7
NAMES = ['stale', 'resident', 'incall', 'thread', 'left', 'left2', 'gone']
COST = 'apart'
TEXT = {'stale': "a program gets the base of an earlier program", 'resident': "a library uses, from its set-up, a base that is gone or an ended program's",
        'incall': "the same, opened in a call", 'thread': "a thread of the library does not find the library's base", 'left': "Exit(): something left after Shell and library are gone",
        'left2': "Exit(): something left when the next program starts",
        'gone': "of the second and third: the base is even FREED while the library uses it"}
def run(F, h):
    """play history h with facts F; return the set of failures, or None if h is no history"""
    bases = {}; nb = 0; r = 0; live = False; L = None; loads = 0; bad = set(); shell = True; oL = set()  # oL: runs that have L open
    ended = set(); exited = False
    def party(): return ('run', r) if 'R' in F else ('task',)
    def opencrt(p, maker):
        nonlocal nb
        for i, b in bases.items():
            if 'O' not in F and b['p'] == p: b['refs'].append(maker); return i
        nb += 1; bases[nb] = {'p': p, 'refs': [maker], 'made': maker[1] if maker[0] == 'P' else r}; return nb
    def drop(i, maker):
        if i in bases and maker in bases[i]['refs']:
            bases[i]['refs'].remove(maker)
            if not bases[i]['refs']: del bases[i]
    def endparty(p):
        if 'O' in F: return                                    # nobody knows for whom a base was opened
        for i in [i for i, b in bases.items() if b['p'] == p]: del bases[i]
    def sound(i, p): return i in bases and ('O' in F or bases[i]['p'][0] == 'mod' or bases[i]['made'] not in ended)
    for e in h:
        if e == 'p':
            if live or not shell: return None
            if exited and (oL or any(b['p'][0] != 'mod' and b['made'] in ended and ('P', b['made']) in b['refs'] for b in bases.values())): bad.add('left2')
            r += 1; live = True; mine = opencrt(party(), ('P', r))
            if bases[mine]['made'] != r: bad.add('stale')
        elif e == 'o':
            if not live or r in oL: return None
            if L is None:
                loads += 1; L = {'n': loads, 'call': None}; L['set'] = opencrt(('mod', loads) if 'M' in F else party(), ('L', loads))
            oL.add(r)
        elif e in 'ckuh':
            if not live or r not in oL: return None
            if e == 'c' and not sound(L['set'], None): bad.add('resident')
            if e == 'c' and L['set'] != mine: bad.add(COST)
            if e == 'c' and L['set'] not in bases or e == 'u' and L['call'] is not None and L['call'] not in bases: bad.add('gone')
            if e == 'k':
                if L['call'] is not None: return None
                L['call'] = opencrt(('mod', L['n']) if 'C' in F else party(), ('Lc', L['n']))
            if e == 'u':
                if L['call'] is None: return None
                if not sound(L['call'], None): bad.add('incall')
            if e == 'h':   # the thread looks for the base that L uses: found only if it is told that it works for L, and L has an identity of its own
                want = bases.get(L['set'], {}).get('p'); has = (('mod', L['n']) if 'C' in F else party()) if 'T' in F else ('task2',)
                if 'O' not in F and has != want: bad.add('thread')
        elif e in 'nx':
            if not live: return None
            live = False; ended.add(r)
            if e == 'n': drop(mine, ('P', r)); oL.discard(r)
            else:
                exited = True
                if 'E' in F: oL.discard(r); drop(mine, ('P', r))
            if 'E' in F and 'R' in F: endparty(('run', r))          # what is noted for the run ends with it, whoever really opened it
        elif e == 'U':
            if L is None or oL: return None
            drop(L['set'], ('L', L['n']))
            if L['call'] is not None: drop(L['call'], ('Lc', L['n']))
            L = None
        elif e == 'S':
            if live or not shell: return None
            shell = False
            if 'X' in F:
                oL.clear()
                for i in [i for i, b in bases.items() if 'O' not in F and b['p'][0] in ('run', 'task')]: del bases[i]
    if not shell and L is None and bases: bad.add('left')
    if not shell and oL: bad.add('left')
    return bad
hist = []
def grow(h):
    if run(frozenset(), h) is None: return
    hist.append(h)
    if len(h) < N:
        for e in 'pockuhnxUS': grow(h + e)
# which histories exist does depend on the facts (unloading): take every string valid for the richest or the poorest set
seen = set()
def grow2(h, F):
    if h and run(F, h) is None: return
    seen.add(h)
    if len(h) < N:
        for e in 'pockuhnxUS': grow2(h + e, F)
grow2('', frozenset()); grow2('', frozenset('REMCTX'))
sets = [frozenset(c) for k in range(7) for c in itertools.combinations('REMCTX', k) if not ('E' in c and 'R' not in c)]
sets += [frozenset('O'), frozenset('ORE')]
res = {}
for F in sets:
    cnt = dict.fromkeys(NAMES + [COST], 0); ex = {}
    for h in seen:
        b = run(F, h)
        for f in b or (): cnt[f] += 1; ex[f] = min(ex.get(f, h), h, key=lambda s: (len(s), s))
    res[F] = (cnt, ex)
print(f"{len(seen)} histories of up to {N} events, {len(sets)} sets of facts\np program starts, o opens L, c L works, k L opens its C library in a call, u uses that, h L makes a thread, n returns, x Exit(), U L unloaded, S Shell ends\n")
print("1. the smallest sets of facts without that failure")
for f in NAMES:
    ok = [F for F in sets if 'O' not in F and res[F][0][f] == 0]; mi = [F for F in ok if not any(G < F for G in ok)]
    print(f"   {TEXT[f]:76} {' or '.join(''.join(x for x in 'REMCTX' if x in F) or '-' for F in mi) or 'none of them'}   (without facts: {res[frozenset()][1].get(f, '-')})")
ok = [F for F in sets if 'O' not in F and not any(res[F][0][f] for f in NAMES)]
print("   none of these failures:", ' or '.join(''.join(x for x in 'REMCTX' if x in F) for F in ok if not any(G < F for G in ok)) or 'no set')
print("\n2. what each step alone leaves\n   %-46s" % 'facts', ''.join('%10s' % f for f in NAMES + [COST]))
for label, F in (('nothing: noted for the task that runs', ''), ('X: exec tells the end of a task', 'X'), ('XT: exec, and who made the task', 'XT'), ('R: dos names the run', 'R'), ('REX: dos names it and tells its end', 'REX'),
                 ('MC: libraries have an identity, runs do not', 'MC'), ('RMC: both, nobody tells an end', 'RMC'), ('REMX', 'REMX'), ('REMCX', 'REMCX'), ('REMCTX: all', 'REMCTX'), ('O: a base for each opening, no fact', 'O'), ('O, and dos tells the end of a run', 'ORE')):
    print('   %-46s' % label, ''.join('%10d' % res[frozenset(F)][0][f] for f in NAMES + [COST]))
print("   apart: L works for a program with another base than the program's: no common heap, files, errno. A cost and no failure")
print("\n3. a step that makes something worse, alone"); 
for F in [F for F in sets if 'O' not in F]:
    for x in 'REMCTX':
        G = F | {x}
        if x not in F and G in res:
            for f in NAMES:
                if res[F][0][f] == 0 < res[G][0][f]: print(f"   {''.join(k for k in 'REMCTX' if k in F) or '-':7} + {x}: {f} appears, {res[G][1][f]}")
