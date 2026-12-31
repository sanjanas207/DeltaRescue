#include "deltarescue.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    int from, to, id;
    int64_t capacity, cost;
} Road;

typedef enum { EVENT_CAPACITY, EVENT_COST } EventType;

typedef struct {
    int timestamp;
    EventType type;
    int edge_id;
    int64_t value;
} NetworkEvent;

static const Road initial_roads[] = {
    {0, 1, 100, 10, 2},
    {0, 2, 101, 8, 1},
    {1, 3, 102, 6, 7},
    {2, 3, 103, 7, 4}
};

static bool solve_snapshot(const Road *roads, int count, const char *label) {
    Graph g;
    graph_init(&g, 4);
    for (int i = 0; i < count; ++i) {
        if (!graph_add_edge(&g, roads[i].from, roads[i].to,
                            roads[i].capacity, roads[i].cost, roads[i].id)) {
            printf("[%s] Could not construct network.\n", label);
            return false;
        }
    }
    FlowResult r = min_cost_max_flow(&g, 0, 3);
    printf("[%s] flow=%lld cost=%lld augmentations=%d feasibility=%s\n",
           label, (long long)r.flow, (long long)r.cost,
           r.augmentations, r.feasible ? "PASS" : "FAIL");
    return r.feasible;
}

/*
 * Deterministic event replay prototype:
 * each event creates a fresh network snapshot and invokes the exact solver.
 * This is deliberately the safe recomputation baseline, not CARR repair.
 */
void run_event_demo(void) {
    Road roads[sizeof(initial_roads) / sizeof(initial_roads[0])];
    memcpy(roads, initial_roads, sizeof(initial_roads));

    const NetworkEvent events[] = {
        {10, EVENT_CAPACITY, 103, 2},
        {20, EVENT_COST, 103, 1}
    };
    const int event_count = (int)(sizeof(events) / sizeof(events[0]));

    puts("DeltaRescue deterministic disruption replay");
    solve_snapshot(roads, 4, "t=0 initial");

    for (int e = 0; e < event_count; ++e) {
        bool found = false;
        for (int i = 0; i < 4; ++i) {
            if (roads[i].id != events[e].edge_id) continue;
            if (events[e].type == EVENT_CAPACITY) roads[i].capacity = events[e].value;
            else roads[i].cost = events[e].value;
            found = true;
            break;
        }
        if (!found) {
            printf("[t=%d] ERROR: unknown edge ID %d\n",
                   events[e].timestamp, events[e].edge_id);
            continue;
        }
        printf("[t=%d] event=%s edge_id=%d new_value=%lld; exact recomputation:\n",
               events[e].timestamp,
               events[e].type == EVENT_CAPACITY ? "CAPACITY_CHANGE" : "COST_CHANGE",
               events[e].edge_id, (long long)events[e].value);
        solve_snapshot(roads, 4, "updated");
    }
}
