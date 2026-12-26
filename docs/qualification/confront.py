"""The 106 scenarios of the catalogue against the verdicts of a system.
usage: confront.py VERDICTS_DIR SYSTEM > table.tsv
VERDICTS_DIR: files of judge.py. The class follows from rules, written before the
last run of M.2 was judged; only 'reason' is by hand. MIT licence.

  shown         coverage 'test', every verdict that belongs to it is a pass, in every run
  partial       passes, but coverage is 'part' or 'evidence', or the scenario has a
                stated limit in LIMIT
  insufficient  a verdict fails, or a defect is known by other means (KNOWN)
  open          nothing judged: no test, or no answer is owed yet
'Shown' means: observed on hosted x86_64 with one processor, with test libraries."""
import csv,glob,os,re,sys
here=os.path.dirname(os.path.abspath(__file__))
M={ # scenario: verdicts that belong to it
1:'T01 |T01c',2:'T02',3:'T19|T10 a',8:'T25 e',9:'T25 u',4:'T25 l, dir',5:'T25 l, lock',6:'T25 l, (data|file)|T01 |T01c|T04',7:'T03|T30 [ue]',
36:'T05 [ab]',10:'T10 a',15:'T12|T09 ., (directory|variable)',16:'T12',19:'T09 [ab], (open|closed|ignored|caught|mask|directory|variable|parent)',20:'T09 [ab], (exit|flushed|closed|caught)',21:'T14|T09 a, (open|closed)',22:'T14',23:'T09 [cde]',
69:'T24 a',74:'T23 [pn]',102:'T23 [pn]',26:'T20 o, desc',27:'T28|T13 w',28:'T20 o, stream',29:'T20 o, mask',30:'T20 o, exit',31:'T20 o, (locale|random|handler)',41:'T20 r,|T20 r0|T20 QA',
25:'T11|T17 [wx]',37:'T21',38:'T22 [ab]',100:'P1',43:'T08|T10 b|T20 l|T23 c_\\w+, desc',44:'T13|T30 v',45:'T17',46:'T23 c',47:'T07|T08 d',105:'T07 a|T29',
53:'T27 m',54:'T07 [bc]',11:'T26 a',12:'T04',13:'T26 d',60:'T22 b',87:'T22 [bc]',106:'T18',81:'T06',101:'T27 [xq]',14:'T24 b'}
KNOWN={ # known without a verdict of the suite
66:'a block that one client leaves with the library and another takes is lost when the library is unloaded (check h2); no answer was owed before, by the contract it is',
44:'a later client loses the block when the library is unloaded (check h2)',
87:'a number that is used again (slots-and-m.md)',
58:'C++ front, ISSUE-0005',59:'C++ front, ISSUE-0005'}
LIMIT={7:'what clients forget stays while the library stays',44:'later clients in the same way: h2 is lost',105:'select() cannot take such a number',54:'only that nobody else is disturbed is judged',
53:'reported, an assumption',47:'an assumption',46:'an assumption; descriptor and errno only',101:'an assumption',13:'an assumption',60:'an assumption',
81:'the race is rare: not reproduced is not absent',2:'user ids not judged',3:'rand() without srand() is wrong in every program',74:'code shared by several runs cannot be built (G1)',14:'no answer is owed yet',
43:'real library: z1 only',45:'test library only',61:'freetype2 only, by the consequence'}
# Can the answer still change which line is chosen, or its core? By hand, with a reason.
CHOICE={51:'libraries that use each other: the brackets nest; no real group was linked again',61:'a real library without state must hold nobody, now with the brackets',
44:'who holds a block of a library: noted at allocation, or at opening',66:'who holds a block that is handed on: noted at allocation, or at opening',78:'constructors before the start code meet the run as dos.library announced it',87:'every line that finds its run through a slot rests on this',
105:'numbers of a library and select(): where the numbers lie',56:'threads of a library act for the library; M knows only threads of programs',14:'what outlives its command has no owner in any line',
58:'constructors of a library run while it is nobody\'s program',80:'unloading while others open: the brackets take locks there'}
# "A limit is stated" is no acceptance: when each of these is settled, by hand.
D,W,I='during stage 4','decision on the contract','independent'
LATER={2:D,3:I,7:W,13:W,20:I,23:D,27:D,37:I,40:D,41:D,43:'before acceptance',45:D,47:W,90:'before acceptance',101:W}
NEXT={'I':'independent','D':'during stage 4','A':'before acceptance','W':'decision on the contract','-':'limit stated, no action planned'}
def verdicts(d,system):
    V={}
    for f in glob.glob(os.path.join(d,'*.txt')):
        on=False
        for l in open(f):
            if l.startswith('== '): on=l[3:].split()[0]==system
            m=re.match(r'^([TP]\d+\w?.*?): (\S.*)',l)
            if on and m: V[m[1]]=m[2].strip()
    return V
def main():
    V=verdicts(sys.argv[1],sys.argv[2]); C=list(csv.DictReader(open(here+'/catalogue.tsv'),delimiter='\t')); K={r['id']:r for r in csv.DictReader(open(here+'/coverage.tsv'),delimiter='\t')}
    assert V and len(C)==106
    print('id\ttitle\tclass\tcoverage\tresult\tverdicts\treason\ttouches the architecture\twhen')
    n={}
    for c in C:
        i=int(c['id'][3:]); cov=K[c['id']]['coverage']; hit={k:v for k,v in V.items() if i in M and re.match('(?:'+M[i]+')',k)}
        bad=[k for k,v in hit.items() if v.startswith('FAIL')]; good=[k for k,v in hit.items() if v.startswith(('pass','not repro'))]; other=[k for k in hit if k not in bad and k not in good]
        assert i not in M or hit, (i,M.get(i))
        why=''
        if bad or i in KNOWN: r='insufficient'; why='; '.join(bad[:4]) + (' and %d more'%(len(bad)-4) if len(bad)>4 else '') + ('; ' if bad and i in KNOWN else '') + KNOWN.get(i,'')
        elif good and cov=='T' and i not in LIMIT and not [k for k in other if 'INCONC' in hit[k]]: r='shown'
        elif good or (other and i in LIMIT): r='partial'; why=LIMIT.get(i,'')
        elif cov in 'EP' : r='partial'; why='evidence outside this comparison: '+K[c['id']]['by']
        elif c['id']=='QA-090': r='partial'; why='B1, one test differs'
        else: r='open'; why=K[c['id']]['note']
        n.setdefault(r,{}).setdefault(c['class'],0); n[r][c['class']]+=1
        print('\t'.join([c['id'],c['title'],c['class'],cov,r,f'{len(good)} pass, {len(bad)} fail, {len(other)} other' if hit else '-',why.replace('\t',' '),CHOICE.get(i,'') if r!='shown' else '','' if r=='shown' else 'before the structure is fixed' if i in CHOICE else LATER.get(i) or NEXT.get(K[c['id']]['gap'],'')]))
    print(n,file=sys.stderr)
main()
