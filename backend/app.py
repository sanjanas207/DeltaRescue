from pathlib import Path
import csv
import ctypes
import json
import os
from typing import List

from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from fastapi.staticfiles import StaticFiles
from pydantic import BaseModel, Field

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
DATA = ROOT / "data"
LIBRARY = BUILD / ("deltarescue.dll" if os.name == "nt" else "libdeltarescue.so")
ROAD_CSV = DATA / "bengaluru_roads.csv"
NODE_JSON = DATA / "bengaluru_roads.csv.nodes.json"


class EdgeIn(BaseModel):
    id: int
    source: int
    target: int
    capacity: int = Field(ge=0, le=1_000_000)
    cost: int = Field(ge=0, le=1_000_000)


class SolveRequest(BaseModel):
    node_count: int = Field(ge=2, le=256)
    source: int
    sink: int
    edges: List[EdgeIn]


app = FastAPI(title="DeltaRescue API", version="1.1")
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_methods=["*"],
    allow_headers=["*"],
)

_solver = None


def get_solver():
    global _solver
    if _solver is not None:
        return _solver
    if not LIBRARY.exists():
        raise HTTPException(
            503,
            f"C engine library not found: {LIBRARY}. Compile it using the README command.",
        )
    try:
        lib = ctypes.CDLL(str(LIBRARY))
        fn = lib.dr_solve
        I = ctypes.c_int
        LL = ctypes.c_longlong
        fn.argtypes = [
            I, I, I, I,
            ctypes.POINTER(I), ctypes.POINTER(I),
            ctypes.POINTER(LL), ctypes.POINTER(LL), ctypes.POINTER(I),
            ctypes.POINTER(LL), ctypes.POINTER(LL), ctypes.POINTER(I), ctypes.POINTER(I),
        ]
        fn.restype = I
        _solver = fn
        return fn
    except Exception as exc:
        raise HTTPException(500, f"Could not load C engine: {exc}")


@app.get("/api/health")
def health():
    return {
        "status": "ok",
        "engine": "C11",
        "library_exists": LIBRARY.exists(),
        "osm_data_exists": ROAD_CSV.exists() and NODE_JSON.exists(),
    }


@app.get("/api/network")
def get_network():
    """Return the imported OSM road graph and its geographic node coordinates."""
    if not ROAD_CSV.exists() or not NODE_JSON.exists():
        raise HTTPException(
            404,
            "Bengaluru OSM files are missing. Expected data/bengaluru_roads.csv and "
            "data/bengaluru_roads.csv.nodes.json. Run tools/osm_to_csv.py first.",
        )
    try:
        with NODE_JSON.open("r", encoding="utf-8") as f:
            metadata = json.load(f)
        with ROAD_CSV.open("r", encoding="utf-8-sig", newline="") as f:
            reader = csv.DictReader(f)
            edges = [
                {
                    "id": int(row["edge_id"]),
                    "source": int(row["from"]),
                    "target": int(row["to"]),
                    "capacity": int(row["capacity"]),
                    "cost": int(row["cost"]),
                }
                for row in reader
            ]
        nodes = metadata.get("coordinates", [])
        if not nodes or not edges:
            raise ValueError("The OSM files contain no nodes or edges.")
        if len(nodes) > 256 or len(edges) > 2048:
            raise ValueError("The imported network exceeds the C engine limits.")
        return {
            "name": "Bengaluru OSM extract",
            "node_count": len(nodes),
            "edge_count": len(edges),
            "nodes": nodes,
            "edges": edges,
            "capacity_cost_note": (
                "Road geometry is imported from OpenStreetMap. Capacities and costs "
                "are illustrative estimates assigned by the importer, not live traffic data."
            ),
        }
    except HTTPException:
        raise
    except Exception as exc:
        raise HTTPException(500, f"Could not read Bengaluru OSM network: {exc}")


@app.post("/api/solve")
def solve(req: SolveRequest):
    if (
        req.source < 0 or req.source >= req.node_count
        or req.sink < 0 or req.sink >= req.node_count
        or req.source == req.sink
    ):
        raise HTTPException(422, "Source and sink must be different valid node indices.")
    if not req.edges or len(req.edges) > 2048:
        raise HTTPException(422, "Provide between 1 and 2048 directed edges.")
    ids = [e.id for e in req.edges]
    if len(ids) != len(set(ids)):
        raise HTTPException(422, "Edge IDs must be unique.")
    if any(
        e.source < 0 or e.source >= req.node_count
        or e.target < 0 or e.target >= req.node_count
        or e.source == e.target
        for e in req.edges
    ):
        raise HTTPException(422, "Every edge must connect two different valid nodes.")

    fn = get_solver()
    I, LL = ctypes.c_int, ctypes.c_longlong
    m = len(req.edges)
    fr = (I * m)(*[e.source for e in req.edges])
    to = (I * m)(*[e.target for e in req.edges])
    cap = (LL * m)(*[e.capacity for e in req.edges])
    cost = (LL * m)(*[e.cost for e in req.edges])
    edge_ids = (I * m)(*[e.id for e in req.edges])
    flow, total_cost, feasible, aug = LL(0), LL(0), I(0), I(0)
    code = fn(
        req.node_count, m, req.source, req.sink,
        fr, to, cap, cost, edge_ids,
        ctypes.byref(flow), ctypes.byref(total_cost),
        ctypes.byref(feasible), ctypes.byref(aug),
    )
    if code:
        raise HTTPException(400, f"C engine rejected the network (error {code}).")
    return {
        "flow": flow.value,
        "cost": total_cost.value,
        "feasible": bool(feasible.value),
        "augmentations": aug.value,
        "engine": "C11",
        "nodes": req.node_count,
        "edges": m,
    }


# Keep this mount last so /api routes are registered before the static dashboard.
app.mount("/", StaticFiles(directory=ROOT / "dashboard", html=True), name="dashboard")
