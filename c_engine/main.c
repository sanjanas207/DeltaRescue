#include "deltarescue.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void run_demo(void) {
    Graph g; graph_init(&g,4);
    graph_add_edge(&g,0,1,10,2,100);
    graph_add_edge(&g,0,2,8,1,101);
    graph_add_edge(&g,1,3,6,7,102);
    graph_add_edge(&g,2,3,7,4,103);
    FlowResult r=min_cost_max_flow(&g,0,3);
    printf("DeltaRescue exact baseline demo\n");
    printf("Maximum flow: %lld\n",(long long)r.flow);
    printf("Minimum cost: %lld\n",(long long)r.cost);
    printf("Augmentations: %d\n",r.augmentations);
    printf("Feasibility check: %s\n",r.feasible?"PASS":"FAIL");
}
void run_tests(void) {
    int passed=0, total=0;
    Graph g; graph_init(&g,4);
    total++; if(graph_add_edge(&g,0,1,10,2,1)) passed++;
    total++; if(graph_add_edge(&g,0,2,8,1,2)) passed++;
    total++; if(graph_add_edge(&g,1,3,6,7,3)) passed++;
    total++; if(graph_add_edge(&g,2,3,7,4,4)) passed++;
    FlowResult r=min_cost_max_flow(&g,0,3);
    total++; if(r.feasible && r.flow==13 && r.cost==89) passed++;
    total++; if(graph_update_cost(&g,4,3)) passed++;

    Graph h; graph_init(&h,4);
    graph_add_edge(&h,0,1,10,2,100);
    graph_add_edge(&h,0,2,8,1,101);
    graph_add_edge(&h,1,3,6,7,102);
    graph_add_edge(&h,2,3,2,4,103);
    FlowResult disrupted=min_cost_max_flow(&h,0,3);
    total++; if(disrupted.feasible && disrupted.flow==8 && disrupted.cost==64) passed++;

    printf("Tests: %d/%d passed\n",passed,total);
    if(passed!=total) printf("WARNING: one or more tests failed.\n");
}
int main(int argc,char **argv) {
    if(argc==6 && strcmp(argv[1],"solve-csv")==0) {
        int nodes=atoi(argv[3]), source=atoi(argv[4]), sink=atoi(argv[5]);
        Graph imported;
        if(nodes<2 || nodes>DR_MAX_NODES || source<0 || sink<0 || source>=nodes || sink>=nodes ||
           !graph_load_csv(&imported,argv[2],nodes)) {
            fprintf(stderr,"Could not load CSV network or invalid node/source/sink values.\\n");
            return 2;
        }
        FlowResult result=min_cost_max_flow(&imported,source,sink);
        printf("CSV network solve\\nNodes: %d\\nEdges: %d\\nFlow: %lld\\nCost: %lld\\nFeasibility: %s\\n",
            imported.n, imported.edge_count/2, (long long)result.flow, (long long)result.cost,
            result.feasible?"PASS":"FAIL");
        return result.feasible?0:3;
    }
    if(argc<2 || strcmp(argv[1],"demo")==0) { run_demo(); return 0; }
    if(strcmp(argv[1],"event-demo")==0) { run_event_demo(); return 0; }
    if(strcmp(argv[1],"priority-demo")==0) { run_priority_demo(); return 0; }
    if(strcmp(argv[1],"carr-demo")==0) { run_carr_demo(); return 0; }
    if(strcmp(argv[1],"integration-demo")==0) { run_integration_demo(); return 0; }
    if(strcmp(argv[1],"test")==0) { run_tests(); return 0; }
    if(strcmp(argv[1],"benchmark")==0) {
        run_benchmark(argc >= 3 ? argv[2] : NULL);
        return 0;
    }
    printf("Usage: %s [demo|event-demo|priority-demo|carr-demo|integration-demo|solve-csv <file> <nodes> <source> <sink>|test|benchmark [output.csv]]\n",argv[0]); return 1;
}
