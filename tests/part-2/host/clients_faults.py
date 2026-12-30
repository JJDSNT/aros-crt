# Original project material, MIT licence. Plants one fault at a time in a copy of __clients.h: clients_test.c has to find each.     usage: python3 -I clients_faults.py DIR_OF___clients.h WORK_DIR
import subprocess as s, sys, os
core, work = sys.argv[1:]; here = os.path.dirname(os.path.abspath(__file__)); src = open(core + '/__clients.h').read()
F = [('the first of two closings takes the place', 'who && --c->uses', 'who && 0'), ('the last closing leaves it', 'who && --c->uses', 'who && c->uses--'),
 ('any client is found', 'if (c->who == who)', 'if (1)'), ('no memory is not said', 'return c != NULL;', 'return 1;'), ('a second copy makes a second place', "if (!(c = __client_find(clients, who)) && (c =", 'if ((c ='),
 ('not taken from the list', '        Remove((struct Node *)c);\n', '        ;\n'), ('who has none gets the first', 'return c ? (void *)(c + 1) : own;', 'return c ? (void *)(c + 1) : (void *)((struct __client *)clients->mlh_Head + 1);'),
 ('Forbid() stays', '    Permit();\n    return c != NULL;', '    return c != NULL;'), ('the size without its head', 'sizeof(struct __client) + size);\n}\n#endif', 'size);\n}\n#endif'), ('the uses are not counted', '        c->uses++;', '        c->uses = 1;')]
os.makedirs(work, exist_ok=True)
for d in 'exec', 'proto': os.makedirs(work + '/' + d, exist_ok=True)
for f in 'exec/memory.h', 'exec/lists.h', 'proto/exec.h', 'proto/task.h': open(work + '/' + f, 'w').close()
def run(t):
    open(work + '/core.h', 'w').write(t); s.run(['gcc', '-g', '-O1', '-w', '-fsanitize=address,undefined', '-I' + work, '-DCORE="%s/core.h"' % work, here + '/clients_test.c', '-o', work + '/t'], check=True)
    try: r = s.run([work + '/t', '300'], capture_output=True, text=True, timeout=40)
    except s.TimeoutExpired: return 'it hangs', True
    o = (r.stdout + r.stderr).strip().split('\n'); l = [x for x in o if 'WRONG' in x or 'ERROR' in x]; return (l or o)[0].split('/')[-1][:90], r.returncode != 0
r, bad = run(src); print('no fault: ' + r)
for n, a, b in F:
    assert src.count(a) == 1, (n, src.count(a)); r, f = run(src.replace(a, b)); print(f'{n}: {"found: " if f else "NOT FOUND: "}{r}'); bad += not f
print('every fault found' if not bad else f'{bad} NOT AS EXPECTED')
