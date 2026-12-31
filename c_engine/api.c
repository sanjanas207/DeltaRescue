#include "deltarescue.h"
#ifdef _WIN32
#define DR_EXPORT __declspec(dllexport)
#else
#define DR_EXPORT __attribute__((visibility("default")))
#endif

DR_EXPORT int dr_solve(int n, int m, int source, int sink,
                       const int *from, const int *to,
                       const long long *capacity, const long long *cost,
                       const int *edge_id,
                       long long *out_flow, long long *out_cost,
                       int *out_feasible, int *out_augmentations) {
    if (n < 2 || n > DR_MAX_NODES || m < 0 || m > DR_MAX_EDGES/2 ||
        source < 0 || source >= n || sink < 0 || sink >= n || source == sink)
        return 1;
    Graph g;
    graph_init(&g, n);
    for (int i = 0; i < m; ++i) {
        if (from[i] < 0 || from[i] >= n || to[i] < 0 || to[i] >= n ||
            capacity[i] < 0 || cost[i] < 0 ||
            !graph_add_edge(&g, from[i], to[i], (int64_t)capacity[i],
                            (int64_t)cost[i], edge_id[i]))
            return 2;
    }
    FlowResult result = min_cost_max_flow(&g, source, sink);
    *out_flow = (long long)result.flow;
    *out_cost = (long long)result.cost;
    *out_feasible = result.feasible ? 1 : 0;
    *out_augmentations = result.augmentations;
    return 0;
}
