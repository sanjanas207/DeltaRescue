# Priority allocation prototype

`priority-demo` allocates a single homogeneous commodity to demand locations in priority order (1 is most urgent). For each tier, the engine builds a min-cost max-flow instance with:
- a super-source connected to depots using remaining supply;
- directed road arcs using remaining road capacity;
- only the current tier's demand nodes connected to a super-sink.

After solving a tier, the prototype commits its used depot supply and road capacity before solving the next tier. It reports demand, served quantity, and unmet quantity for each demand location.

## Correctness boundary

This sequential method maximizes service for each tier in order, subject to the residual capacity left by prior tiers. It is a useful priority-aware baseline, but it does not prove the globally least-cost routing among all flows with the same lexicographic service vector: a route chosen for an earlier tier can constrain later tiers. A stronger joint formulation and global residual optimality certificate are required for that claim.
