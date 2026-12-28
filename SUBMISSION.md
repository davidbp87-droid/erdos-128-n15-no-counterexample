Erdős #128 — no counterexample on 15 vertices; mu(13)=2 (finite partial, not a solution, no prize eligibility)

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
Disclosure: produced with Muse (Meta), model Muse Spark 1.3,
including adversarial self-review. David authorised the work and
publication and did not personally check the mathematics.
Not human peer reviewed.

Claim (PARTIAL): Erdős #128 ($250, Erdős–Rousseau sparse halves) has no
counterexample with n=15 vertices: every triangle-free graph on 15
vertices has 7 vertices spanning at most 4 = floor(15^2/50) edges.
Exact branch-and-bound by maximum-degree cases d=4,5,6, all UNSAT
(logs in repository). Combined with the previously published exhaustive
exclusion for n<=14 (EPAD submission rmnywy), no counterexample has
n<=15. Also mu(13)=2 exactly, extending the published mu(5..12) table
(EPAD 3jw65a), with circulant witnesses mu(14)>=3, mu(15)>=3.
Repository: https://github.com/davidbp87-droid/erdos-128-n15-no-counterexample
Verification: ./run.sh (witnesses two ways, negative controls, solver
validated against brute force n<=7 and published mu table n=5..12);
full headline rerun commands in README.
This does not settle #128 and claims no prize eligibility.
