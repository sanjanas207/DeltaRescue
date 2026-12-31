#include "deltarescue.h"
#include <stdio.h>
#include <stdbool.h>
typedef struct { int from, to, id; int64_t cap, cost; } Road;

static bool solve_roads(const Road *roads, int m, FlowResult *result, Graph *g) {
    graph_init(g, 5);
    for (int i=0; i<m; ++i)
        if (!graph_add_edge(g, roads[i].from, roads[i].to, roads[i].cap,
                            roads[i].cost, roads[i].id)) return false;
    *result = min_cost_max_flow(g, 0, 4);
    return result->feasible &&
           graph_check_feasible(g, 0, 4, result->flow) &&
           graph_check_no_negative_cycle(g);
}

void run_integration_demo(void) {
    Road roads[] = {
        {0,1,200,12,2}, {0,2,201,8,1},
        {1,3,202,12,7}, {2,3,203,7,4}, {3,4,204,15,0}
    };
    const int m=(int)(sizeof(roads)/sizeof(roads[0]));
    FlowResult r; Graph g;
    puts("DeltaRescue Phase 6 integration and regression demo");
    if (!solve_roads(roads,m,&r,&g)) { puts("Initial solve/audit FAILED"); return; }
    printf("Initial plan: flow=%lld cost=%lld feasibility=PASS optimality=PASS\n",
           (long long)r.flow,(long long)r.cost);
    const int ids[]={203,202};
    const int64_t caps[]={5,8};
    for (int event=0; event<2; ++event) {
        for (int i=0;i<m;++i) if (roads[i].id==ids[event]) roads[i].cap=caps[event];
        FlowResult updated; Graph updated_graph;
        if (!solve_roads(roads,m,&updated,&updated_graph)) {
            printf("Event %d: solve/audit FAILED\n",event+1); return;
        }
        printf("Event %d: edge %d capacity -> %lld | flow=%lld cost=%lld | "
               "feasibility=PASS optimality=PASS\n",
               event+1,ids[event],(long long)caps[event],
               (long long)updated.flow,(long long)updated.cost);
    }
    puts("Status: sequential event replay verified using exact recomputation.");
    puts("Note: local CARR and priority allocation remain separate demos in this build.");
}
