#include "deltarescue.h"
#include <stdio.h>
#include <string.h>

typedef struct { int from, to, id; int64_t capacity, cost; } CarrRoad;

static const CarrRoad base_roads[] = {
    {0, 1, 100, 12, 2},
    {0, 2, 101, 8, 1},
    {1, 3, 102, 12, 7},
    {2, 3, 103, 7, 4},
    {3, 4, 104, 15, 0}
};

static int find_original_edge(const Graph *g, int edge_id, int *tail) {
    for (int u = 0; u < g->n; ++u)
        for (int ei = g->head[u]; ei != -1; ei = g->edges[ei].next)
            if (g->edges[ei].original && g->edges[ei].edge_id == edge_id) {
                if (tail) *tail = u;
                return ei;
            }
    return -1;
}

static int discover_affected(const CarrRoad *roads, int m, int n,
                             int a, int b, bool affected[DR_MAX_NODES]) {
    int q[DR_MAX_NODES], front = 0, back = 0;
    memset(affected, 0, DR_MAX_NODES * sizeof(bool));
    affected[a] = affected[b] = true;
    q[back++] = a;
    if (b != a) q[back++] = b;
    while (front < back) {
        int u = q[front++];
        for (int i = 0; i < m; ++i) {
            int v = roads[i].from == u ? roads[i].to :
                    (roads[i].to == u ? roads[i].from : -1);
            if (v >= 0 && v < n && !affected[v]) {
                affected[v] = true;
                q[back++] = v;
            }
        }
    }
    int count = 0;
    for (int i = 0; i < n; ++i) if (affected[i]) ++count;
    return count;
}

/* Bellman-Ford shortest residual path; supports negative reverse-edge costs. */
static bool residual_shortest_path(const Graph *g, int source, int target,
                                   int parent[DR_MAX_NODES]) {
    int64_t dist[DR_MAX_NODES];
    for (int i = 0; i < g->n; ++i) { dist[i] = DR_INF; parent[i] = -1; }
    dist[source] = 0;
    for (int pass = 0; pass < g->n - 1; ++pass) {
        bool changed = false;
        for (int u = 0; u < g->n; ++u) {
            if (dist[u] == DR_INF) continue;
            for (int ei = g->head[u]; ei != -1; ei = g->edges[ei].next) {
                const Edge *e = &g->edges[ei];
                if (e->cap <= 0) continue;
                int64_t cand = dist[u] + e->cost;
                if (cand < dist[e->to]) {
                    dist[e->to] = cand;
                    parent[e->to] = ei;
                    changed = true;
                }
            }
        }
        if (!changed) break;
    }
    return dist[target] != DR_INF;
}

/*
 * Repair one capacity decrease while preserving the old s-t flow value:
 * cancel the excess on the changed edge, then reroute the same quantity
 * from its tail to its head through the residual network.
 */
static bool repair_capacity_decrease(Graph *g, int edge_id, int64_t new_capacity,
                                     int64_t *rerouted) {
    int tail = -1;
    int ei = find_original_edge(g, edge_id, &tail);
    if (ei < 0 || new_capacity < 0) return false;
    Edge *e = &g->edges[ei];
    int head = e->to;
    int rev = e->rev;
    int64_t old_flow = e->flow;
    if (new_capacity >= old_flow) {
        e->cap = new_capacity - old_flow;
        *rerouted = 0;
        return true;
    }

    int64_t excess = old_flow - new_capacity;
    e->flow = new_capacity;
    e->cap = 0;
    g->edges[rev].flow = -new_capacity;
    g->edges[rev].cap = new_capacity;

    int parent[DR_MAX_NODES];
    if (!residual_shortest_path(g, tail, head, parent)) return false;

    int64_t bottleneck = DR_INF;
    for (int v = head; v != tail; ) {
        int pe = parent[v];
        if (pe < 0) return false;
        if (g->edges[pe].cap < bottleneck) bottleneck = g->edges[pe].cap;
        /* The predecessor is the reverse edge's destination. */
        v = g->edges[g->edges[pe].rev].to;
    }
    if (bottleneck < excess) return false;

    for (int v = head; v != tail; ) {
        int pe = parent[v];
        int pr = g->edges[pe].rev;
        g->edges[pe].cap -= excess;
        g->edges[pe].flow += excess;
        g->edges[pr].cap += excess;
        g->edges[pr].flow -= excess;
        v = g->edges[pr].to;
    }
    *rerouted = excess;
    return true;
}

