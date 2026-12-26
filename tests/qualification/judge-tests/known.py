"""Records with a known right verdict. MIT licence.
(name, base, tests, changes, {what: right verdict, as a pattern})
Changes: see write() in test-judge.py. Runs are named TEST-CASE-NUMBER."""
R, C = '5e07', '5e07+close1'
T17 = {f'T17 x_one, {k}': 'INCONCLUSIVE' for k in ('thread', 'main')}
KNOWN = [
 # as they are: the judge gives known verdicts at all
 ('reference as it is', R, 'T01 T04 T08 T18', [], {'T01a': 'FAIL', 'T04': 'FAIL', 'T08 a_each': 'pass', 'T18 a': 'pass'}),
 ('system without a finding', C, 'T06', [], {'T06 a, own file': 'pass', 'T06 a, foreign file': 'pass'}),
 # judged wrongly once
 ('history: granted copies that are dead (suite 2)', R, 'T06', [], {'T06 b, own file': 'FAIL'}),
 ('history: the same, in every run', C, 'T06', [('sub', r'T06-a-\d', 't06.log', r'^(copier tries \w+ copies )\w+', r'\g<1>0000000000000057')], {'T06 a, own file': 'FAIL'}),
 ('history: T15, the program that holds L has not started', R, 'T15', [('drop', r'T15-a-\d', 'server.log')], {'T15 a': r'reported, bytes for each program: invalid, invalid'}),
 ('history: T23, a lost line in the log', R, 'T23', [('sub', r'T23-c_each-2', 'prog.log', r'^end B\n', '')], {'T23 c_each, descriptor': 'INCONCLUSIVE'}),
 ('history: T22 c, the case is not reached', R, 'T22', [('put', r'T22-c-\d', 'a.txt', 'slot 19 was not given back\n')], {'T22 c, task': 'INVALID|INCONCLUSIVE'}),
 # runs that did not take place, crashed or stopped
 ('a run of the subject is missing', R, 'T08', [('lose', 'T08-a_each-2')], {'T08 a_each': 'INCONCLUSIVE'}),
 ('all runs of the subject are missing', R, 'T08', [('lose', r'T08-a_each-\d')], {'T08 a_each': 'INCONCLUSIVE'}),
 ('the case that must pass is missing', R, 'T01', [('lose', r'T01-pass-\d')], {'T01a': 'INCONCLUSIVE'}),
 ('the wrong case is missing', R, 'T01', [('lose', r'T01-wrong-\d')], {'T01a': 'INCONCLUSIVE'}),
 ('the wrong case passes', R, 'T04', [('sub', r'T04-wrong-\d', 'driver.log', r'^(psize after ).*', r'\g<1>0000000000000000')], {'T04': 'INCONCLUSIVE'}),
 ('one of two crashed', R, 'T08', [('crash', 'T08-a_each-1')], {'T08 a_each': 'INCONCLUSIVE'}),
 ('one of two did not end', R, 'T08', [('unfinished', 'T08-a_each-1')], {'T08 a_each': 'INCONCLUSIVE'}),
 ('the self-check fails: nothing counts', R, 'T08', [('drop', r'S0-alone-\d', 'b.txt')], {'T08 a_each': r'\(no verdict\)|INCONCLUSIVE'}),
 ('crash of the first program, the second had ended', R, 'T17', [('crash', r'T17-x_one-\d')], T17),
 ('the first program did not end', R, 'T17', [('unfinished', r'T17-x_one-\d')], T17),
 ('the program under test did not reach its end', R, 'T17', [('sub', r'T17-w_one-\d', 'prog.log', r'^end B\n', '')], {'T17 w_one, thread': 'INCONCLUSIVE', 'T17 w_one, main': 'INCONCLUSIVE'}),
 ('the driver left no log', R, 'T08', [('drop', r'T08-a_each-\d', 'driver.log')], {'T08 a_each': 'INCONCLUSIVE'}),
 # reports that are damaged
 ('T09: a line is missing', R, 'T09', [('sub', r'T09-b-1', 't09.log', r'^new marked .*\n', '')], {'T09 b, closed': 'INCONCLUSIVE', 'T09 b, mask': 'INCONCLUSIVE|FAIL|pass'}),
 ('T19: a line is missing', R, 'T19', [('sub', r'T19-a-1', 't19.log', r'^B errno .*\n', '')], {'T19 a, errno': 'INCONCLUSIVE|FAIL', 'T19 n, errno': 'FAIL'}),
 ('T03: a reading is missing', R, 'T03', [('sub', r'T03-a-1', 'driver.log', r'^mem 5 .*\n', '')], {'T03a': 'INCONCLUSIVE'}),
 ('a record without the lock, T09', R, 'T09', [('sub', r'T09-b-\d', 't09.log', r'\A', 'LOG LOCK TIMEOUT\n')], {'T09 b, mask': 'INCONCLUSIVE'}),
 ('a record without the lock, T05', R, 'T05', [('sub', r'T05-c-\d', 't05.log', r'\A', 'LOG LOCK TIMEOUT\n')], {'T05 c, ends': 'INCONCLUSIVE'}),
 # a violation has to be seen
 ('T17: the library reports success', R, 'T17', [('sub', r'T17-a_each-\d', 'prog.log', r'^B step fail ok', 'B step fail FAILED')], {'T17 a_each': 'FAIL|INCONCLUSIVE|INVALID'}),
 ('T07: only the continuation is lost', R, 'T07', [('put', r'T07-as_one-\d', 'log.txt', 'A1\n')], {'T07 as_one, isolation': 'pass', 'T07 as_one, continuation': 'FAIL'}),
 ('T07: only the isolation is lost', R, 'T07', [('put', r'T07-as_one-\d', 'mine.txt', 'B1\nx\n')], {'T07 as_one, isolation': 'FAIL', 'T07 as_one, continuation': 'pass'}),
 ('T13: a guarantee since the decision on QA-044', R, 'T13', [('sub', r'T13-a_one-\d', 'prog.log', r'^(B swapped \w+ bad )\w+', r'\g<1>0000000000000005')], {'T13 a_one, exchange': 'FAIL'}),
 ('T13: a crash is no verdict', R, 'T13', [], {'T13 b_one, exchange': 'INCONCLUSIVE', 'T13 a_one, exchange': 'pass'}),
 # a legitimate system must not fail
 ('T03: the reference run is unusable', R, 'T03', [('unfinished', r'T03-nothing-\d')], {'T03b': 'INCONCLUSIVE'}),
]
