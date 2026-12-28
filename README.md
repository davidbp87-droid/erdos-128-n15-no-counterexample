# Erdős #128 (sparse halves, $250): no counterexample on 15 vertices; mu(13)=2

Finite partial result. This does **not** solve Erdős problem #128 and is
**not** eligible for the $250 prize (that requires a counterexample, or a
proof for all n).

## Problem
Let G be a graph on n vertices such that every induced subgraph on at
least floor(n/2) vertices spans more than n^2/50 edges. Must G contain a
triangle? (Erdős–Rousseau; balanced blow-ups of C5 and of the Petersen
graph show the constant 50 is best possible.) Checking sets of size
exactly m=floor(n/2) suffices, since induced edge counts grow with the set.

Define mu(n) = max over triangle-free G on n vertices of
min over |S|=floor(n/2) of e(S). A counterexample on n vertices exists
iff mu(n) >= floor(n^2/50)+1.

## Results claimed here
1. **No counterexample with n=15** (mu(15) <= 4 = floor(225/50)), by exact
   branch-and-bound over all triangle-free graphs on 15 vertices
   (cases by maximum degree d=4,5,6; see below). Combined with the
   previously published exhaustive exclusion for n<=14 (Erdős Problem a
   Day submission rmnywy, VERIFIED, geng enumeration), there is no
   counterexample with n<=15. The n=15 statement itself is proved here
   independently of that enumeration (14,232,552,452 triangle-free graphs
   on 15 vertices, OEIS A006785, are not enumerated one by one).
2. **mu(13)=2** exactly (branch-and-bound UNSAT for t=3, all degree cases;
   circulant witness C13(1,5) with min-half 2). This extends the published
   table mu(5..12)=0,0,0,1,0,2,1,2 (EPAD submission 3jw65a).
3. Circulant witnesses: mu(14)>=3 (C14(1,4); with the published n<=14
   exclusion mu(14)=3) and mu(15)>=3 (C15(1,4,6)), so mu(15) is 3 or 4
   (t=4 degree cases d=3 and d=6 are UNSAT in logs/; d=4,5 were still
   running at publication).

## Method (code/bb.c)
`bb n t d LIMIT` decides: does there exist a triangle-free graph on n
vertices, maximum degree exactly d attained at vertex 0 with neighbours
{1..d}, such that every m-set (m=floor(n/2)) spans at least t edges?
Relabelling a maximum-degree vertex to 0 and its neighbours to 1..d is
without loss of generality, and every other vertex has degree at most d.

Case coverage for a counterexample / mu threshold t>=1:
- d <= m-1: if d>=m, an m-subset of the (independent) neighbourhood of 0
  spans 0 < t edges.
- Averaging over all m-sets: e(G) >= emin = ceil(t*n*(n-1)/(m*(m-1))),
  so d >= ceil(2*emin/n).
For (n,t)=(15,5): emin=25, d in {4,5,6}. For (13,3): emin=16, d in {3,4,5}.

Search: branch present/absent on an undecided edge inside a currently
most-constrained m-set (minimum slack cur+undecided-t), maintaining for
every m-set its present-edge count cur and undecided-pair count.
Propagation only makes forced assignments: triangle completion
(if ij, ik present then jk absent), degree cap d, and slack-0 m-sets
(all their undecided pairs must be present). Pruning: an m-set with
cur+undecided<t, or present+undecided<emin. SAT is reported when every
m-set already spans >=t edges (remaining pairs set absent; the present
edges are triangle-free by propagation). All steps are exhaustive /
forced, so UNSAT in every degree case proves no such graph exists.

## Verification
- `run.sh`: compiles bb, verifies the circulant witnesses two
  independent ways (verify.py, verify2.py with negative controls), and
  validates bb against brute force for n<=7 and against the published
  mu table for n=5..12 (code/test_small.py: for each n, t=mu is SAT and
  t=mu+1 is UNSAT over all degree cases).
- Full rerun of the headline cases (each a few minutes on one core):
  `./code/bb 15 5 4 3600`, `./code/bb 15 5 5 3600`, `./code/bb 15 5 6 3600`
  (all UNSAT), and `./code/bb 13 3 3 3600`, `13 3 4`, `13 3 5` (all UNSAT).
  Node counts and times from our runs are in logs/.
- A variant solver with reversed branching order and reversed set scan
  (code/bb2.c) agrees on the small cases and on (13,3,5).

## Prior work / novelty
Searched 2026-12-28: Erdős Problem a Day submissions for #128 (3jw65a
mu up to 12 and n<=13; rmnywy n<=14; chhe6p Vega class; 3gp8t7
{C3,C5}-free; eg6ak3 sufficient conditions), Zenodo/DataCite, OEIS
A006785 (triangle-free graph counts), teorth/erdosproblems issues, and
December 2026 claims improving the general bound (Razborov 27/1024;
conditional/claimed improvements towards 1/50). No exclusion of an
n=15 counterexample and no exact mu(13) value was located. This is a
dated negative search, not a claim of absolute priority.

## Disclosure
Produced with Muse (Meta), model Muse Spark 1.3, including adversarial
self-review (which caught and fixed a propagation bug before the final
runs; all headline cases were rerun with the fixed solver). David Balsa
authorised the work and publication and did not personally check the
mathematics. Not human peer reviewed.
