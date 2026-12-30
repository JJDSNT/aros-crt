"""The 107 scenarios against the organization of the slices, by hand, with a reason for each. MIT licence.
usage: confront-slices.py > confrontation-slices.tsv
D demonstrated  P in part  N not incorporated  V not verified  C depends on a decision of contract
Judged on the slices only: evidence of another line, or of unchanged AROS, does not count here.
gap: see docs/a5-confrontation.md, section 3."""
import csv,os
from collections import Counter
here=os.path.dirname(os.path.abspath(__file__))
R='''
1 D - T01
2 P run T02; user ids not judged
3 P repair T19, T10; rand() without srand() (F35)
4 D - T25
5 D - T25
6 D - T25, T04
7 P word T03, T30: what a client forgets comes back; not in the forms that repair T07
8 D - T25 e, T16
9 D - T25 u
10 D - T10 a
11 D - T26 a
12 D - T04
13 P contract T26 d as expected; the expectation is an assumption
14 V process T24 b: the process that lives on crashes in the library of its ended maker (F08, F52; limit L2), so the next command is never judged
15 P run T12, T09
16 D - T12
17 V run variables of nix=yes programs
18 C contract AQ-01
19 N repair T09: ignored signal; a marked descriptor without vfork()
20 N repair T09 b
21 D - T14, T09
22 D - T14
23 P repair T09 e, end of data; c and d pass
24 C contract AQ-21
25 D - T11, T17
26 D - T20 o
27 D - T28, T13
28 D - T20 o
29 D - T20 o
30 D - T20 o
31 D - T20 o
32 C contract AQ-02
33 C contract AQ-02
34 P process a plain process has a state of its own; F125, F128
35 C contract AQ-12; exit() in a worker is a direction only
36 N limit T05 a: a thread blocked in a read
37 P repair T21 k: values of keys; the rest comes back
38 N repair T22: reused keys, ISSUE-0006
39 C contract destructors for foreign tasks
40 V run upstream's test, not on the slices
41 D - T20 r, linked again
42 D - streams F7, slib F: three runs
43 P run T08, T23; z1 only as a real library
44 P opened T13, T30; h2 only with the setting "opened"
45 P run T17; test library only
46 P run T23 c; results: see 52
47 P word T07, T08: one base right, a base for each client not
48 P contract goes to the client of the moment (slice 2); AQ-08
49 C contract AQ-18
50 P job T31: right with a copy of the descriptor, not with the bare number (F129)
51 D - T32, two libraries
52 P results within one client right; two clients in one opening get each other's (F21, z1 and png shared)
53 P module T27 m, T31 a: one base; with a base for each client the block is the client's
54 P module T07 b, c; how long such a file lives is for the contract
55 P word loaded as itself; files made in a call have the client's umask in one form only
56 P module T31 a: one base; with a base for each client a crash at loading, on M too
57 P contract runs when the module ends (F118); AQ-04
58 P repair C++ in a library shown; ISSUE-0005 open
59 P repair as 58
60 P repair S4: fresh 25 of 25; T22 b: keys
61 P run T03 b with freetype2
62 C contract AQ-19
63 C contract abort() ends one program; whether a library may is open
64 P run S4 nth: no crash; 30 KB lost over 15 refusals, not explained
65 V group two libraries that hold each other
66 P opened H1 answers it; as 44
67 C group how a group is known, when it ends; AQ-09
68 C contract AQ-06
69 D - T24 a
70 C contract AQ-10
71 C contract AQ-11
72 V process a service without a command
73 V run several sessions
74 P run T23; code shared by several runs can not be built
75 P run scripts and Shell; Workbench only for F83
76 V run system() and the like
77 C contract AQ-03
78 P run T33 p: constructor of a program
79 V run first uses at one moment
80 V waiting unloading while others open; and F56
81 P run T06: the race is rare
82 V run upstream's mempool, not on the slices
83 P run IoErr() put back by dos; the rest by reading
84 V process who gives a borrowed console back
85 P run lifecycle of RemTask() for threads; F116
86 V run a child outlives its parent by exit order
87 P repair S4 fresh; T22: keys. Slots: a repair of their own exists
88 V last programs built before; last in priority by the owner
89 V last public structures; belongs to consolidation
90 V run upstream's suites: no run on the slices on record
91 - withdrawn
92 V run Mesa runs without F118's crash; without its substitutes not tried
93 V run trial
94 V run trial
95 V run trial
96 V run trial
97 C contract AQ-17
98 C contract AQ-20
99 V run cost in ordinary use
100 N repair P1 a, signal mask of a thread
101 P run T27 x, q as expected; an assumption
102 D - T23
103 V run destructors after main()
104 V run load, several CPUs
105 P module T07: one base; T07 as passes with the stream asked (experiment)
106 D - T18
107 N limit a thread that computes; no solution known on any line
'''
rows={}
for l in R.strip().split('\n'):
    a=l.split(' ',3) if not l.startswith('91') else ['91','-','-','withdrawn']
    rows[int(a[0])]=a[1:]
C=list(csv.DictReader(open(here+'/catalogue.tsv'),delimiter='\t'))
assert len(C)==107 and set(rows)=={int(c['id'][3:]) for c in C},set(range(1,108))^set(rows)
W=dict(D='demonstrated',P='in part',N='not incorporated',V='not verified',C='contract');W['-']='withdrawn'
print('id\ttitle\tclass\tstate\tgap\tevidence or reason')
n=Counter();g=Counter()
import sys
for c in C:
    s,gap,why=rows[int(c['id'][3:])]
    print('\t'.join((c['id'],c['title'],c['class'],W[s],gap,why)))
    n[(W[s],'mandatory' if c['class']=='mandatory' else 'other')]+=1
    if s!='D': g[(gap,W[s])]+=1
for k in sorted(n): print(k,n[k],file=sys.stderr)
for k in sorted(g): print(k,g[k],file=sys.stderr)
