import json,sys,re,glob,os
for name in ('architectural','systemic'):
    sid=open(f'{sys.argv[1]}/{name}/h/session').read().strip(); W=f'{sys.argv[1]}/{name}/w'
    for f in glob.glob(os.path.expanduser(f'~/.claude/projects/*/{sid}.jsonl')):
        out=[];tools={};prompts=[];models=set();text=''
        for l in open(f):
            d=json.loads(l); m=d.get('message') or {}
            if m.get('model'): models.add(m['model'])
            c=m.get('content'); ts=d.get('timestamp','')[:16]
            if d.get('type')=='user' and isinstance(c,str): prompts.append((ts,len(c),c[:70].replace('\n',' ')))
            if isinstance(c,list):
                for b in c:
                    if b.get('type')=='tool_use':
                        tools[b['name']]=tools.get(b['name'],0)+1
                        for k in ('file_path','path','pattern'):
                            v=b['input'].get(k,'')
                            if (v.startswith('/') and not v.startswith(W) and k!='pattern') or (k!='pattern' and '..' in v) or (b['name']=='Glob' and (v.startswith('/') and not v.startswith(W) or '..' in v)): out.append((ts,b['name'],k,v[:150]))
                    elif b.get('type')=='text' and d.get('type')=='user': prompts.append((ts,len(b['text']),b['text'][:70].replace('\n',' ')))
                    elif b.get('type')=='tool_result':
                        t=json.dumps(b.get('content')); 
                        for k in ('evaluation-1','closing-the-crt','systemic-','historical-','experimental-'):
                            if k in t: out.append((ts,'RESULT mentions',k,t[max(0,t.find(k)-60):t.find(k)+60]))
        print(name,models,tools); print(' outside or suspicious:',out[:12]); [print('  ',p) for p in prompts]
