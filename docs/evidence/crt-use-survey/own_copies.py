#!/usr/bin/env python3
"""Count modules that define C functions of their own and open no C runtime.

usage: own_copies.py GUEST_DIR NM > own-copies.tsv

Matches symbol names only. It does not prove where the code comes from
(stdc.static, another link library, or the module's own source).
"""
import concurrent.futures as cf, pathlib, re, subprocess, sys
MODULE = re.compile(r'\.(library|datatype|gadget|mcc|mcp|mui|device|hidd|class|resource|'
                    r'handler|amdd|plugin|audio|image|sound|usbfdclass)$')
STUB = re.compile(r'__\w+_(?:PosixCBase|StdCBase|StdCIOBase)_(?:rel)?wrapper$', re.M)
OWN = re.compile(r' [Tt] (strlen|memset|memmove|memcpy|strcmp|strcpy|strncpy|snprintf|sprintf|'
                 r'strchr|memcmp|qsort|strtol|strtoul|atoi)$', re.M)
root = pathlib.Path(sys.argv[1])
def scan(p):
    o = subprocess.run([sys.argv[2], str(p)], capture_output=True, text=True).stdout
    return p.relative_to(root), bool(STUB.search(o)), sorted(set(OWN.findall(o)))
mods = sorted(p for p in root.rglob('*') if p.is_file() and MODULE.search(p.name))
with cf.ThreadPoolExecutor(4) as ex:
    r = [x for x in ex.map(scan, mods) if x[0].name not in ('posixc.library', 'stdc.library', 'stdcio.library')]
own = [x for x in r if not x[1] and x[2]]
print('module\tfunctions defined in the module')
for p, _, f in own: print(p, ' '.join(f), sep='\t')
print(len(r), 'modules without the CRT itself;', sum(x[1] for x in r), 'link CRT stubs;',
      len(own), 'define such a function and link none;', sum(x[1] and bool(x[2]) for x in r), 'do both', file=sys.stderr)
