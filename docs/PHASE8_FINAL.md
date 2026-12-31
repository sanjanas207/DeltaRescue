# Phase 8 — Final reproducible demo and benchmark

## What this phase adds
- Deterministic synthetic benchmark command (`benchmark [output.csv]`).
- A Windows PowerShell validation script that compiles the complete C engine and runs the test suite plus all current demonstrations.
- A consolidated limitations and research-status summary.

## Run everything (Windows / VS Code PowerShell)
Open the **inner `DeltaRescue` project folder** and run:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\run_all.ps1
```

Or run individual commands:

```powershell
New-Item -ItemType Directory -Force build
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic c_engine\*.c -o build\deltarescue.exe
.\build\deltarescue.exe test
.\build\deltarescue.exe demo
.\build\deltarescue.exe event-demo
.\build\deltarescue.exe priority-demo
.\build\deltarescue.exe carr-demo
.\build\deltarescue.exe integration-demo
.\build\deltarescue.exe solve-csv data\sample_network.csv 5 0 3
.\build\deltarescue.exe benchmark results\benchmark.csv
```

The benchmark writes a single CSV row describing a deterministic 40-node synthetic graph averaged over 10 runs. The timing is CPU time measured with standard C `clock()`; it is platform-dependent and should not be compared across machines without controlling hardware, compiler, and system load.

## Open the dashboard
From the project root:

```powershell
python -m http.server 8000
```

Open `http://localhost:8000/dashboard/`. The page is a static sample topology preview. It is not connected to the C solver or live map services.

## Current project status — read this before presenting
Implemented and demonstrated:
- C11 residual graph with paired residual edges and stable edge IDs.
- Indexed binary min-heap and reduced-cost Dijkstra / successive shortest augmenting path baseline.
- Feasibility checking and residual negative-cycle optimality audit.
- Timestamped disruption replay demo using exact recomputation.
- Priority-tier allocation demo.
- A limited local residual repair prototype for a single capacity decrease, with audit and exact fallback.
- OSM XML to directed edge CSV importer for small extracts.
- CSV network loader and command-line solve.
- Static sample SVG dashboard preview.
- Deterministic synthetic benchmark and repeatable validation script.

Not yet implemented / not to be claimed:
- General-purpose dynamic min-cost-flow repair for arbitrary event batches.
- A single integrated CARR + lexicographic priority + multi-event replanning engine.
- Guaranteed asymptotic speedup over full recomputation.
- Live traffic, real road capacities, turn restrictions, full routing semantics, or live Overpass ingestion.
- A backend API connected to a live interactive map/dashboard.
- Large-scale city-network support; current engine limits are 256 nodes and 4096 residual edge records.

## Research reporting guidance
Report actual measured benchmark outputs from `results\benchmark.csv`. Include compiler version, machine, OS, repetitions, graph size, and whether the timing is CPU or wall-clock time. Compare incremental and full-recompute methods only when both are implemented under the same workload and correctness checks. Do not claim a speedup based on the current single synthetic benchmark.
