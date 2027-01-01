"""Checks that each covering code is unchanged by the symmetry listed for it in results.json, and that symmetry's order.
The digit in coordinate i (from 1) is replaced using symbols[i-1], then moves to coordinate moves_to[i-1]."""
import json,sys
bad=0
for d in json.load(open('results.json'))['covering_codes']:
    g=d['symmetry']; C={l.strip() for l in open(d['file']) if l.strip()}; n=d['t']+d['b']
    def act(w):
        o=[None]*n
        for i,x in enumerate(w): o[g['moves_to'][i]-1]=g['symbols'][i][int(x)]
        return ''.join(o)
    valid=sorted(g['moves_to'])==list(range(1,n+1)) and all(sorted(s)==list('012' if i<d['t'] else '01') for i,s in enumerate(g['symbols'])) and all((i<d['t'])==(m<=d['t']) for i,m in enumerate(g['moves_to']))
    # these words together determine the symmetry, so its order is the first power fixing all of them
    probe=['0'*n,'1'*n]+['0'*i+'1'+'0'*(n-i-1) for i in range(n)]
    k=1; p=[act(w) for w in probe]
    while p!=probe and k<1000: p=[act(w) for w in p]; k+=1
    ok=valid and {act(w) for w in C}==C and k==g['order']; bad|=not ok
    print('OK' if ok else 'FAIL','K(%d,%d,%d)'%(d['t'],d['b'],d['R']),'unchanged by its symmetry of order',k)
sys.exit(bad)