static int64_t current_cost(const Graph *g) {
    int64_t total = 0;
    for (int i = 0; i < g->edge_count; ++i)
        if (g->edges[i].original)
            total += g->edges[i].flow * g->edges[i].cost;
    return total;
}

void run_carr_demo(void) {
    CarrRoad updated[sizeof(base_roads)/sizeof(base_roads[0])];
    memcpy(updated, base_roads, sizeof(base_roads));
    Graph g;
    graph_init(&g, 5);
    for (int i = 0; i < 5; ++i)
        if (!graph_add_edge(&g, updated[i].from, updated[i].to,
                            updated[i].capacity, updated[i].cost, updated[i].id)) {
            puts("Network construction failed."); return;
        }

    puts("DeltaRescue CARR local-repair demonstration");
    FlowResult initial = min_cost_max_flow(&g, 0, 4);
    printf("Initial exact plan: flow=%lld cost=%lld feasibility=%s\n",
           (long long)initial.flow, (long long)initial.cost,
           initial.feasible ? "PASS" : "FAIL");
    if (!initial.feasible || !graph_check_no_negative_cycle(&g)) {
        puts("Initial solution failed verification."); return;
    }

    puts("Disruption: edge 103 capacity decreases from 7 to 5.");
    updated[3].capacity = 5;
    bool affected[DR_MAX_NODES];
    int affected_count = discover_affected(updated, 5, 5, 2, 3, affected);
    printf("Affected region: %d/5 nodes\n", affected_count);

    int64_t rerouted = 0;
    bool repaired = repair_capacity_decrease(&g, 103, 5, &rerouted);
    if (!repaired) {
        puts("Local repair failed; invoking exact recomputation fallback.");
        graph_init(&g, 5);
        for (int i = 0; i < 5; ++i)
            graph_add_edge(&g, updated[i].from, updated[i].to,
                           updated[i].capacity, updated[i].cost, updated[i].id);
        FlowResult fallback = min_cost_max_flow(&g, 0, 4);
        bool feasible = fallback.feasible &&
                        graph_check_feasible(&g, 0, 4, fallback.flow);
        bool optimal = feasible && graph_check_no_negative_cycle(&g);
        printf("Fallback flow=%lld cost=%lld feasibility=%s optimality=%s\n",
               (long long)fallback.flow, (long long)fallback.cost,
               feasible ? "PASS" : "FAIL", optimal ? "PASS" : "FAIL");
        puts((feasible && optimal) ? "Final status: CERTIFIED_EXACT_FALLBACK"
                                  : "Final status: NOT_CERTIFIED");
        return;
    }

    printf("Local repair rerouted: %lld units\n", (long long)rerouted);
    int64_t repaired_cost = current_cost(&g);
    bool feasible = graph_check_feasible(&g, 0, 4, initial.flow);
    bool optimal = feasible && graph_check_no_negative_cycle(&g);
    printf("Repaired plan: flow=%lld cost=%lld\n",
           (long long)initial.flow, (long long)repaired_cost);
    printf("Feasibility audit: %s\n", feasible ? "PASS" : "FAIL");
    printf("Global residual optimality audit: %s\n", optimal ? "PASS" : "FAIL");

    if (feasible && optimal)
        puts("Final status: CERTIFIED_LOCAL_REPAIR");
    else {
        puts("Local repair could not be certified; invoking exact fallback.");
        graph_init(&g, 5);
        for (int i = 0; i < 5; ++i)
            graph_add_edge(&g, updated[i].from, updated[i].to,
                           updated[i].capacity, updated[i].cost, updated[i].id);
        FlowResult fallback = min_cost_max_flow(&g, 0, 4);
        bool fb_ok = fallback.feasible &&
                     graph_check_feasible(&g, 0, 4, fallback.flow) &&
                     graph_check_no_negative_cycle(&g);
        printf("Fallback flow=%lld cost=%lld status=%s\n",
               (long long)fallback.flow, (long long)fallback.cost,
               fb_ok ? "CERTIFIED_EXACT_FALLBACK" : "NOT_CERTIFIED");
    }
}
