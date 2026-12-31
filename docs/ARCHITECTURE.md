# Architecture

```text
Scenario / network input
        |
        v
C residual graph ---- Indexed min-heap
        |                    |
        v                    v
Reduced-cost Dijkstra + node potentials
        |
        v
SSAP min-cost maximum-flow baseline
        |
        v
Feasibility verifier
        |
        v
CLI output / future API + dashboard
```

The intended research extension is the synopsis's Certified Affected Residual Repair (CARR): apply event batches, identify changed endpoints, repair capacity-induced imbalances in an affected residual region, then run a global residual optimality audit. If any stage cannot certify correctness, use exact recomputation. The current repository deliberately keeps this as a documented extension rather than presenting an incomplete local algorithm as certified.
