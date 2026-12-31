#include "deltarescue.h"

/*
 * For a fixed flow value, a feasible flow is min-cost iff its residual
 * network contains no negative-cost directed cycle. Initialize all
 * distances to zero so cycles in any component are detectable.
 */
bool graph_check_no_negative_cycle(const Graph *g) {
    if (!g || g->n <= 0) return false;
    int64_t dist[DR_MAX_NODES] = {0};

    for (int pass = 0; pass < g->n; ++pass) {
        bool changed = false;
        for (int u = 0; u < g->n; ++u) {
            for (int ei = g->head[u]; ei != -1; ei = g->edges[ei].next) {
                const Edge *e = &g->edges[ei];
                if (e->cap <= 0) continue;
                if (dist[u] <= -DR_INF + e->cost) {
                    int64_t candidate = dist[u] + e->cost;
                    if (candidate < dist[e->to]) {
                        dist[e->to] = candidate;
                        changed = true;
                        if (pass == g->n - 1) return false;
                    }
                }
            }
        }
        if (!changed) return true;
    }
    return true;
}
