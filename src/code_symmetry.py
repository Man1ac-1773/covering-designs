"""Checks that each covering code is unchanged by the symmetry listed for it in results.json, and that symmetry's order.
The digit in coordinate i (from 1) is replaced using symbols[i-1], then moves to coordinate moves_to[i-1].
A symmetry is one such map, or a list of them under "generators"; the order is that of the group they generate."""
import json,sys
bad=0
for d in json.load(open('results.json'))['covering_codes']:
    y=d['symmetry']; gens=y.get('generators',[y]); C={l.strip() for l in open(d['file']) if l.strip()}; n=d['t']+d['b']
    def act(g,w):
        o=[None]*n
        for i,x in enumerate(w): o[g['moves_to'][i]-1]=g['symbols'][i][int(x)]
        return ''.join(o)
    valid=bool(gens) and all(sorted(g['moves_to'])==list(range(1,n+1)) and len(g['symbols'])==n and all(sorted(s)==list('012' if i<d['t'] else '01') for i,s in enumerate(g['symbols'])) and all((i<d['t'])==(m<=d['t']) for i,m in enumerate(g['moves_to'])) for g in gens)
    k=0
    if valid:
        # these words together determine a symmetry, so the group's order is the number of different images of the whole list
        probe=tuple(['0'*n,'1'*n]+['0'*i+'1'+'0'*(n-i-1) for i in range(n)])
        seen={probe}; todo=[probe]
        while todo and len(seen)<100000:
            p=todo.pop()
            for g in gens:
                q=tuple(act(g,w) for w in p)
                if q not in seen: seen.add(q); todo.append(q)
        k=len(seen)
    ok=valid and all({act(g,w) for w in C}==C for g in gens) and k==y['order']; bad|=not ok
    print('OK' if ok else 'FAIL','K(%d,%d,%d)'%(d['t'],d['b'],d['R']),'unchanged by its symmetry of order',k)
sys.exit(bad)
