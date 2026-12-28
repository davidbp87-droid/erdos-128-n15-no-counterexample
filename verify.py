#!/usr/bin/env python3
"""Verify circulant witnesses: triangle-free and exact min-half values."""
import itertools, sys
def edges_of(n, jumps):
    es=set()
    for i in range(n):
        for j in jumps:
            a,b=i,(i+j)%n
            if a!=b: es.add((min(a,b),max(a,b)))
    return es
def check(n,jumps,claimed):
    es=edges_of(n,jumps); m=n//2
    tri=[(i,j,k) for i,j,k in itertools.combinations(range(n),3)
         if (i,j) in es and (j,k) in es and (i,k) in es]
    assert not tri, f"triangle {tri}"
    vals=[sum(1 for a,b in itertools.combinations(S,2) if (a,b) in es)
          for S in itertools.combinations(range(n),m)]
    mh=min(vals)
    print(f"n={n} jumps={jumps} edges={len(es)} minhalf={mh} claimed={claimed} halves={len(vals)}")
    assert mh==claimed
    return es
if __name__=='__main__':
    for line in open('certificates/witnesses.txt'):
        line=line.strip()
        if not line or line.startswith('#'): continue
        n,jumps,claimed=line.split()
        check(int(n),[int(x) for x in jumps.split(',')],int(claimed))
    print("WITNESSES PASS")
