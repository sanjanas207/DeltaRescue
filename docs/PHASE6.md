# Phase 6 — Integration and regression testing

Added a deterministic two-event capacity-disruption replay. After each event, the updated graph is rebuilt and solved by the exact min-cost max-flow baseline, then checked for flow feasibility and residual negative-cycle optimality. Two small regression cases cover the network before and after a capacity reduction.

Commands:
```powershell
.\build\deltarescue.exe priority-demo
.\build\deltarescue.exe carr-demo
.\build\deltarescue.exe integration-demo
.\build\deltarescue.exe test
```

Important boundary: the priority-tier allocator, single-event local CARR demo, and multi-event exact-recompute replay are separate demonstrations. The event replay is not yet using CARR, and local CARR is not yet integrated with multi-priority demand constraints.
