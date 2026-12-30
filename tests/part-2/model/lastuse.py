#!/usr/bin/env python3
"""Paper that computes: when is the name of a program over, and who can take its record? No AROS. docs/room-and-last-use.md

One program, two threads, made by the program or by each other; each returns or is removed (RemTask()) at any moment.
  return  the name is over when the program returns                          (TNA_RUNENDS today)
  count   libpthread counts: more before the process is made, less when it leaves; a thread says its name itself, at its start.
          Who is removed is only counted off if his record says so           (tp_Users today)
  task    who makes the thread gives it the name, before it lets it run; over when no task has the name. Nothing is counted
The record: when who has it leaves and others go on, one of them takes it. Has he room? One place for each library, as many as
there were at his birth. Libraries are loaded and unloaded at any moment, places are used again, lowest first.
"""
import sys
NO, MAKING, UNNAMED, IN, OUT = range(5)
# state: main, main's end was seen, threads ((state, maker, room),..), count, told, who has the record, libs, loads
# lib: (place, older than the program?, held by the program?)
def used(m, t): return m == IN or any(x[0] in (MAKING, UNNAMED, IN) for x in t)
def busy(t, who): return any(x[0] == MAKING and x[1] == who for x in t)
def places(libs): return max([l[0] for l in libs], default=-1) + 1

def run(rule, small=False):
    start = [(IN, ((NO, None, 0),) * 2, 1, 0, 'm', libs, 0) for libs in ((), ((0, 1, 0),), ((0, 1, 0), (1, 1, 0)), ((1, 1, 0),))]
    seen, todo, bad = {s: None for s in start}, list(start), {}
    def note(kind, s, what): bad.setdefault(kind, (s, what))
    for s in todo:
        m, t, count, told, rec, libs, loads = s
        out = []
        def leave(who, how):
            """who: 'm' or number of a thread. how: returns, removed"""
            nm, nt, c = m, list(t), count
            if who == 'm': nm = OUT; seen_ = how == 'returns'
            else: seen_ = t[who][0] == IN; nt[who] = (OUT,) + t[who][1:]
            nt = tuple(nt)
            if rule == 'return': over = who == 'm'
            elif rule == 'count':
                if seen_: c -= 1
                over = seen_ and c == 0
            else: over = not used(nm, nt)
            n, r = told + over, rec
            what = '%s %s' % ('program' if who == 'm' else 'thread %d' % who, how)
            if over and used(nm, nt): note('over too early', s, what)
            if n > 1: note('over twice', s, what)
            if not used(nm, nt) and not n: note('never over', s, what)
            if rec == who and used(nm, nt) and not n:
                heirs = [i for i in (0, 1) if nt[i][0] == IN]
                if not heirs: note('nobody known who could take the record', s, what); r = None
                else:
                    need = max([l[0] + 1 for l in libs if l[1] and l[2]], default=0)
                    for i in heirs:
                        if nt[i][2] < need: note('no room for the record', s, what)
                    r = heirs[0]
            out.append((what, (nm, nt, c, min(n, 2), r, libs, loads)))
        who_in = (['m'] if m == IN else []) + [i for i in (0, 1) if t[i][0] == IN]
        for w in who_in:
            if busy(t, w): continue
            leave(w, 'returns'); leave(w, 'removed')
            for i in (0, 1):
                if t[i][0] == NO:
                    nt = list(t); nt[i] = (MAKING, w, 0)
                    out.append(('%s begins to make thread %d' % ('program' if w == 'm' else 'thread %d' % w, i), (m, tuple(nt), count + 1, told, rec, libs, loads)))
                    break
        for i in (0, 1):
            nt = list(t)
            if t[i][0] == MAKING:
                nt[i] = (IN if rule == 'task' else UNNAMED, t[i][1], 0 if small else places(libs))
                out.append(('thread %d is there' % i, (m, tuple(nt), count, told, rec, libs, loads)))
            if t[i][0] == UNNAMED:
                nt[i] = (IN,) + t[i][1:]
                out.append(('thread %d says its name' % i, (m, tuple(nt), count, told, rec, libs, loads)))
                leave(i, 'removed')
        if used(m, t):
            if loads < 2:
                p = next(p for p in range(9) if all(l[0] != p for l in libs))
                out.append(('a library is loaded', (m, t, count, told, rec, tuple(sorted(libs + ((p, 0, 0),))), loads + 1)))
            for l in libs:
                rest = tuple(x for x in libs if x != l)
                if not l[2]:
                    out.append(('a library goes', (m, t, count, told, rec, rest, loads)))
                    if who_in: out.append(('it opens a library', (m, t, count, told, rec, tuple(sorted(rest + ((l[0], l[1], 1),))), loads)))
        for what, n in out:
            if n not in seen: seen[n] = (s, what); todo.append(n)
    def path(e):
        s, names = e[0], [e[1]]
        while seen[s]: s, x = seen[s]; names.append(x)
        return '; '.join(reversed(names))
    return len(seen), {k: path(v) for k, v in bad.items()}

for rule, small in (('return', 0), ('count', 0), ('task', 0), ('task', 1)):
    n, bad = run(rule, small)
    print('%-7s %-28s %6d states  %s' % (rule, 'planted fault: no room' if small else '', n, '' if bad else 'nothing wrong'))
    for k, p in sorted(bad.items()): print('    %s\n        %s' % (k, p))
