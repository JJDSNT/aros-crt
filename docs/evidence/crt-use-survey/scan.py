#!/usr/bin/env python3
"""List the C runtime functions linked into the modules of an AROS system.

usage: scan.py GUEST_DIR NM > modules.tsv

Reads symbol tables only; runs nothing from the system. A module counts when
it contains a stub __<function>_<Base>_wrapper or _relwrapper. The stub shows
that a function is linked, not that it is reached, nor by whom. Data read
through a base (ctype tables, stdin) and other targets' modules are not seen.
"""
import collections, concurrent.futures as cf, pathlib, re, subprocess, sys

KINDS = {
 'heap': 'malloc free calloc realloc posix_memalign strdup strndup asprintf vasprintf',
 'errno': '__stdc_threaderrnoptr ioerr2errno',
 'files': 'fopen fopen64 open mkdir remove access tmpfile mkstemp readlink',
 'streams': 'fread fwrite fputc fputs fprintf vfprintf fflush fclose fdopen fseek ftell '
            'fseeko64 ftello64 ferror clearerr fgetc ungetc getwc putwc ungetwc fscanf '
            'setvbuf fileno read write close fcntl fstat fstat64 lseek lseek64 ioctl',
 'stdout': 'printf puts putchar vprintf',
 'env': 'getenv setenv unsetenv',
 'atexit': 'atexit __cxa_atexit',
 'terminate': 'exit abort __posixc_assert __assert',
 'identity': 'getuid geteuid getgid getegid getpid',
 'signal': 'sigprocmask',
 'hidden-state': 'rand strtok gmtime strerror',
 'locale': '__crt_curlocale __crt_mb_cur_max setlocale strcoll strtod atof sscanf sprintf '
           'snprintf vsnprintf strftime strcasecmp towlower towupper iswctype mbrtowc wcrtomb '
           'btowc wctob wcscoll wcsftime wcsxfrm strxfrm',
 'time': 'clock clock_gettime gettimeofday time nanosleep sleep usleep',
}
KIND = {f: k for k, v in KINDS.items() for f in v.split()}
STATE = [k for k in KINDS if k not in ('terminate', 'locale', 'time')]
STARTUP = {'__stdc_program_startup', '__stdc_program_end', '__stdc_set_taskexit'}
MODULE = re.compile(r'\.(library|datatype|gadget|mcc|mcp|mui|device|hidd|class|resource|'
                    r'handler|amdd|plugin|audio|image|sound|usbfdclass)$')
STUB = re.compile(r'__(\w+)_(PosixCBase|StdCBase|StdCIOBase)_(rel)?wrapper$')
REQ = re.compile(r'__aros_libreq_(PosixCBase|StdCBase|StdCIOBase)$')

def scan(path):
    out = subprocess.run([sys.argv[2], str(path)], capture_output=True, text=True).stdout
    funcs, req, how = collections.defaultdict(set), set(), set()
    for line in out.splitlines():
        sym = line.split()[-1]
        if m := STUB.match(sym):
            funcs[m[2]].add(m[1]); how.add('relative' if m[3] else 'absolute')
        elif m := REQ.match(sym):
            req.add(m[1])
    return path, funcs, req, how

root = pathlib.Path(sys.argv[1])
mods = sorted(p for p in root.rglob('*') if p.is_file() and MODULE.search(p.name))
with cf.ThreadPoolExecutor(4) as ex:
    found = [r for r in ex.map(scan, mods) if r[1]]
print('module\topens\tstubs\tkinds of state\tlocale/time/terminate\tother functions')
for path, funcs, req, how in found:
    names = set().union(*funcs.values()) - STARTUP
    kinds = {KIND[f] for f in names if f in KIND}
    print(path.relative_to(root), ','.join(sorted(req)), ','.join(sorted(how)),
          ','.join(k for k in STATE if k in kinds) or '-',
          ','.join(k for k in ('locale', 'time', 'terminate') if k in kinds) or '-',
          sum(f not in KIND for f in names), sep='\t')
print(f'{len(mods)} module files scanned, {len(found)} with the C runtime', file=sys.stderr)
