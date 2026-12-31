#ifndef DELTARESCUE_H
#define DELTARESCUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define DR_MAX_NODES 256
#define DR_MAX_EDGES 4096
#define DR_INF (INT64_MAX / 4)

typedef struct {
    int to;
    int next;
    int rev;
    int edge_id;
    int64_t cap;       /* residual capacity */
    int64_t cost;
    int64_t flow;      /* reverse edge flow is negative */
    bool original;
} Edge;

typedef struct {
    int n;
    int edge_count;
    int head[DR_MAX_NODES];
    Edge edges[DR_MAX_EDGES];
} Graph;

typedef struct {
    int vertex;
    int64_t key;
} HeapNode;

typedef struct {
    HeapNode a[DR_MAX_NODES];
    int pos[DR_MAX_NODES];
    int size;
} MinHeap;

typedef struct {
    int64_t flow;
    int64_t cost;
    int augmentations;
    bool feasible;
} FlowResult;

void graph_init(Graph *g, int n);
bool graph_load_csv(Graph *g, const char *path, int node_count);
bool graph_add_edge(Graph *g, int from, int to, int64_t cap, int64_t cost, int edge_id);
bool graph_update_capacity(Graph *g, int edge_id, int64_t new_capacity);
bool graph_update_cost(Graph *g, int edge_id, int64_t new_cost);
void heap_init(MinHeap *h);
bool heap_push_or_decrease(MinHeap *h, int vertex, int64_t key);
bool heap_pop(MinHeap *h, HeapNode *out);
FlowResult min_cost_max_flow(Graph *g, int source, int sink);
bool graph_check_feasible(const Graph *g, int source, int sink, int64_t expected_flow);
bool graph_check_no_negative_cycle(const Graph *g);
void graph_reset_flow(Graph *g);
void run_demo(void);
void run_event_demo(void);
void run_priority_demo(void);
void run_carr_demo(void);
void run_integration_demo(void);
void run_tests(void);
void run_benchmark(const char *csv_path);

#endif
