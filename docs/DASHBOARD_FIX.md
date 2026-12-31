# Dashboard display fix

The sample dashboard now splits Windows/Unix CSV line endings correctly, so it reads the five CSV edge rows rather than showing zero edges. Directed road segments have arrowheads, and hovering a segment shows its capacity, cost, and edge ID.

From the inner project root, restart the local server if it is already running:

```powershell
python -m http.server 8000
```

Then open `http://localhost:8000/dashboard/` and refresh the page. Expected network details: **5 nodes · 5 directed edges**.
