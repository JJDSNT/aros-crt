"""Records with a known right verdict. MIT licence.
(name, base, tests, changes, {what: right verdict, as a pattern})
Changes: see write() in test-judge.py. Runs are named TEST-CASE-NUMBER."""
R, C = '5e07', '5e07+close1'
T17 = {f'T17 x_one, {k}': 'INCONCLUSIVE' for k in ('thread', 'main')}
def even(noise):    # free memory: the library's own 947424 bytes at the first program, then nothing
    top = 0xf47af40; m = [('start', top + noise)] + [(str(i), top - 947424) for i in range(1, 13)] + [('unloaded', top)]
    return 'loaded after-first 0000000000000001\n' + ''.join(f'mem {k} {v:016X}\n' for k, v in m) + 'driver ends\n'
KNOWN = [
 # as they are: the judge gives known verdicts at all
 ('reference as it is', R, 'T01 T04 T08 T18', [], {'T01a': 'FAIL', 'T04': 'FAIL', 'T08 a_each': 'pass', 'T18 a': 'pass'}),
 ('system without a finding: a rare fault is not reproduced, never passed', C, 'T06', [], {'T06 a, own file': 'not reproduced', 'T06 a, foreign file': 'not reproduced'}),
 # judged wrongly once
 ('history: T01b, right by accident', R, 'T01', [], {'T01b': 'INCONCLUSIVE'}),
 ('history: granted copies that are dead, 44 of 87 (numbers of suite 2)', C, 'T06', [('sub', r'T06-b-1', 't06.log', r'^(copier tries \w+ copies )\w+ marks \w+', r'\g<1>0000000000000057 marks 000000000000002B'), ('sub', r'T06-b-1', 't06.log', r'^F marks \w+', 'F marks 000000000000002B')], {'T06 b, own file': 'FAIL'}),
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
 ('T09: a line is missing', R, 'T09', [('sub', r'T09-b-\d', 't09.log', r'^new marked .*\n', '')], {'T09 b, closed': 'INCONCLUSIVE', 'T09 b, mask': 'INCONCLUSIVE|FAIL|pass'}),
 ('T19: a line is missing', R, 'T19', [('sub', r'T19-a-1', 't19.log', r'^B errno .*\n', '')], {'T19 a, errno': 'INCONCLUSIVE|FAIL', 'T19 n, errno': 'FAIL'}),
 ('T03: a reading is missing', R, 'T03', [('sub', r'T03-a-\d', 'driver.log', r'^mem 5 .*\n', '')], {'T03a': 'INCONCLUSIVE'}),
 ('a record without the lock, T09', R, 'T09', [('sub', r'T09-b-\d', 't09.log', r'\A', 'LOG LOCK TIMEOUT\n')], {'T09 b, mask': 'INCONCLUSIVE'}),
 ('a record without the lock, T05', R, 'T05', [('sub', r'T05-c-\d', 't05.log', r'\A', 'LOG LOCK TIMEOUT\n')], {'T05 c, ends': 'INCONCLUSIVE'}),
 # a violation has to be seen
 ('T17: the library reports success', R, 'T17', [('sub', r'T17-a_each-\d', 'prog.log', r'^B step fail ok', 'B step fail FAILED')], {'T17 a_each': 'FAIL|INCONCLUSIVE|INVALID'}),
 ('T07: the system refuses the number, the texts are right', R, 'T07', [('sub', r'T07-as_one-\d', 'prog.log', r'^B place (\w+) own (\w+)', r'B number \2 refused\nB place FFFFFFFFFFFFFFF0 own \2')], {'T07 as_one, isolation': 'pass', 'T07 as_one, continuation': 'pass'}),
 ('T07: refused, and the text is in the wrong file all the same', R, 'T07', [('sub', r'T07-as_one-\d', 'prog.log', r'^B place (\w+) own (\w+)', r'B number \2 refused\nB place FFFFFFFFFFFFFFF0 own \2'), ('put', r'T07-as_one-\d', 'mine.txt', 'L\nB1\n')], {'T07 as_one, isolation': 'FAIL'}),
 ('T07: another number without a refusal', R, 'T07', [('sub', r'T07-as_one-\d', 'prog.log', r'^B place (\w+) own (\w+)', r'B place FFFFFFFFFFFFFFF0 own \2')], {'T07 as_one, isolation': 'INVALID|INCONCLUSIVE'}),
 ('T07: only the continuation is lost', R, 'T07', [('put', r'T07-as_one-\d', 'log.txt', 'A1\n')], {'T07 as_one, isolation': 'pass', 'T07 as_one, continuation': 'FAIL'}),
 ('T07: only the isolation is lost', R, 'T07', [('put', r'T07-as_one-\d', 'mine.txt', 'B1\nx\n')], {'T07 as_one, isolation': 'FAIL', 'T07 as_one, continuation': 'pass'}),
 ('T13: a guarantee since the decision on QA-044', R, 'T13', [('sub', r'T13-a_one-\d', 'prog.log', r'^(B swapped \w+ bad )\w+', r'\g<1>0000000000000005')], {'T13 a_one, exchange': 'FAIL'}),
 ('T13: a crash during the exchange is its failure (decided with QA-044)', R, 'T13', [], {'T13 b_one, exchange': 'FAIL', 'T13 a_one, exchange': 'pass'}),
 ('T04: the data of the owner are lost', R, 'T04', [('put', r'T04-a-\d', 'other0', ''), ('sub', r'T04-a-\d', 'driver.log', r'^(psize after ).*', r'\g<1>0000000000000000')], {'T04': 'FAIL'}),
 ('T07: text of the library in B\'s own output', R, 'T07', [('put', r'T07-bn_one-\d', 'b.txt', 'L\n')], {'T07 bn_one, isolation': 'FAIL'}),
 ('T06: a violation, and an open() that failed', C, 'T06', [('sub', r'T06-a-\d', 't06.log', r'^G marks \w+', 'G marks 0000000000000347'), ('sub', r'T06-a-\d', 't06.log', r'^(rounds \w+ failed )\w+', r'\g<1>0000000000000001')], {'T06 a, foreign file': 'FAIL'}),
 ('T06: written marks overwritten by another append', C, 'T06', [('sub', r'T06-a-\d', 't06.log', r'^F marks \w+', 'F marks 0000000000000001')], {'T06 a, own file': 'not reproduced'}),
 ('T08: the library has gone before B', R, 'T08', [('sub', r'T08-d_each-\d', 'driver.log', r'^(loaded after-A ).*', r'\g<1>0000000000000000')], {'T08 d_each': 'INVALID'}),
 ('T05: the program ends, its thread stays', C, 'T05', [('sub', r'T05-c-\d', 't05.log', r'^thread remains .*', 'thread remains 0000000000000001')], {'T05 c, ends': 'FAIL'}),
 ('T14: the child\'s calls have no effect', C, 'T14', [('put', r'T14-a-\d', 'second.txt', 'for the second\n'), ('sub', r'T14-a-\d', '2.txt', r'^child closed .*', 'child closed 0000000000000000')], {'T14, child': 'FAIL', 'T14, parent': 'pass'}),
 ('T18: the owner did not get the memory of the library', R, 'T18', [('sub', r'T18-a-\d', 'driver.log', r'^owns the place.*', 'owns the place of the library 0000000000000000')], {'T18 a': 'INVALID'}),
 ('T15: programs in the loop failed', R, 'T15', [('sub', r'T15-a-\d', 'driver.log', r'^loop failed .*', 'loop failed 0000000000000003')], {'T15 a': r'reported, bytes for each program: invalid, invalid'}),
 # a legitimate system must not fail
 ('T03: a system without loss, with the noise that was measured', R, 'T03', [('sub', r'T03-a-1', 'driver.log', r'\A(?s:.*)\Z', even(80)), ('sub', r'T03-a-2', 'driver.log', r'\A(?s:.*)\Z', even(0))], {'T03a': 'pass', 'T03b': 'pass'}),
 ('T03: the reference run is unusable', R, 'T03', [('unfinished', r'T03-nothing-\d')], {'T03b': 'INCONCLUSIVE'}),
]
