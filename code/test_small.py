#!/usr/bin/env python3
"""Validate bb decision procedure against brute force (n<=7) and the
published mu table for n=5..12 (EPAD submission 3jw65a: 0,0,0,1,0,2,1,2).
bb n t d decides: exists triangle-free graph on n vertices, max degree
exactly d attained at vertex 0 with neighbours 1..d, every floor(n/2)-set
spanning >= t edges.  Case coverage: d < floor(n/2) (else an m-subset of
the neighbourhood spans 0 edges) and d >= ceil(2*emin/n) where emin is the
averaging lower bound on edges; we simply run all d=0..n-1 here."""
import itertools, subprocess, sys, os
BB=os.path.join(os.path.dirname(__file__),'bb')
def bb_exists(n,t):
    for d in range(n):
        r=subprocess.run([BB,str(n),str(t),str(d),'120'],capture_output=True,text=True)
        if r.stdout.startswith('SAT'): return True
        assert r.stdout.startswith('UNSAT'), (n,t,d,r.stdout,r.stderr)
    return False
def brute_mu(n):
    pairs=list(itertools.combinations(range(n),2)); m=n//2; best=-1
    for mask in range(1<<len(pairs)):
        es={pairs[i] for i in range(len(pairs)) if mask>>i&1}
        if any((i,j) in es and (j,k) in es and (i,k) in es
               for i,j,k in itertools.combinations(range(n),3)): continue
        mh=min(sum(1 for a,b in itertools.combinations(S,2) if (a,b) in es)
               for S in itertools.combinations(range(n),m))
        best=max(best,mh)
    return best
for n in range(4,8):
    mu=brute_mu(n)
    assert bb_exists(n,mu), (n,mu,'should be SAT')
    assert not bb_exists(n,mu+1), (n,mu,'should be UNSAT')
    print(f"n={n} brute mu={mu} bb agrees")
known={5:0,6:0,7:0,8:1,9:0,10:2,11:1,12:2}
for n,mu in known.items():
    assert bb_exists(n,mu), (n,mu)
    assert not bb_exists(n,mu+1), (n,mu)
    print(f"n={n} published mu={mu} bb agrees")
print("SMALL CASES PASS")
