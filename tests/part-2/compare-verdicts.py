import sys,re
def sec(f,s):
    out={};on=False
    for l in open(f,errors='replace'):
        m=re.match(r'== (\S+)',l)
        if m: on=m.group(1)=='5e07+close1+'+s; continue
        if on and re.match(r'\S.*: ',l) and not l[0]==' ':
            k,v=l.rstrip().split(': ',1); w=re.match(r'[A-Za-z ]+',v).group(0).strip(); out[k]=(re.split(r',| \(',v)[0],v)
    return out
fa,sa,fb,sb=sys.argv[1:]
a,b=sec(fa,sa),sec(fb,sb); d=0
for k in sorted(set(a)|set(b)):
    x,y=a.get(k),b.get(k)
    if not x or not y or x[0]!=y[0]: d+=1; print(f'  {k}: {x and x[1][:80]} -> {y and y[1][:80]}')
print(f'{sa} {len(a)} lines, {sb} {len(b)}; {d} differ')
