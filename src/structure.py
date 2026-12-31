#!/usr/bin/env python3
"""Checks the structure claimed for each design in results.json. Not needed for the bounds themselves.

symmetry: every listed permutation maps the set of blocks to itself, and the group has the stated order.
classes:  points are split into consecutive classes. Every set of t classes lies inside one block,
          which on its own proves that every set of t points does too.
"""
import json, os, sys
from itertools import combinations
from math import comb
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'); bad = 0
for d in json.load(open(os.path.join(R, 'results.json')))['designs']:
    v, k, t = d['v'], d['k'], d['t']
    B = {frozenset(int(x) - 1 for x in l.split()) for l in open(os.path.join(R, d['file'])) if l.strip()}
    if 'symmetry_file' in d:
        G = [tuple(map(int, g.split(','))) for g in open(os.path.join(R, d['symmetry_file'])).read().strip().split(':')]
        ok = all(sorted(g) == list(range(v)) for g in G) and all({frozenset(g[x] for x in b) for b in B} == B for g in G)
        seen = {tuple(range(v))}; todo = list(seen)
        while todo:
            p = todo.pop()
            for g in G:
                q = tuple(g[x] for x in p)
                if q not in seen: seen.add(q); todo.append(q)
        ok = ok and len(seen) == d['group_order']
        left = set(B); orbits = 0
        while left:
            b = next(iter(left)); left -= {frozenset(p[x] for x in b) for p in seen}; orbits += 1
        msg = f"group order {len(seen)}, {orbits} orbits of blocks"
    else:
        C = []; n = 0
        for w in d['class_sizes']: C.append(frozenset(range(n, n + w))); n += w
        K = [{i for i, c in enumerate(C) if c <= b} for b in B]
        done = sum(any(s <= q for q in K) for s in map(set, combinations(range(len(C)), t)))
        ok = n == v and done == comb(len(C), t)
        msg = f"{done} of {comb(len(C), t)} sets of {t} classes covered"
    print("OK" if ok else "FAIL", (v, k, t), msg); bad |= not ok
sys.exit(bad)
