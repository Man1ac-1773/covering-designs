"""usage: verify_code.py t b R file   Independent check: every word must be within distance R of a codeword."""
import sys
from itertools import product
t,b,R=map(int,sys.argv[1:4]); C=[tuple(map(int,l.strip())) for l in open(sys.argv[4]) if l.strip()]
q=[3]*t+[2]*b; assert all(len(c)==t+b and all(0<=x<m for x,m in zip(c,q)) for c in C); S=set(C)
seen=set(S); edge=set(S)
for _ in range(R):
    edge={w[:i]+(a,)+w[i+1:] for w in edge for i in range(t+b) for a in range(q[i]) if a!=w[i]}-seen; seen|=edge
bad=sum(w not in seen for w in product(*map(range,q)))
print('OK' if not bad else 'FAIL',(t,b,R),'words',len(C),'distinct',len(S),'uncovered',bad,'of',3**t*2**b); sys.exit(bool(bad) or len(C)!=len(S))
