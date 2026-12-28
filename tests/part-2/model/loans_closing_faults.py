import subprocess,os,shutil
R=os.environ['R']; F=[
("nothing given up at closing","loans",("if (d) heap_done(x); else owner_GiveUp(&A, &x->c); }","if (d) heap_done(x); }")),
("last borrower gone, what was given up stays","core",("        given = !due &&","        given = 0 && !due &&")),
("given up: goes though somebody borrows","core",("(list == &owner->to_Lent && owner->to_Settled == TOL_NO && owner->to_Borrowers)","0")),
("lender not held while its things go","core",("            loan->ol_Lender->to_Holders++;","            ;"),("            owner_Drop(op, loan->ol_Lender);","            ;")),
("a lender that is ending is held again","core",("given = !due && loan->ol_Lender->to_Holders","given = !due && loan->ol_Lender->to_Settled == TOL_NO")),
("opening counts only when it is over","loans",("if (opener) lib_open(l, opener); heap_new(l, h, NULL, 1);","heap_new(l, h, NULL, 1);"),("owner_Leave(&A, &l->t, c, TRUE); setup_end(l);","owner_Leave(&A, &l->t, c, TRUE); if (opener) lib_open(l, opener);")),
]
os.makedirs('f',exist_ok=True)
def one(k):
    name,where,*reps=F[k]; d=f'f/{k}'; shutil.rmtree(d,ignore_errors=True); shutil.copytree('n',d+'/n'); os.makedirs(d+'/tests/part-2/model'); os.symlink(R+'/tests/part-1',d+'/tests/part-1'); 
    src=open(R+'/tests/part-2/model/loans.c').read(); core=open('n/owner_core.c').read()
    for a,b in reps:
        if where=='core': assert core.count(a)==1,(name,core.count(a)); core=core.replace(a,b)
        else: assert src.count(a)==1,(name,src.count(a),a); src=src.replace(a,b)
    open(d+'/n/owner_core.c','w').write(core); open(d+'/tests/part-2/model/loans.c','w').write(src)
    subprocess.run(['bash',os.path.abspath('build.sh'),'2','x','-O1','-fsanitize=address','-DRULE_N'],cwd=d,env={**os.environ,'R':os.path.abspath(d),'CORE':'n'},check=True)
    out=[]
    for a in (['3000'],['-t','6000','4']):
        r=subprocess.run(['./x']+a,cwd=d,capture_output=True,text=True,timeout=100); t=r.stdout+r.stderr
        e=[l for l in t.split('\n') if 'ERROR: Addr' in l]; out.append((r.returncode,(e[0].split('AddressSanitizer:')[1].split(' on ')[0].strip() if e else t.strip().split('\n')[-1].strip()[:150])))
    return name,out
from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(3) as p:
    for n,o in p.map(one,range(len(F))): print('   ',('FOUND' if any(c for c,_ in o) else 'NOT FOUND'),'|',n,'|',' || '.join(t for c,t in o if c) or o)
