# Implementation status

## Runnable now
- C11 residual graph with paired forward/reverse edges.
- Edge-ID capacity/cost update helpers.
- Indexed binary min-heap.
- Reduced-cost Dijkstra with node potentials.
- Successive shortest augmenting path min-cost maximum-flow baseline.
- Feasibility verification for the resulting single-source/single-sink flow.
- Demo and CLI test runner.
- Deterministic timestamped capacity/cost event replay (`event-demo`).
- Exact full recomputation after each replayed event.
- Added regression case for a capacity disruption.
- Sequential priority-tier allocation demo with fulfilled/unmet demand reporting.
- Affected-region discovery for a changed road.
- Bellman-Ford-style residual negative-cycle optimality audit.
- CARR pipeline demo with explicit exact fallback and feasibility/optimality checks.

## Not yet implemented
- Globally cost-optimal joint multi-priority model; current tier-by-tier prototype commits earlier tier routing.
- Single capacity-decrease local residual repair prototype with Bellman-Ford rerouting path.
- Feasibility and global residual negative-cycle audit after repair.
- Exact recomputation fallback when local repair/certification fails.
- Global residual negative-cycle audit is implemented for the single-commodity min-cost-flow result; extend and stress-test before treating as a research-grade certificate.
- General-purpose timestamped event priority queue and persistent event replay log.
- OSM ingestion and stable OSM edge-ID mapping.
- FastAPI service, SQLite persistence, and browser map dashboard.
- Benchmark suite and reproducible statistical report.

## Known engineering limitations
- Fixed compile-time bounds: 256 vertices and 4096 residual edges.
- Original forward-edge costs must be nonnegative for zero-initialized potentials.
- The current verifier checks flow conservation and residual-pair consistency; it is not the synopsis's global optimality certificate.
- Capacity reductions that invalidate existing flow reset that edge's current flow; always reset/recompute the full solution after a disruptive update in this prototype.
- The demo/test runner is intentionally small; add randomized and adversarial differential tests before research claims.


## Phase 6 additions
- Two-event deterministic disruption replay with exact recomputation.
- Feasibility and residual optimality audits after each event.
- Regression tests for baseline and reduced-capacity networks.
- Priority, local-CARR, and multi-event replay remain separate CLI demos.
