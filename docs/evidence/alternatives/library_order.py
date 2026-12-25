"""In which order do the programs of an m68k image open their libraries?
usage: python3 -I library_order.py <m68k-aros-nm> <guest directory>
The linker set LIBS is read in address order; compiler/autoinit/libraries.c opens it forwards."""
import collections, os, re, subprocess, sys
nm, root = sys.argv[1:3]
C = {'StdCBase', 'StdCIOBase', 'PosixCBase'}
n = declared = 0; before = {}
for d, _, fs in os.walk(root):
    for f in fs:
        p = os.path.join(d, f); r = os.path.relpath(p, root)
        if os.path.islink(p) or r.startswith(('Developer/Debug', 'Developer/lib', 'boot')) or 'Tests/' in r: continue
        with open(p, 'rb') as h:
            if h.read(4) != b'\x7fELF': continue
        o = subprocess.run([nm, '-n', p], capture_output=True, text=True, errors='replace').stdout
        names = {l.split()[-1] for l in o.splitlines() if l.strip()}
        # exact names: modules contain unused startup code too (same test as binary-interface/read_binaries.py)
        if not names & {'__startup_entry', '__startup_entry_body', 'main'}: continue
        L = re.findall(r'__aros_set_LIBS___aros_libset_(\w+)', o)
        i = [k for k, x in enumerate(L) if x in C]
        if not i: continue
        n += 1; declared += '__stdc_startup' in names
        if i[0]: before[r] = L[:i[0]]
print('programs that open a C library at start:', n)
print('of these with the code that announces the program (__stdc_startup):', declared)
print('of these with another library opened before the first C library:', len(before))
for b, k in collections.Counter(x for v in before.values() for x in v).most_common(): print(f'  {k:2} {b}')
