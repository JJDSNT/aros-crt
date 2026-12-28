import subprocess, pathlib, os
root=pathlib.Path(__file__).resolve().parent
subprocess.run(['gcc','-std=c11','-O0','-g','-Wall','-Wextra','-Werror','-fsanitize=address,undefined','-fno-omit-frame-pointer','-fno-pie','-no-pie','-pthread',str(root/'lifetime.c'),'-o',str(root/'lifetime')],check=True)
rows=[]
for case in ['lookup','owner','identity','callback','nested']:
    for mode in ['bad','fixed']:
        p=subprocess.run([str(root/'lifetime'),case,mode],capture_output=True,text=True,timeout=10,env={**os.environ,'ASAN_OPTIONS':'detect_leaks=0:halt_on_error=1'})
        (root/f'{case}-{mode}.log').write_text(p.stdout+p.stderr)
        result='heap-use-after-free' if 'ERROR: AddressSanitizer: heap-use-after-free' in p.stderr else p.stdout.strip()
        rows.append(f'{case} {mode}: exit={p.returncode}; {result}')
        expected=1 if case in ['lookup','owner'] else 2
        assert p.returncode==(0 if mode=='fixed' else expected),(case,mode,p.stdout,p.stderr)
(root/'results.txt').write_text('\n'.join(rows)+'\n')
print('\n'.join(rows))
