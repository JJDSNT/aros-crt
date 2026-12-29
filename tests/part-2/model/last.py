#!/usr/bin/env python3
# Original project material, MIT licence. Who gives back the code and the libraries of a program that left by Exit() while
# threads of it go on? All interleavings of the main part, up to 3 threads (each may make another one), one step at a time.
# usage: last.py. A step marked "code" is carried out in the program's code: that must still be loaded. Sequential consistency is assumed.
from collections import Counter
def explore(variant, first, extra):
    # state: users, loaded, open, taken (who holds the code: 'shell' or 'pthread'), extra threads still to be made, positions
    seen, bad, ends = set(), Counter(), Counter()
    stack = [(1 + first, 1, 1, 'shell', extra, 'look', ('work',) * first)]
    while stack:
        s = stack.pop()
        if s in seen: continue
        seen.add(s)
        users, loaded, opened, code, more, m, ts = s
        def go(users=users, loaded=loaded, opened=opened, code=code, more=more, m=m, ts=ts): stack.append((users, loaded, opened, code, more, m, ts))
        def put(i, p): return ts[:i] + (p,) + ts[i + 1:]
        if m == 'gone' and all(t == 'gone' for t in ts):
            ends[('code back' if not loaded else 'CODE STAYS') + ', ' + ('libraries back' if not opened else 'LIBRARIES STAY')] += 1; continue
        # the main part, after Exit()
        incode = {'look', 'take', 'inside', 'tail', 'close', 'closelast'}
        if m in incode and not loaded: bad['main part runs in code that is gone'] += 1; continue
        if m == 'look': go(m='close' if users == 1 else ('take' if variant != 'nothing' else 'close'))
        elif m == 'close':
            if not opened: bad['libraries closed twice'] += 1
            go(opened=0, m='shell')
        elif m == 'take':
            if variant == 'veto': go(m='shell')
            else: go(code='pthread', m='inside' if variant == 'inside' else 'lower')
        elif m == 'inside': go(users=users - 1, m='tail' if users > 1 else 'closelast')     # lowered by the code itself
        elif m == 'tail': go(m='shell')
        elif m == 'lower': go(users=users - 1, m='shell' if users > 1 else 'closelast')      # lowered by dos.library
        elif m == 'closelast':
            if not opened: bad['libraries closed twice'] += 1
            go(opened=0, code='shell', m='shell')
        elif m == 'shell': go(loaded=0 if code == 'shell' else loaded, m='gone')
        # the threads
        for i, t in enumerate(ts):
            if t in ('work', 'inside', 'tail', 'closelast') and not loaded: bad['a thread runs in code that is gone'] += 1; continue
            if t == 'work':
                if not opened: bad['a thread works with closed libraries'] += 1; continue
                go(ts=put(i, 'inside' if variant == 'inside' else 'lower'))
                if more: go(users=users + 1, more=more - 1, ts=ts + ('work',))
            elif t == 'inside': go(users=users - 1, ts=put(i, 'tail' if users > 1 else 'closelast'))
            elif t == 'tail': go(ts=put(i, 'gone'))
            elif t == 'lower': go(users=users - 1, ts=put(i, 'gone' if users > 1 or variant in ('veto', 'nothing') else 'closelast'))
            elif t == 'closelast':
                if not opened: bad['libraries closed twice'] += 1
                go(opened=0, ts=put(i, 'unload'))
            elif t == 'unload': go(loaded=0 if code == 'pthread' else loaded, ts=put(i, 'gone'))
    return len(seen), bad, ends
names = {'nothing': 'close at Exit(), do not ask for threads (part 2)', 'veto': 'libpthread says no, nothing else (first form)',
         'inside': 'libpthread counts, and lowers the count itself', 'dos': 'libpthread counts, dos.library lowers the count'}
for v, n in names.items():
    states, bad, ends = 0, Counter(), Counter()
    for first in (0, 1, 2, 3):
        for extra in (0, 1):
            a, b, c = explore(v, first, extra); states += a; bad += b; ends += c
    print(f'{n}: {states} states'); [print(f'    BAD  {k}: {x}') for k, x in sorted(bad.items())]; [print(f'    end  {k}: {x}') for k, x in sorted(ends.items())]
