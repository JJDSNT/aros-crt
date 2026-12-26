"""Cases for the look at several processors: rule, not choice. MIT licence.
Every case in which two programs or two threads of the suite are at work at once:
two guest commands at the same time, a step with signal=/await=, or a program
linked with threads. Left out by name: T05, T06, T11 (data races in the tests
themselves), T16, T15, T30 (memory of the whole system is measured, one program).
usage: pick.py > cases.tsv ; each case gets 'anycpu' in front."""
import os,re,sys
h=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','qualification')
out=set(('T05','T06','T11','T15','T16','T30'))
threads=re.compile(r'\b(t19|t20r?|t21r?|t28|p1|c6|t22|quset\w*|qthr\w*)\b')
first=True; rows=[]; hit=set()
for f in ('cases.tsv','cases-third.tsv','cases-fourth.tsv','cases-complement.tsv'):
    for i,l in enumerate(open(os.path.join(h,f))):
        l=l.rstrip('\n'); c=l.split('\t')
        if i==0:
            if first: print(l); first=False
            continue
        if c[0] in out: continue
        text=c[4]
        for s in re.findall(r'C:(\S+\.(?:step|shell))',l):
            p=os.path.join(h,'scripts',s)
            if os.path.exists(p): text+=' '+open(p).read()
        n=len(re.findall(r'qdriver',c[4]))
        if n>1 or re.search(r'(signal|await|thread)=|^(signal|await) ',text,re.M) or re.search(r'\bRun\b',text) or threads.search(text):
            hit.add(c[0])
        rows.append(c)
for c in rows:      # with a case, its whole test: the judge needs the controls
    if c[0] in hit or c[0]=='S0':
        c[4]=c[4].replace('Wait 8 | ','Wait 8 | anycpu | ',1) if 'Wait 8 | ' in c[4] else 'anycpu | '+c[4]
        print('\t'.join(c))
