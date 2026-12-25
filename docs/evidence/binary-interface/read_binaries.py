#!/usr/bin/env python3
"""Count what existing AROS binaries contain of the C library interface.

Reads symbol tables only; runs nothing. Usage: read_binaries.py NM IMAGE
Tests and link libraries in the image are left out, and so are the C libraries.
"""
import collections, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

CRT = ('stdc.library', 'stdcio.library', 'posixc.library', 'posixc_lfa.library')


def symbols(nm, path):
    out = subprocess.run([nm, path], capture_output=True, text=True, errors='replace').stdout
    return {l.split()[-1] for l in out.splitlines() if l.strip()}


def main():
    nm, root = sys.argv[1:3]
    todo = []
    for d, _, files in os.walk(root):
        for f in files:
            p = os.path.join(d, f)
            rel = os.path.relpath(p, root)
            if os.path.islink(p) or f in CRT or 'Tests/' in rel or \
                    rel.startswith(('boot', 'Developer/lib', 'Developer/Debug')):
                continue
            with open(p, 'rb') as h:
                if h.read(4) == b'\x7fELF':
                    todo.append(p)
    n = collections.Counter()
    with ThreadPoolExecutor(8) as ex:
        for s in ex.map(lambda p: symbols(nm, p), todo):
            has = lambda pat: any(re.search(pat, y) for y in s)
            absolute, relative = has(r'_StdCBase_wrapper$'), has(r'_StdCBase_relwrapper$')
            pabs, prel = has(r'_PosixCBase_wrapper$'), has(r'_PosixCBase_relwrapper$')
            if not (absolute or relative or pabs or prel):
                continue
            if '__startup_entry' in s or '__startup_entry_body' in s or 'main' in s:
                n['programs'] += 1
                n['programs: name the start and end calls'] += has(r'__stdc_program_startup') and has(r'__stdc_program_end')
                n['programs: use posixc'] += pabs
                n['programs: use posixc, contain __posixc_startup (local symbol)'] += pabs and '__posixc_startup' in s
                n['programs: pointers into the base for ctype'] += '__ctype_b_ptr' in s
                n['programs: read standard streams from the base'] += has(r'^__(posixc|stdio)_getstd(in|out|err)$')
                n['programs: relbases.o'] += has(r'__rel_ensure_slot|__relbases_stdc_startup')
            else:
                n['modules'] += 1
                n['modules: relative stdc'] += relative
                n['modules: absolute stdc, one base for all clients'] += absolute and not relative
                n['modules: absolute posixc'] += pabs
    for k in sorted(n, key=lambda k: (k.startswith('modules'), k)):
        print('%5d  %s' % (n[k], k))


main()
