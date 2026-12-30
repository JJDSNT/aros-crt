#!/usr/bin/env python3
"""Paper that computes: who may hold a block of library L, in every order of events. No AROS. docs/relations-on-paper.md

Programs A, B. Library M (as png) uses library L (as z1). M opens L in one of three ways:
  self    once, in its own name, until it is unloaded
  client  at each opening of M, in the name of who opens M; closed with it
  hand    at the first call, with OpenLibrary() in a client's call: noted for the client, kept by M until it is unloaded
Rules under test: when does a block of L go?
  asker   with who asked            (a base for each client, today)
  library with the library only     (one C library for a module, nothing said)
  opened  nobody who opened L lives, and L is unloaded or has said "not for me"
  count   as opened; while L is loaded, also only if nobody has it open (exec's count)
"""
import sys
PROGS = 'AB'
LOADS = 2          # times each library may be loaded
BLOCKS = 1         # no rule looks at another block, so one is enough

# state: alive (per program 0 unborn/alive, 1 over), M instance, L instance, opens, noted, blocks
# opens: sorted tuple of (who, lib, key)   who has it open now: key = who closes it
# noted: frozenset (owner, L instance)     the relation "opened"
# blocks: tuple of (L instance, asker, via M?, said, there?)
START = ((0, 0), (0, 0), (0, 0), (), frozenset(), ())   # M, L = (number of loadings, loaded?)

def successors(s, mode, forget):
    over, M, L, opens, noted, blocks = s
    out = []
    def count(lib, o): return sum(1 for x in o if x[1] == lib)
    def openL(L, o, noted, who, key):
        if not L[1]:
            if L[0] == LOADS: return None
            L = (L[0] + 1, 1)
        return L, o + ((who, 'L', key),), noted | {(who, L[0])}
    for i, p in enumerate(PROGS):
        if over[i]: continue
        if not any(x[2] == p and x[0] == p and x[1] == 'L' for x in opens):         # opens L itself
            r = openL(L, opens, noted, p, p)
            if r: out.append((p + ' opens L', (over, M, r[0], r[1], r[2], blocks)))
        if not any(x[0] == p and x[1] == 'M' for x in opens):                       # opens M
            m, l, o, n, ok = M, L, opens, noted, True
            if not m[1]:
                if m[0] == LOADS: ok = False
                else:
                    m = (m[0] + 1, 1)
                    if mode == 'self':
                        r = openL(l, o, n, 'M%d' % m[0], 'M')
                        ok = r is not None
                        if ok: l, o, n = r
            if ok and mode == 'client':
                r = openL(l, o, n, p, p + 'viaM')
                ok = r is not None
                if ok: l, o, n = r
            if ok: out.append((p + ' opens M', (over, m, l, o + ((p, 'M', p),), n, blocks)))
        for lib in 'LM':                                                            # closes
            for x in opens:
                if x[:2] == (p, lib) and x[2] == p:
                    o = tuple(y for y in opens if y != x and not (lib == 'M' and y[2] == p + 'viaM'))
                    out.append((p + ' closes ' + lib, (over, M, L, o, noted, blocks)))
        if mode == 'hand' and any(x[0] == p and x[1] == 'M' for x in opens) and not any(x[2] == 'M' for x in opens):
            r = openL(L, opens, noted, p, 'M')                                      # calls, gets nothing: he opens, another asks
            if r: out.append((p + ' calls M, M opens L', (over, M, r[0], r[1], r[2], blocks)))
        if len(blocks) < BLOCKS:                                                    # asks
            for said in (0, 1):
                if any(x == (p, 'L', p) for x in opens):
                    out.append((p + ' asks L' + ' said' * said, (over, M, L, opens, noted, blocks + ((L[0], p, 0, said, 1),))))
                if any(x[0] == p and x[1] == 'M' for x in opens):
                    l, o, n, ok = L, opens, noted, True
                    if mode == 'hand' and not any(x[2] == 'M' for x in o):
                        r = openL(l, o, n, p, 'M')
                        ok = r is not None
                        if ok: l, o, n = r
                    if ok: out.append((p + ' asks M, M asks L' + ' said' * said, (over, M, l, o, n, blocks + ((l[0], p, 1, said, 1),))))
        if forget or not any(x[0] == p and x[2] != 'M' for x in opens):              # ends
            v = tuple(1 if j == i else k for j, k in enumerate(over))
            out.append((p + ' ends', (v, M, L, opens, noted, blocks)))
    if M[1] and not count('M', opens):
        out.append(('M unloaded', (over, (M[0], 0), L, tuple(x for x in opens if x[2] != 'M'), noted, blocks)))
    if L[1] and not count('L', opens):
        out.append(('L unloaded', (over, M, (L[0], 0), opens, noted, blocks)))
    return out

