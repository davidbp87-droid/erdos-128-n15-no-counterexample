#!/usr/bin/env python3
"""Independent second implementation (adjacency bitmasks) + negative controls."""
import itertools
def minhalf_mask(n, adj):
    m=n//2; best=10**9
    for mask in range(1<<n):
        if bin(mask).count('1')!=m: continue
        e=0
        for i in range(n):
            if mask>>i & 1: e+=bin(adj[i]&mask).count('1')
        best=min(best,e//2)
    return best
def adj_of(n,jumps):
    adj=[0]*n
    for i in range(n):
        for j in jumps:
            adj[i]|=1<<((i+j)%n); adj[(i+j)%n]|=1<<i
    for i in range(n): adj[i]&=~(1<<i)
    return adj
def has_triangle(n,adj):
    return any(adj[i]&adj[j] for i in range(n) for j in range(n) if adj[i]>>j&1)
for n,jumps,claimed in [(13,[1,5],2),(14,[1,4],3),(15,[1,4,6],3)]:
    adj=adj_of(n,jumps)
    assert not has_triangle(n,adj)
    mh=minhalf_mask(n,adj)
    print(f"verify2 n={n} minhalf={mh}")
    assert mh==claimed
# negative controls
adj=adj_of(15,[1,4,6])
adj2=list(adj); adj2[0]|=1<<2; adj2[2]|=1<<0   # creates triangle 0-1-2? 0-1,1-2 present
assert has_triangle(15,adj2), "triangle control failed"
adj3=[0]*15
assert minhalf_mask(15,adj3)==0, "empty control failed"
adj4=adj_of(13,[1,5]); adj4[0]&=~(1<<1); adj4[1]&=~(1<<0)
print("verify2 tampered n13 minhalf",minhalf_mask(13,adj4))
print("VERIFY2 + NEGATIVE CONTROLS PASS")
