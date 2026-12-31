#include "deltarescue.h"
#include <stdio.h>
#include <string.h>

/*
 * Priority-tier allocation prototype.
 *
 * For each priority tier (1 = most urgent), construct a single-commodity
 * min-cost max-flow network containing only that tier's demand arcs.
 * Commit the resulting road/depot usage before solving the next tier.
 *
 * This guarantees lexicographic service maximization by tier in this
 * sequential model. It does NOT guarantee globally minimum transport cost
 * across all tiers for a fixed service vector; a future joint optimization
 * and CARR certification stage is required for that stronger claim.
 */

typedef struct {
    int from, to, id;
    int64_t capacity, cost;
} PriorityRoad;

typedef struct {
    int node;
    int priority;
    int64_t demand;
    const char *name;
} PriorityDemand;

typedef struct {
    int node;
    int64_t supply;
} Depot;

static int run_tier(const Depot *depots, int depot_count,
                    const PriorityRoad *roads, int road_count,
                    const PriorityDemand *demands, int demand_count,
                    int tier, int64_t *remaining_supply,
                    int64_t *remaining_road_capacity,
                    int64_t *served_by_demand, int64_t *tier_cost) {
    const int source = 0;
    const int sink = 9;
    Graph g;
    graph_init(&g, 10);

    int edge_id = 1000;
    for (int i = 0; i < depot_count; ++i) {
        if (!graph_add_edge(&g, source, depots[i].node,
                            remaining_supply[i], 0, edge_id++)) return 0;
    }

    int road_edge_ids[16];
    if (road_count > 16) return 0;
    for (int i = 0; i < road_count; ++i) {
        road_edge_ids[i] = edge_id++;
        if (!graph_add_edge(&g, roads[i].from, roads[i].to,
                            remaining_road_capacity[i], roads[i].cost,
                            road_edge_ids[i])) return 0;
    }

    int demand_edge_ids[16];
    if (demand_count > 16) return 0;
    for (int i = 0; i < demand_count; ++i) {
        demand_edge_ids[i] = -1;
        if (demands[i].priority == tier) {
            demand_edge_ids[i] = edge_id++;
            if (!graph_add_edge(&g, demands[i].node, sink,
                                demands[i].demand, 0,
                                demand_edge_ids[i])) return 0;
        }
    }

    FlowResult result = min_cost_max_flow(&g, source, sink);
    if (!result.feasible) return 0;

    /* Commit only original-arc flow from this priority tier. */
    for (int i = 0; i < depot_count; ++i) {
        for (int e = 0; e < g.edge_count; ++e)
            if (g.edges[e].original && g.edges[e].edge_id == 1000 + i)
                remaining_supply[i] -= g.edges[e].flow;
    }
    for (int i = 0; i < road_count; ++i) {
        for (int e = 0; e < g.edge_count; ++e)
            if (g.edges[e].original && g.edges[e].edge_id == road_edge_ids[i])
                remaining_road_capacity[i] -= g.edges[e].flow;
    }
    for (int i = 0; i < demand_count; ++i) {
        if (demand_edge_ids[i] < 0) continue;
        for (int e = 0; e < g.edge_count; ++e)
            if (g.edges[e].original && g.edges[e].edge_id == demand_edge_ids[i])
                served_by_demand[i] = g.edges[e].flow;
    }
    *tier_cost = result.cost;
    return 1;
}

void run_priority_demo(void) {
    const Depot depots[] = {
        {1, 8},
        {2, 7}
    };
    const PriorityRoad roads[] = {
        {1, 3, 11, 6, 1},
        {2, 3, 12, 5, 2},
        {3, 4, 13, 7, 2},
        {1, 5, 14, 4, 3},
        {2, 5, 15, 5, 1},
        {4, 6, 16, 7, 1},
        {5, 7, 17, 7, 2}
    };
    const PriorityDemand demands[] = {
        {6, 1, 6, "Hospital A"},
        {7, 2, 5, "Shelter B"},
        {4, 3, 4, "Clinic C"}
    };

    int64_t supply_left[2] = {depots[0].supply, depots[1].supply};
    int64_t road_left[7];
    for (int i = 0; i < 7; ++i) road_left[i] = roads[i].capacity;
    int64_t served[3] = {0, 0, 0};
    int64_t total_cost = 0;

    puts("DeltaRescue priority-aware allocation demo");
    puts("Priority 1 is most urgent; tiers are solved in order.");
    for (int tier = 1; tier <= 3; ++tier) {
        int64_t tier_cost = 0;
        if (!run_tier(depots, 2, roads, 7, demands, 3, tier,
                      supply_left, road_left, served, &tier_cost)) {
            printf("Priority %d: solver/feasibility failure\n", tier);
            return;
        }
        total_cost += tier_cost;
        int64_t tier_demand = 0, tier_served = 0;
        for (int i = 0; i < 3; ++i) if (demands[i].priority == tier) {
            tier_demand += demands[i].demand;
            tier_served += served[i];
            printf("  %s: demand=%lld served=%lld unmet=%lld\n",
                   demands[i].name, (long long)demands[i].demand,
                   (long long)served[i],
                   (long long)(demands[i].demand - served[i]));
        }
        printf("Priority %d summary: served=%lld/%lld cost=%lld\n",
               tier, (long long)tier_served, (long long)tier_demand,
               (long long)tier_cost);
    }
    printf("Total delivered: %lld\n",
           (long long)(served[0] + served[1] + served[2]));
    printf("Total transport cost across tier solves: %lld\n",
           (long long)total_cost);
    printf("Remaining depot supply: %lld, %lld\n",
           (long long)supply_left[0], (long long)supply_left[1]);
}
