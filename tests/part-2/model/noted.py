#!/usr/bin/env python3
# Original project material, MIT licence. The initiative of 1996-98 carried on: what a program has put on record, and who may give it back, when?
# All histories of up to LENGTH events of one program run in a Shell's task, with one thread, one other party, two things of the same kind:
#   N  taken and put on record (by the startup code, the C library, or a program that asks for it)     U  taken by a classic call, on nobody's record
# usage: noted.py [LENGTH]
import sys
from collections import Counter
from itertools import product
LENGTH = int(sys.argv[1]) if len(sys.argv) > 1 else 7
EVENTS = ['takeN', 'takeU', 'freeN', 'freeU', 'giveN', 'giveU', 'thread', 'threadends', 'return', 'exit', 'removed']
# policy: what is recovered, and when. all: also what is on nobody's record.  forced: by a component that stays, if the program was removed; exit: after Exit()
# wait: not before the last thread.  given: giving away takes the thing off the record.  stopped: a removed program does nothing more when it is recovered
def P(name, **k): d = dict(all=0, forced=0, exit=0, wait=0, given=0, stopped=1); d.update(k); return name, d
POLICIES = [P('AROS and classic: nobody'), P('1998 as it was: at the program\'s own end only'),
    P('+ after Exit()', exit=1), P('+ after Exit(), when the last thread has gone', exit=1, wait=1),
    P('+ forced, at once', exit=1, forced=1), P('+ forced, after the last thread', exit=1, forced=1, wait=1),
    P('+ and "given" is said', exit=1, forced=1, wait=1, given=1), P('the same, but before it has stopped', exit=1, forced=1, wait=1, given=1, stopped=0),
    P('everything of the task, no record needed', exit=1, forced=1, wait=1, given=1, all=1)]
def play(h, name, p):
    """what goes wrong in this history"""
    bad = set(); have = {}; thread = False; over = None
    notes = name != 'AROS and classic: nobody'
    def recover(kind):
        for t in list(have):
            if t == 'U' and not p['all']: continue
            if have[t] == 'given':
                if t == 'N' and p['given']: continue                       # taken off the record
                bad.add('taken from whom it was given to'); del have[t]; continue   # nobody told a classic call that it is given
            if thread: bad.add('taken while a thread uses it')
            del have[t]
    pending = False
    for e in h:
        if e[:4] == 'take':
            if over or e[4] in have: return None
            have[e[4]] = 'own'
        elif e[:4] == 'free':
            if over or have.get(e[4]) != 'own': return None
            del have[e[4]]
        elif e[:4] == 'give':
            if over or have.get(e[4]) != 'own': return None
            have[e[4]] = 'given'
        elif e == 'thread':
            if over or thread: return None
            thread = True
        elif e == 'threadends':
            if not thread: return None
            thread = False
            if pending: recover(over); pending = False
        else:
            if over: return None
            over = e
            if e == 'return':
                if thread: return None                                    # an ordinary end waits for its threads
                if notes: recover(e)
            elif (e == 'exit' and p['exit']) or (e == 'removed' and p['forced']):
                if e == 'removed' and not p['stopped']: bad.add('taken while the program still runs')
                if thread and p['wait']: pending = True
                else: recover(e)
    if not over or thread: return None
    for t, s in have.items():
        if s == 'own': bad.add(f'stays for good: on record, after {over}' if t == 'N' else f'stays, not on record (classic contract)')
    return bad
total = 0; res = {n: Counter() for n, _ in POLICIES}
for n in range(1, LENGTH + 1):
    for h in product(EVENTS, repeat=n):
        if play(h, *POLICIES[0]) is None: continue
        total += 1
        for name, p in POLICIES:
            for b in play(h, name, p): res[name][b] += 1
print(f'{total} histories of up to {LENGTH} events that have an end')
for name, _ in POLICIES: print(name); [print(f'    {k}: {v}') for k, v in sorted(res[name].items())]
