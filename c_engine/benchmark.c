#include "deltarescue.h"
#include <stdio.h>
#include <time.h>

void run_benchmark(const char *csv_path) {
    const int n = 40;
    const int repetitions = 10;
    double total_ms = 0.0;
    FlowResult last = {0,0,0,false};
    int valid = 1;

    for (int rep = 0; rep < repetitions; ++rep) {
        Graph g;
        graph_init(&g, n);
        int edge_id = 5000;
        for (int i = 0; i < n - 1; ++i) {
            if (!graph_add_edge(&g, i, i + 1, 10, 2, edge_id++)) valid = 0;
            if (i + 2 < n && !graph_add_edge(&g, i, i + 2, 5, 3, edge_id++)) valid = 0;
        }
        if (!valid) break;
        clock_t start = clock();
        last = min_cost_max_flow(&g, 0, n - 1);
        clock_t end = clock();
        total_ms += 1000.0 * (double)(end - start) / (double)CLOCKS_PER_SEC;
        if (!last.feasible) valid = 0;
    }

    double average_ms = total_ms / repetitions;
    printf("Deterministic synthetic benchmark\\n");
    printf("Nodes: %d | directed input arcs: %d | repetitions: %d\\n",
           n, (n - 1) + (n - 2), repetitions);
    printf("Last run: flow=%lld cost=%lld augmentations=%d feasibility=%s\\n",
           (long long)last.flow, (long long)last.cost, last.augmentations,
           last.feasible ? "PASS" : "FAIL");
    printf("Average solver CPU time: %.3f ms (clock() resolution/platform dependent)\\n",
           average_ms);
    if (csv_path) {
        FILE *fp = fopen(csv_path, "w");
        if (!fp) {
            printf("Could not write benchmark CSV: %s\\n", csv_path);
        } else {
            fprintf(fp, "nodes,input_arcs,repetitions,flow,cost,augmentations,average_cpu_ms,feasible\\n");
            fprintf(fp, "%d,%d,%d,%lld,%lld,%d,%.6f,%s\\n",
                    n, (n - 1) + (n - 2), repetitions,
                    (long long)last.flow, (long long)last.cost,
                    last.augmentations, average_ms, last.feasible ? "true" : "false");
            fclose(fp);
            printf("Benchmark CSV written: %s\\n", csv_path);
        }
    }
    if (!valid) printf("WARNING: benchmark encountered a graph/solver failure.\\n");
}
