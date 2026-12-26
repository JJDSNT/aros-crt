#!/usr/bin/env python3
# Original project material, MIT licence.
# B1: upstream's own tests, unchanged, one guest for each. Recorded, not judged.
# usage: make-baseline.py IMAGE_TESTS_DIR CUNIT_BIN_DIR > cases-baseline.tsv
import os, sys
img, cu = sys.argv[1:]
LEFT = {'stdin1': 'waits for a person', 'stdin2': 'waits for a person', 'stdin3': 'waits for a person', 'stdin4': 'waits for a person',
        'getpass': 'waits for a person', 'termios_tty': 'needs an interactive console', 'ioctl_tty': 'needs an interactive console',
        'argv0_slave': 'started by other tests', 'execl2_slave': 'started by other tests',
        'random_state_release_child': 'started by other tests', 'usergroup_release_child': 'started by other tests'}
print('test\tcase\trole\tentry\tcommands')
T = 'SYS:Developer/Debug/Tests'
for d in ('crt/stdc', 'crt/posix', 'Library', 'misc'):
    for p in sorted(os.listdir(f'{img}/{d}')):
        if not os.path.isfile(f'{img}/{d}/{p}') or (d == 'misc' and not p.startswith('pthread')): continue
        if p in LEFT: print(f'left out: {d}/{p}: {LEFT[p]}', file=sys.stderr); continue
        pre = [f'Assign LIBS: {T}/Library/Libs ADD'] if d == 'Library' else []
        print('B1', d.split('/')[-1] + '.' + p, 'record', '-', ' | '.join(pre + [f'CD {T}/{d}', p]), sep='\t')
for p in sorted(os.listdir(cu)):
    pre = [f'Assign LIBS: {T}/Library/Libs ADD'] if 'genmodule' in p else []
    print('B1', 'cunit.' + p, 'record', '-', ' | '.join(pre + ['CD RAM:', 'C:' + p]), sep='\t')
