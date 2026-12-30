# Original project material, MIT licence. Plants one fault at a time in a copy of life_core.c (branch experiment/asked): asked_test.c has to find each.     usage: python3 -I asked_faults.py DIR_OF_life_core WORK_DIR
import subprocess as s, sys, os, shutil
from concurrent.futures import ThreadPoolExecutor
core, work = sys.argv[1:]; here = os.path.dirname(os.path.abspath(__file__)); src = open(core + '/life_core.c').read()
F = [('a use is not asked for', '!life->li_Id && !life->li_Uses && __atomic', '!life->li_Id && __atomic'), ('blocks out are not asked for', '__atomic_load_n(&life->li_Blocks, __ATOMIC_ACQUIRE) == 0', '1'),
 ("the module's own share is not taken back", 'life->li_Id = 0; last(&life->li_Blocks); check', 'life->li_Id = 0; check'), ("a program's own share is not taken back", '{ life->li_Id = 0; last(&life->li_Blocks); }', '{ life->li_Id = 0; }'),
 ('the first of two bases takes it', 'if (--life->li_Uses) return;', '--life->li_Uses;'), ('any module is taken for a program', 'if (!life->li_Held && life->li_Id)', 'if (life->li_Id)'),
 ('not looked at when the last base has gone', 'by nobody else */\n    check(life, over);', 'by nobody else */\n'), ('the last block does not look', 'if (l == life) { check(life, over); return; }', 'if (l == life) return;'),
 ('swept while an opener lives', '|| life->li_Held) return;', ') return;'), ('swept while a base uses it', '|| life->li_Uses || life->li_Held) return;', '|| life->li_Held) return;'),
 ('who had it made is not asked for', 'if (!life_Find(all, b->lb_Who))', 'if (1)'), ('a block stays for who has ended', 'if (!life_Find(all, b->lb_Who))', 'if (0)'), ('a swept block is still counted', 'put(gone, &b->lb_Node); last(&life->li_Blocks);', 'put(gone, &b->lb_Node);'),
 ('a swept block stays in the list', '{ out(&b->lb_Node); put(gone', '{ put(gone'), ('"held no more" is not kept', 'life->li_Held = 0; }', '}')]
# 'swept while it is loaded' would be no fault that can be seen: li_Held is set as long as it is loaded
os.makedirs(work, exist_ok=True)
def run(k, t):
    d = f'{work}/{k}'; os.makedirs(d, exist_ok=True); shutil.copy(core + '/life_core.h', d); open(d + '/life_core.c', 'w').write(t)
    s.run(['gcc', '-std=gnu11', '-g', '-O1', '-w', '-fsanitize=address,undefined', '-I' + d, '-I' + here + '/../../part-1/host/stubs', '-DCORE="%s/life_core.c"' % d, here + '/asked_test.c', '-o', d + '/t', '-lpthread'], check=True)
    try: r = s.run([d + '/t', '200000', '7'], capture_output=True, text=True, timeout=60, env={'ASAN_OPTIONS': 'detect_leaks=0'})
    except s.TimeoutExpired: return 'it hangs', True
    o = (r.stdout + r.stderr).strip().split('\n'); l = [x for x in o if 'WRONG' in x or 'ERROR' in x]; return (l or o)[0].split(' on address')[0][:200], r.returncode != 0
for _, a, b in F: assert src.count(a) == 1, (a, src.count(a))
r, bad = run('none', src); print('no fault: ' + r); x = s.run([work + '/none/t', 'threads', '6', '2000'], capture_output=True, text=True); print('no fault: ' + x.stdout.strip()); bad += x.returncode != 0
with ThreadPoolExecutor(3) as p:
    for (n, a, b), (r, f) in zip(F, p.map(lambda q: run(F.index(q), src.replace(q[1], q[2])), F)): print(f'{n}: {"found: " if f else "NOT FOUND: "}{r}'); bad += not f
print('every fault found' if not bad else f'{bad} NOT AS EXPECTED')
