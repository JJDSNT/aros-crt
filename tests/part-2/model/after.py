# Original project material, MIT licence. A block that a library gave, and the end of that library. All histories of one library with two programs. usage: python3 -I after.py LENGTH
# A program: a number of its own; "c": it uses the C library itself. Who has the library open may be given blocks. The library can be unloaded when nobody has it open. The question at the end of each step: is a block still there that somebody was given, who lives?
# Contracts: G1 while he has it open. U: unchanged AROS: goes to the memory of who loaded it, if that uses the C library. A: the same by a note in stdc, for whoever loaded it with or without a pool of its own (A'), H1: everybody who ever opened it.
import sys
from collections import Counter
N=int(sys.argv[1]) if len(sys.argv)>1 else 8
P=(('A',True),('B',False))
lost,kept,wrong,rows=Counter(),Counter(),Counter(),0
def survives(rule,loader,openers,alive,p):
    if rule=='G1': return False
    if rule=='G2': return loader in alive and dict(P)[loader]
    if rule=='G2+': return loader in alive
    if rule=='H1': return bool(openers&alive)
    if rule=='all': return bool(alive)
R=('G1','G2','G2+','H1','all')
def walk(n,alive,open_,loader,openers,has,gone,h):
    # gone: after the unloading: (holder, loader, openers) of blocks that were out
    global rows
    rows+=1
    for who,l,o in gone:
        for r in R:
            k=survives(r,l,o,alive,who)
            if who in alive: (kept if k else lost)[r]+=1
            if k and not (o&alive): wrong[r]+=1
    if n==0: return
    for p,_ in P:
        if p not in alive: continue
        if p not in open_: walk(n-1,alive,open_|{p},loader or p,openers|{p},has,gone,h)
        else:
            walk(n-1,alive,open_-{p},loader,openers,has,gone,h)
            if p not in has: walk(n-1,alive,open_,loader,openers,has|{p},gone,h)
        if p not in open_: walk(n-1,alive-{p},open_,loader,openers,has-{p},frozenset(g for g in gone if g[0]!=p) if False else gone,h)
    if loader and not open_:
        walk(n-1,alive,open_,None,frozenset(),frozenset(),gone|frozenset((w,loader,openers) for w in has),h)
walk(N,frozenset('AB'),frozenset(),None,frozenset(),frozenset(),frozenset(),())
print(f"{rows} states; blocks given, library unloaded, asked at each step")
print(f"{'':4} {'there for who has it':>21} {'gone though he lives':>21} {'kept, no opener lives':>22}")
for r in R: print(f"{r:4} {kept[r]:21} {lost[r]:21} {wrong[r]:22}")
