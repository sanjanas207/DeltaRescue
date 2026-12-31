# Phase 7 — Road-network import and preview

## Added
- `tools/osm_to_csv.py`: standard-library OSM XML importer. It filters common drivable highway classes, splits ways into directed segments, respects `oneway`, remaps OSM node IDs to compact indices, and writes edge CSV plus coordinate metadata.
- `graph_load_csv` in `c_engine/import.c`.
- `solve-csv <file> <node_count> <source> <sink>` CLI command.
- `dashboard/index.html`: lightweight local SVG network preview for the bundled illustrative sample.

## Windows quick start
From the inner `DeltaRescue` directory:

```powershell
New-Item -ItemType Directory -Force build
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic c_engine\*.c -o build\deltarescue.exe
.\build\deltarescue.exe test
.\build\deltarescue.exe solve-csv data\sample_network.csv 5 0 3
```

Convert an OSM XML extract (keep it small: the current C engine limit is 256 nodes):

```powershell
python tools\osm_to_csv.py path\to\small-area.osm data\roads.csv
.\build\deltarescue.exe solve-csv data\roads.csv <node_count> 0 <sink_index>
```

The converter prints the node count. Source and sink are compact indices in the generated file. Coordinate metadata is written to `roads.csv.nodes.json`.

## Dashboard preview
Open `dashboard/index.html` in a browser. If the browser blocks local CSV loading, start a local static server from the project root:

```powershell
python -m http.server 8000
```

Then visit `http://localhost:8000/dashboard/`.

## Important limitations
- This is OSM XML ingestion, not live Overpass querying or live traffic.
- The importer uses simplified class-level capacity and approximate distance-derived cost values. They are placeholders for experiments, not measured road capacities or travel times.
- OSM ways are represented as independent directed segments; turn restrictions, lanes, junction semantics, access subtleties, and route geometry are not modeled.
- The C engine is currently capped at 256 nodes and 4096 residual edge records. Large city extracts must be clipped or the engine limits redesigned.
- The dashboard is a sample SVG preview, not yet a live interactive map, backend API, or operational dispatch interface.
- Multi-event replay still uses exact recomputation. The CARR repair prototype and priority-tier allocation remain separate demonstrations.
