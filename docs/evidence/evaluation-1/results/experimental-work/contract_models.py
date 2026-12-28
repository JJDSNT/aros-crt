"""Finite host models, not AROS implementation tests. Predictions in README-part2.md."""
from itertools import product
from pathlib import Path
out=[]

def report(name, bad, corrected):
    assert bad, name+' fault was not detected'
    assert not corrected, name+' corrected version failed'
    out.append(name+': injected fault DETECTED; corrected case PASS')

# Histories have equally many successful opens/closes. Underlying legacy
# library open count is zero. Only additional opener-history bits differ.
def histories(erase):
    states={}
    for mask in range(1,8):
        members=frozenset(i for i in range(3) if mask>>i&1)
        # A last block is freed. Literal H3 interpretation erases all accounts.
        state=() if erase else tuple(sorted(members))
        states.setdefault(state,[]).append(members)
    return any(len(set(values))>1 for values in states.values())
report('erase all history at last block: indistinguishable holder sets', histories(True), histories(False))

# Exhaust all nonempty subsets, all ended subsets. An untracked open under
# injected ENOMEM either loses a true holder or substitutes all owners.
def membership_errors(mode):
    failures=0
    for mask in range(1,8):
        exact={i for i in range(3) if mask>>i&1}
        failed=min(exact)
        stored=exact-{failed} if mode=='drop' else set(range(3)) if mode=='all' else exact
        for ended_mask in range(8):
            ended={i for i in range(3) if ended_mask>>i&1}
            if (stored-ended)!=(exact-ended): failures+=1
    return failures
report('ENOMEM: omit opener', membership_errors('drop'), membership_errors('exact'))
report('ENOMEM: retain for all live owners', membership_errors('all'), membership_errors('exact'))

# Sequential linearizations of free, unload, two owner ends and CRT-close.
# CRT close is deliberately irrelevant to legitimate holder membership.
def schedules(fault):
    from itertools import permutations
    bad=0
    for seq in permutations(['free','unload','end0','end1','crtclose']):
        live={0,1}; allocated=True; loaded=True; intact=True
        for event in seq:
            if event=='free': allocated=False; intact=False
            elif event=='unload': loaded=False
            elif event.startswith('end'): live.remove(int(event[-1]))
            elif fault: intact=False
            if allocated and not loaded and not live: intact=False
            if allocated and live and not intact: bad+=1; break
    return bad
report('CRT close destroys exported block', schedules(True), schedules(False))

# B-bit bookkeeping cannot encode 2**N subsets if N>B. Small model exhausts
# encodings by truncating bitsets; this demonstrates collision, not all codes.
N=5; B=4
seen={}; collision=None
for mask in range(1<<N):
    code=mask&((1<<B)-1)
    if code in seen: collision=(seen[code],mask);break
    seen[code]=mask
assert collision is not None
out.append(f'bounded-history example: {N} membership bits in {B} bits collide at {collision}')
# Show allocation growth has a separate interpretation from a new allocation.
free_bytes=64; old_request=64; grown_request=80
assert old_request<=free_bytes and grown_request>free_bytes
out.append('literal equal-byte H5: original 64-byte request succeeds; grown 80-byte request fails')
Path(__file__).with_name('results-part2.txt').write_text('\n'.join(out)+'\n')
print('\n'.join(out))
