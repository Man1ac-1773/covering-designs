#!/usr/bin/env python3
"""Independent checker. usage: verify.py v k t file   (one block per line, points 1..v)"""
import sys
from itertools import combinations
from math import comb
v,k,t=map(int,sys.argv[1:4]); B=[tuple(sorted(map(int,l.split()))) for l in open(sys.argv[4]) if l.strip()]
for b in B: assert len(set(b))==k and 1<=b[0] and b[-1]<=v, b
seen=set()
for b in B: seen.update(combinations(b,t))
ok=len(seen)==comb(v,t); print("OK" if ok else "FAIL",(v,k,t),"blocks",len(B),"distinct",len(set(B)),"covered",len(seen),"of",comb(v,t)); sys.exit(not ok)
