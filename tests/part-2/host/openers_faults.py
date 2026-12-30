# Original project material, MIT licence. Plants one fault at a time in a copy of openers_core.c: the referee of openers_test.c has to find each.
# usage: python3 -I openers_faults.py CORE_DIR WORK_DIR
import subprocess as s, sys, os
core, work = sys.argv[1:]; here = os.path.dirname(os.path.abspath(__file__)); src = open(core + '/openers_core.c').read()
F = [('an opener is not taken from the count', 'o->lo_Module->lm_Openers--; ', ''),
 ('the module is not looked at when an opener ends', 'check(o->lo_Module, over); }', '}'),
 ('the module goes with its unloading, whoever holds it', '!m->lm_Loaded && !m->lm_Openers && !m->lm_Doubt', '!m->lm_Loaded'),
 ('the module goes while it is loaded', '!m->lm_Loaded && !m->lm_Openers && !m->lm_Doubt', '!m->lm_Openers && !m->lm_Doubt'),
 ('missing memory is forgotten', 'm->lm_Doubt = TRUE; ', ''),
 ('the second opening counts again', '|| openers_Has(all, m, who)) return FALSE;', ') return FALSE;'),
 ('one that is gone is found by its base', 'm->lm_Loaded && m->lm_Library == library', 'm->lm_Library == library'),
 ('one that is gone is found by its code', 'm->lm_Loaded && m->lm_Code == code', 'm->lm_Code == code'),
 ('a neighbour in the same slot ends too', 'if (o->lo_Who == who) { out', 'if (1) { out'),
 ('a name is used again', 'all->lr_Name += 2', '(all->lr_Name = all->lr_Name % 40 + 2)')]
bad = 0
def run(text):
    os.makedirs(work, exist_ok=True); open(work + '/core.c', 'w').write(text)
    s.run(['gcc', '-std=gnu11', '-g', '-O1', '-w', '-fsanitize=address,undefined', '-DCORE="%s/core.c"' % work, '-I' + core, here + '/openers_test.c', '-o', work + '/t'], check=True)
    try: r = s.run([work + '/t', '400', '300'], capture_output=True, text=True, timeout=40); o = (r.stdout + r.stderr).strip().split('\n')
    except s.TimeoutExpired: return 'it hangs', True
    l = [x for x in o if 'WRONG' in x or 'ERROR' in x or 'runtime error' in x]
    return (l[0].split('/')[-1][:80] if l else o[0]), r.returncode != 0
r, found = run(src); print('no fault: ' + r); bad += found
for name, a, b in F:
    assert src.count(a) == 1, name
    r, found = run(src.replace(a, b)); print(f'{name}: {"found: " + r if found else "NOT FOUND: " + r}'); bad += not found
print('every fault found' if not bad else f'{bad} NOT AS EXPECTED')
