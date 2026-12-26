#!/usr/bin/env python3
# Original project material, MIT licence.
# B1: the interface that programs already built depend on: vectors (name, offset)
# and public structures (member offsets, sizes) of the three C libraries.
# usage: interface-list.py CC... --sdk SDK > list.txt      (needs gdb)
import os, re, subprocess, sys, tempfile
cut = sys.argv.index('--sdk'); cc, sdk = sys.argv[1:cut], sys.argv[cut + 1]
for lib in ('stdc', 'stdcio', 'posixc'):
    v = re.findall(r'#define\s+LVO(\w+)\s+(\d+)', open(f'{sdk}/include/defines/{lib}_LVO.h').read())
    print(f'== {lib}.library: {len(v)} vectors'); [print(f'{n:>4} {f}') for f, n in v]
heads, names, types = [], set(), set()
for d in ('stdc', 'posixc'):
    for root, _, fs in os.walk(f'{sdk}/include/aros/{d}'):
        for f in fs:
            r = os.path.relpath(f'{root}/{f}', f'{sdk}/include/aros/{d}'); t = open(f'{root}/{f}', errors='replace').read()
            if f.endswith('.h') and r not in ('stdcnotimpl.h', 'tgmath.h', 'complex.h', 'iso646.h', 'iso10646.h'): heads.append(r)
heads = sorted(set(heads))
with tempfile.TemporaryDirectory() as t:
    while True:        # a header that does not compile alone is named, not hidden
        open(f'{t}/a.c', 'w').write('#define _GNU_SOURCE\n' + ''.join(f'#include <{h}>\n' for h in heads) + 'int main(void){return 0;}\n')
        r = subprocess.run(cc + ['-g3', '-fno-eliminate-unused-debug-types', '-fno-eliminate-unused-debug-symbols', '-c', f'{t}/a.c', '-o', f'{t}/a.o'], capture_output=True, text=True)
        if r.returncode == 0: break
        bad = re.search(r'a\.c:(\d+):\d+: ', r.stderr) or re.search(r'from \S*a\.c:(\d+)', r.stderr)
        if not bad: sys.exit(r.stderr)
        print('header left out:', heads.pop(int(bad[1]) - 2))
    pre = subprocess.run(cc + ['-E', f'{t}/a.c'], capture_output=True, text=True).stdout
    own, keep = [], False
    for l in pre.split('\n'):
        m = re.match(r'# \d+ "([^"]*)"', l)
        if m: keep = '/include/' in m[1] and not re.search(r'/include/(exec|dos|utility|devices|hardware|libraries|proto|clib|inline|graphics)/', m[1]); continue
        if keep: own.append(l)
    own = '\n'.join(own)
    names = sorted(set(re.findall(r'\b((?:struct|union)\s+\w+)\s*\{', own)))
    types = sorted(set(re.findall(r'\}\s*(\w+)\s*;', own)) | {'jmp_buf', 'sigjmp_buf', 'fpos_t', 'mode_t', 'off_t', 'ino_t', 'dev_t', 'uid_t', 'gid_t', 'pid_t', 'time_t', 'clock_t', 'wchar_t', 'size_t', 'sigset_t'})
    for n in names + types:
        o = subprocess.run(['gdb', '-nx', '-batch', '-ex', f'ptype /o {n}', '-ex', f'print sizeof({n})', f'{t}/a.o'], capture_output=True, text=True)
        size = re.search(r'\$1 = (\d+)', o.stdout)
        if size: print(f'== {n}: {size[1]} bytes'); print('\n'.join(l.rstrip() for l in o.stdout.split('\n') if re.match(r'/\*\s*\d+', l)))