def lives(s, who):
    return not s[0][PROGS.index(who)] if who in PROGS else s[1] == (int(who[1:]), 1)
def openers(s, inst): return [w for w, i in s[4] if i == inst and lives(s, w)]
def loaded(s, inst): return s[2] == (inst, 1)
def h1(s, b): return bool(openers(s, b[0])) or (loaded(s, b[0]) and not b[3])

def goes(rule, s, b):
    if rule == 'asker': return not lives(s, b[1])
    if rule == 'library': return not loaded(s, b[0]) and not openers(s, b[0])
    if openers(s, b[0]) or (loaded(s, b[0]) and not b[3]): return False
    return not (rule == 'count' and loaded(s, b[0]) and any(x[1] == 'L' for x in s[3]))

def run(rule, mode, forget):
    seen, todo, bad = {START: None}, [START], {}
    for s in todo:
        for name, n in successors(s, mode, forget):
            bl = []
            for b in n[5]:
                if b[4] and goes(rule, n, b):
                    if h1(n, b): bad.setdefault('lost to a holder of H1', (s, name))
                    elif mode == 'hand' and n[1][1] and loaded(n, b[0]) and any(x[2] == 'M' for x in n[3]) : bad.setdefault('lost to M, which has L open', (s, name))
                    elif lives(n, b[1]): bad.setdefault('lost to who asked, through M', (s, name))
                    b = b[:4] + (0,)
                elif b[4] and not h1(n, b):
                    bad.setdefault('stays with no holder of H1' + (', L still open' if any(x[1] == 'L' for x in n[3]) else ''), (s, name))
                bl.append(b)
            n = n[:3] + (tuple(sorted(n[3])), n[4], tuple(bl))
            if n not in seen: seen[n] = (s, name); todo.append(n)
    def path(e):
        s, names = e[0], [e[1]]
        while seen[s]: s, x = seen[s]; names.append(x)
        return '; '.join(reversed(names))
    return len(seen), {k: path(v) for k, v in bad.items()}

def circle():
    """X (posixc) and Y (usergroup): Y opens X when it is loaded. X opens Y for itself, or for the program that asks."""
    for how in ('itself', 'program'):
        x, y = {'P'}, {'X' if how == 'itself' else 'P'}
        x.add('Y'); x.discard('P')
        if how == 'program': y.discard('P')         # closed at the program's end
        for _ in range(3):
            if not y: x.discard('Y')
            if not x: y.discard('X')
        print('circle, X opens Y for %-8s X %s, Y %s' % (how + ':', 'goes' if not x else 'stays for ever', 'goes' if not y else 'stays for ever'))

if __name__ == '__main__':
    for mode in sys.argv[1:] or ('client', 'self', 'hand'):
        for rule in ('asker', 'library', 'opened', 'count'):
            for forget in (0, 1):
                n, bad = run(rule, mode, forget)
                sys.stdout.flush(); print('M opens L: %-6s rule: %-7s %-14s %6d states  %s' % (mode, rule, 'may not close' if forget else 'closes', n, 'nothing wrong' if not bad else ''))
                for k, p in sorted(bad.items()): print('    %s\n        %s' % (k, p))
    if not sys.argv[1:]: circle()
