# Original project material, MIT licence. Plants one fault at a time in a copy of places_core.c: the referee of places_test.c has to find each.
# usage: python3 -I places_faults.py CORE_DIR WORK_DIR
import subprocess as s, sys, os
core, work = sys.argv[1:]; here = os.path.dirname(os.path.abspath(__file__)); src = open(core + '/places_core.c').read()
F = [('the record is not handed on', 'if (from->tl_Keeps) {', 'if (0) {', 1),
 ('the record gets a new identity', 'to->tl_Record = from->tl_Record;', 'to->tl_Record = from->tl_Record; to->tl_Record.tr_First = to->tl_Task;', 1),
 ('told whenever the keeper leaves', 'if (n) { handon(p, n); return FALSE; }', 'if (n) { BOOL k = p->tl_Keeps; handon(p, n); return k; }', 1),
 ('a plain worker that ends does not look for others', 'if (p->tl_Run == run) { last = FALSE; if', 'if (p->tl_Run == run) { if', 1),
 ('a plain maker is forgotten', 'if (p->tl_Keeps && makersrun == run)', 'if (0)', 1),
 ('a plain maker is never struck out', 'p->tl_Record.tr_Plain = NULL; }\n    return last', '; }\n    return last', 1),
 ('stands in, but not in the ring', 'p->tl_Next->tl_Prev = p; p->tl_Prev->tl_Next = p; }', '}', 0),
 ('only places that run are taken over', 'if (o->tl_Task == task || (!o->tl_Task && o->tl_Maker == task))', 'if (o->tl_Task == task && !o->tl_User)', 1),
 ('a thread is given no place when it runs early', '|| (!o->tl_Task && user && o->tl_User == user)', '', 1)]
bad = 0
def run(name, text, flag):
    d = work + '/f'; os.makedirs(d, exist_ok=True); open(d + '/core.c', 'w').write(text)
    s.run(['gcc', '-std=gnu11', '-g', '-O1', '-w', '-fsanitize=address,undefined', '-DCORE="%s/core.c"' % d, '-I' + core, here + '/places_test.c', '-o', d + '/t'] + flag, check=True)
    try: r = s.run([d + '/t', '2000', '200'], capture_output=True, text=True, timeout=20); o = (r.stdout + r.stderr).strip().split('\n')
    except s.TimeoutExpired: return 'it hangs', True
    l = [x for x in o if 'WRONG' in x or 'ERROR' in x or 'runtime error' in x]
    return (l[0].split('/')[-1][:90] if l else o[0][:60]), r.returncode != 0
for flag in ([], ['-DPLACES_SEARCH']):
    n = 'search' if flag else 'ring'
    r, found = run('', src, flag); print(f'{n}: no fault: {"WRONG VERDICT " if found else ""}{r}'); bad += found
    for name, a, b, both in F:
        if flag and not both: continue
        assert src.count(a) == 1, name
        r, found = run(name, src.replace(a, b), flag); print(f'{n}: {name}: {"found: " + r if found else "NOT FOUND"}'); bad += not found
print('every fault found' if not bad else f'{bad} NOT AS EXPECTED')
