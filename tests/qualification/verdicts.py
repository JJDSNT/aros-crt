# verdicts.py FILE_A SECTION_A FILE_B SECTION_B : compares the judged lines of two systems, each taken from its own section
import re,sys
def sec(f,s):
    out=[];on=False
    for l in open(f,errors='replace'):
        if l.startswith('== '): on=l.split()[1].endswith('+'+s)
        elif on: out.append(l.rstrip())
    assert out,(f,s,'no such section'); return out
def split(L):
    d={};k=None
    for l in L:
        if re.match(r'\S.*?: ',l): k,v=l.split(': ',1); d[k]=[v]
        elif k: d[k].append(l.strip())
    return d
a,b=split(sec(*sys.argv[1:3])),split(sec(*sys.argv[3:5])); n=0
print(sys.argv[2],len(a),'cases;',sys.argv[4],len(b),'cases')
for k in sorted(set(a)|set(b)):
    x,y=a.get(k,['absent']),b.get(k,['absent'])
    if re.sub(r'\d+','N',x[0])!=re.sub(r'\d+','N',y[0]) or x[0].split()[0]!=y[0].split()[0]: n+=1; print(' DIFFERS',k,'|',x[0],'|',y[0]); print('      ',x[1:4],'\n      ',y[1:4])
print(n,'verdicts differ')
