# Deploy the DeltaRescue dashboard on Vercel

The frontend is a static HTML/JavaScript application. The C11 engine and FastAPI backend must run as a separate service (for example, Render).

1. Deploy the repository's FastAPI service using the root `render.yaml` blueprint.
2. Copy the deployed service URL, for example `https://deltarescue-api.onrender.com`.
3. In `dashboard/config.js`, set `window.DELTARESCUE_API_BASE` to that URL (without a trailing slash).
4. Import the repository into Vercel and set the project **Root Directory** to `dashboard`. No build command is required; the output is the directory itself.
5. Deploy. The dashboard will call the remote backend for `/api/health`, `/api/network`, and `/api/solve`.

For local development, leave `DELTARESCUE_API_BASE` empty and run the FastAPI application from the project root as described in `README_INTERACTIVE.md`.

## Important limitations
- The API currently returns aggregate flow, cost, augmentation count and feasibility, not per-road flow values. The map therefore visualizes the input network, not a certified per-road allocation.
- The interactive endpoint performs a fresh exact solve. It does not currently call CARR or the priority-tier demo.
- OSM-derived capacities and costs are illustrative estimates, not live traffic or validated emergency logistics data.
- The C engine has fixed graph-size limits. This deployment is an academic demonstration, not an emergency dispatch system.
