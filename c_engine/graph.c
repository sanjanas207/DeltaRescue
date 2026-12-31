#include "deltarescue.h"
#include <stdio.h>
#include <string.h>

void graph_init(Graph *g, int n) {
    memset(g, 0, sizeof(*g));
    if (n < 0 || n > DR_MAX_NODES) n = 0;
    g->n = n;
    for (int i = 0; i < DR_MAX_NODES; ++i) g->head[i] = -1;
}

bool graph_add_edge(Graph *g, int from, int to, int64_t cap, int64_t cost, int edge_id) {
    if (!g || from < 0 || to < 0 || from >= g->n || to >= g->n ||
        cap < 0 || g->edge_count + 2 > DR_MAX_EDGES || cost < 0) return false;
    int f = g->edge_count, r = f + 1;
    g->edges[f] = (Edge){ .to=to, .next=g->head[from], .rev=r, .edge_id=edge_id,
                          .cap=cap, .cost=cost, .flow=0, .original=true };
    g->head[from] = f;
    g->edges[r] = (Edge){ .to=from, .next=g->head[to], .rev=f, .edge_id=edge_id,
                          .cap=0, .cost=-cost, .flow=0, .original=false };
    g->head[to] = r;
    g->edge_count += 2;
    return true;
}

bool graph_update_capacity(Graph *g, int edge_id, int64_t new_capacity) {
    if (!g || new_capacity < 0) return false;
    for (int i=0; i<g->edge_count; ++i) {
        Edge *e=&g->edges[i];
        if (e->original && e->edge_id==edge_id) {
            int64_t used = e->flow;
            if (used < 0) return false;
            e->cap = new_capacity > used ? new_capacity-used : 0;
            if (new_capacity < used) {
                /* Invalidate the current flow pair; caller must exact-recompute. */
                g->edges[e->rev].cap = 0;
                e->flow = 0;
                g->edges[e->rev].flow = 0;
            }
            return true;
        }
    }
    return false;
}

bool graph_update_cost(Graph *g, int edge_id, int64_t new_cost) {
    if (!g || new_cost < 0) return false;
    for (int i=0; i<g->edge_count; ++i) {
        Edge *e=&g->edges[i];
        if (e->original && e->edge_id==edge_id) {
            e->cost=new_cost;
            g->edges[e->rev].cost=-new_cost;
            return true;
        }
    }
    return false;
}

void graph_reset_flow(Graph *g) {
    for (int i=0; i<g->edge_count; ++i) {
        if (g->edges[i].original) {
            int r=g->edges[i].rev;
            g->edges[i].flow=0;
            g->edges[i].cap += g->edges[r].cap;
            g->edges[r].cap=0;
            g->edges[r].flow=0;
        }
    }
}

bool graph_check_feasible(const Graph *g, int source, int sink, int64_t expected_flow) {
    if (!g || source<0 || sink<0 || source>=g->n || sink>=g->n) return false;
    int64_t balance[DR_MAX_NODES]={0};
    for (int i=0; i<g->edge_count; ++i) {
        const Edge *e=&g->edges[i];
        if (!e->original) continue;
        int from=-1;
        /* Recover tail from adjacency lists; graph is small and this is a verifier. */
        for (int u=0; u<g->n && from<0; ++u)
            for (int k=g->head[u]; k!=-1; k=g->edges[k].next)
                if (k==i) { from=u; break; }
        if (from<0 || e->flow<0 || e->flow > e->flow + e->cap) return false;
        int64_t original_cap=e->flow + e->cap;
        if (e->flow>original_cap) return false;
        balance[from]-=e->flow;
        balance[e->to]+=e->flow;
        if (g->edges[e->rev].cap != e->flow) return false;
    }
    for (int v=0; v<g->n; ++v) {
        int64_t want = (v==source) ? -expected_flow : (v==sink ? expected_flow : 0);
        if (balance[v]!=want) return false;
    }
    return true;
}
