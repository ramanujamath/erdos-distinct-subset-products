# Verification for the AmJC version of the manuscript

| File | Used in | What it does |
|---|---|---|
| `bernstein_check.py` | Thm 1.2(ii), Tables 2–3 | Exact rational check that the allocation uses each unit interval of [0,64] once and that the largest Bernstein coefficient is M = 20664. |
| `constants.py` | Prop. 4.2, Remark 4.3 | Numerical values of λ, K\*, c₂, q\*, τ\*, y\*, C₀ (and the conditional constant). Needs `mpmath`. |
| `ratio.c`, `diss.c` | Prop. 6.4 | Exhaustive enumeration of dissociated exponent sets with \|v\|₁ ≤ 3; maximal sizes and the largest ratio gain / cubic-transversal number. |
| `gen_atlas.py`, `tau_atlas.c` | Remark 2.8 | Lists all connected graphs on ≤ 7 vertices (needs `networkx`) and checks τ_even ≤ 2b on each. |
| `tau.c` | Remark 2.8 | Random hill-climbing search for counterexamples to Conjecture 1.5. |
| `*_output.txt` | | Recorded outputs. |

```bash
gcc -O3 -o ratio ratio.c && for a in "3 0" "4 0" "5 1" "6 1"; do ./ratio $a; done
python3 gen_atlas.py > atlas_conn.txt && gcc -O3 -o tau_atlas tau_atlas.c && ./tau_atlas atlas_conn.txt
python3 constants.py
python3 bernstein_check.py
```
