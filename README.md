# DeltaRescue

**Certified Incremental Replanning for Priority-Aware Emergency Supply Networks**

This repository is a runnable C-first prototype. The algorithm engine is written in **C** (not C++). It includes a residual network, indexed binary min-heap, successive-shortest-augmenting-path min-cost maximum flow, feasibility checks, update handling with a safe exact-recompute fallback, a small CLI demo, and tests.

## Quick start

### Requirements
- GCC or Clang with C11 support
- Make (optional)

### Build and run
```bash
make
./build/deltarescue demo
./build/deltarescue test
./build/deltarescue event-demo
./build/deltarescue priority-demo
./build/deltarescue carr-demo
./build/deltarescue integration-demo
```

Or compile directly:
```bash
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic c_engine/*.c -o deltarescue
./deltarescue demo
```

## What's implemented

- Directed capacitated residual graph with paired forward/reverse edges.
- Stable integer edge IDs and lookup by ID.
- Indexed binary min-heap with decrease-key.
- Dijkstra using reduced costs and node potentials.
- Successive shortest augmenting path (SSAP) min-cost maximum flow.
- Flow conservation and capacity feasibility checks.
- Capacity/cost update API.
- Conservative dynamic-update behavior: update the network, attempt to retain a feasible flow where possible, then run exact recomputation to guarantee a valid current solution. The event replay currently uses exact recomputation after every update. It is the safe baseline against which CARR will be compared, not a local-repair implementation.
- Deterministic demo and regression tests.
- Sequential priority-tier allocation demo with fulfilled/unmet demand reporting (`priority-demo`).
- Affected-region discovery for a road disruption.
- Residual negative-cycle audit for min-cost optimality.
- CARR capacity-decrease repair prototype with residual rerouting and exact fallback (`carr-demo`).
- Two-event exact-recomputation integration demo with feasibility and optimality audits (`integration-demo`).
- Timestamp-ordered capacity/cost disruption replay with exact recomputation after each event (`event-demo`).

## Important research boundary

The synopsis proposes a Certified Affected Residual Repair (CARR) pipeline and a global residual optimality audit. This version gives you a working exact baseline and a safe update/recompute workflow. The global residual negative-cycle audit is implemented for the current single-commodity min-cost-flow network. The local imbalance-repair routine is not yet implemented: `carr-demo` deliberately reports this and uses exact recomputation. Thus this is a CARR pipeline demonstrator with a certified exact fallback, not a completed incremental-repair algorithm. Do not describe the prototype as having a completed CARR certification implementation until those modules and their tests are added.

The synopsis lists C++17 (preferred) or Rust for the engine; this project deliberately uses C because that is the language selected for implementation. Confirm this deviation with your project mentor before final submission.

## Priority handling

This first executable baseline models a single source and sink with a maximum-flow objective and minimum transport cost among maximum flows. A sequential priority-tier prototype is now available via `priority-demo`: each tier is maximized before the next tier is considered, with remaining depot and road capacity carried forward. This gives lexicographic tier service in this sequential model. It does not guarantee globally minimum transport cost across all tiers for a fixed service vector, because earlier-tier route choices are committed. A joint optimization/certification design remains future work.

## Project layout

- `c_engine/` — C algorithm engine and CLI
- `tests/` — test entry point (also available through CLI)
- `backend/` — minimal Python API adapter scaffold
- `data/` — sample network input
- `docs/` — architecture and implementation status

## Input format

The demo is built into the program. The sample CSV is a human-readable copy of the demo network:
`from,to,capacity,cost,edge_id`

## Safety note

This is an academic prototype, not an operational emergency dispatch system. Road capacities and costs are abstractions; real deployment requires validated data, domain review, human oversight, and field testing.

## Phase 7 additions

- Small OSM XML to CSV importer: `python tools/osm_to_csv.py input.osm data/roads.csv`
- CSV network loader and CLI: `build/deltarescue.exe solve-csv data/sample_network.csv 5 0 3`
- Lightweight SVG sample network preview: open `dashboard/index.html` (or serve project root with `python -m http.server 8000`).

See `docs/PHASE7.md` for Windows commands and limitations. The importer uses approximate class-based capacities/costs and is intended for small experimental extracts only.


## Phase 8 final validation

Run `powershell -ExecutionPolicy Bypass -File scripts\\run_all.ps1` from the inner project folder. It compiles the engine, runs all demos, and writes a deterministic synthetic benchmark CSV to `results\\benchmark.csv`. See `docs/PHASE8_FINAL.md` for scope and limitations.


## Interactive application
See `README_INTERACTIVE.md` for the C11 DLL + FastAPI + interactive browser dashboard setup.
