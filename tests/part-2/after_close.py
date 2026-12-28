#!/usr/bin/env python3
"""after_close.py DIR... : where could a block of a library be used after the library was closed? By text, for a human reader; proves nothing.
Lists C functions that open AND close a library themselves and go on afterwards with something that is no constant: a helper that opens, fetches, closes, returns."""
import os, re, sys
ROM = {'dos','intuition','graphics','exec','utility','layers','gadtools','expansion','keymap','icon','workbench','locale','diskfont','iffparse','asl','commodities','rexxsyslib','cybergraphics','datatypes','timer','input','console','bsdsocket','oop','aros','partition','hostlib','kms','reqtools','lowlevel','amigaguide','version','nonvolatile','mathffp','mathtrans','mathieeedoubbas','mathieeedoubtrans','mathieeesingbas','mathieeesingtrans','realtime','stdc','posixc','stdcio','poseidon','bluetooth'}   # their objects are freed by their own functions, from memory of exec
fn = re.compile(r'^[A-Za-z_][^;{}#]*\([^;{}]*\)[^;{}()]*\{', re.M); files = funcs = both = 0; out = []
for d in sys.argv[1:]:
    for root, ds, fs in os.walk(d):
        ds[:] = [x for x in ds if x not in ('.git', 'build', 'bin', 'node_modules')]
        for f in fs:
            if not f.endswith(('.c', '.cpp', '.cc', '.h')): continue
            p = os.path.join(root, f)
            try:
                if os.path.getsize(p) > 3000000: continue
                s = open(p, encoding='latin-1').read()
            except OSError: continue
            files += 1
            if 'CloseLibrary' not in s: continue
            s = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: ' ' + '\n' * m.group().count('\n'), s, flags=re.S)
            for m in fn.finditer(s):
                i = m.end(); n = 1
                while i < len(s) and n: n += (s[i] == '{') - (s[i] == '}'); i += 1
                b = s[m.end():i]; funcs += 1
                names = set(re.findall(r'OpenLibrary\w*\s*\([^";]*"([\w.+-]+?)\.library"', b)); k = b.rfind('CloseLibrary')
                other = re.search(r'OpenLibrary\w*\s*\(', b) and not names
                if k < 0 or not (names - ROM or other): continue
                both += 1; r = re.findall(r'return\s*\(?([^;]*?)\)?\s*;', b[k:])
                r = [x for x in r if not re.fullmatch(r'\W*(NULL|TRUE|FALSE|0|-?\d+|\w*(rc|ret|err|error|ok|result|retval|res|success|status|IoErr\(\)))\W*|[A-Z_0-9]+|', x.strip())]
                if r: out.append((p, s[:m.start()].count('\n') + 1, ','.join(sorted(names - ROM)) or '?', ' ; '.join(r)[:60]))
print(f'{files} files, {both} functions open and close such a library themselves, {len(out)} go on with something')
for o in out: print('%s:%d  %s  return %s' % o)
