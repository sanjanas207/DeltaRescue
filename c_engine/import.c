#include "deltarescue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool graph_load_csv(Graph *g, const char *path, int node_count) {
    FILE *fp = fopen(path, "r");
    if (!fp) return false;
    graph_init(g, node_count);
    char line[512];
    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return false; }
    while (fgets(line, sizeof(line), fp)) {
        int from, to, edge_id;
        long long cap, cost;
        if (sscanf(line, "%d,%d,%lld,%lld,%d", &from, &to, &cap, &cost, &edge_id) != 5) {
            fclose(fp); return false;
        }
        if (!graph_add_edge(g, from, to, (int64_t)cap, (int64_t)cost, edge_id)) {
            fclose(fp); return false;
        }
    }
    fclose(fp);
    return true;
}
