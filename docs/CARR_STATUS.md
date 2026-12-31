# CARR status — Phase 5

## Implemented
- Initial exact min-cost maximum-flow plan.
- Affected-region discovery from changed road endpoints.
- Capacity-decrease handling on an existing residual-flow state.
- Detection and cancellation of flow exceeding the new capacity.
- Bellman-Ford shortest residual rerouting path (supports negative reverse-edge costs).
- Augmentation along the repair path to preserve the original source-to-sink flow value.
- Feasibility verification after repair.
- Global residual negative-cycle optimality audit.
- Exact recomputation fallback if local repair cannot complete or cannot be certified.

## Demonstration scope
The `carr-demo` currently demonstrates one capacity decrease on a small, fixed, single-commodity network. It is not yet a general event-batch implementation. Cost updates, supply/demand changes, multiple simultaneous disruptions, priority-tier integration, and randomized differential testing remain future work.

## Claim boundary
The demo is designed to show an actual local residual reroute and a global certification gate. Do not claim a general asymptotic speedup or broad correctness from this one scenario. Benchmark against full exact recomputation over many generated cases.
