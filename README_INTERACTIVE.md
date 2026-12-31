# DeltaRescue Interactive Demo (C11 + FastAPI)

## Prerequisites
- GCC from MSYS2/MinGW available as `gcc`
- Python 3.10+
- Internet access once to install FastAPI and Uvicorn

## Windows setup
Open PowerShell in this inner `DeltaRescue` folder.

1. Build the C engine DLL:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\build_engine.ps1
```

2. Install backend packages:

```powershell
python -m pip install -r backend\requirements.txt
```

3. Start the API and dashboard together:

```powershell
python -m uvicorn backend.app:app --host 127.0.0.1 --port 8000
```

4. Open:

`http://127.0.0.1:8000/`

## Interacting with the demo
- Select a road segment in the network diagram.
- Change its capacity or cost and click **Apply changes**.
- Or click **Block road** to set its capacity to zero.
- Select source and destination nodes.
- Click **Replan with C engine**.
- Flow, minimum cost, augmentation count, and feasibility are returned from the C11 engine.

## Architecture
- C11: existing residual-network min-cost maximum-flow implementation.
- `c_engine/api.c`: narrow C ABI exported for Python `ctypes`.
- FastAPI: validates input and calls the compiled C library.
- Browser JavaScript: interactive SVG network editor and results display.

## Scope / limitations
This is a local interactive prototype. It uses a five-node illustrative network, not a live road map. The browser can edit edge capacity and cost and submit a fresh network to the C min-cost max-flow solver. It currently performs a fresh exact solve on each request; it does not yet invoke the local CARR repair prototype, priority-tier allocation, or the multi-event replay implementation. There is no authentication or production deployment hardening.
