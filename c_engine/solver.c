#include "deltarescue.h"
#include <string.h>
#include <limits.h>

static bool dijkstra(Graph *g,int s,int t,int64_t *pot,int *parent) {
    int64_t dist[DR_MAX_NODES];
    bool done[DR_MAX_NODES]={0};
    for(int i=0;i<g->n;++i){dist[i]=DR_INF;parent[i]=-1;}
    MinHeap h; heap_init(&h); dist[s]=0;
    if(!heap_push_or_decrease(&h,s,0)) return false;
    HeapNode cur;
    while(heap_pop(&h,&cur)) {
        int u=cur.vertex; if(done[u]) continue; done[u]=true;
        for(int ei=g->head[u];ei!=-1;ei=g->edges[ei].next) {
            Edge *e=&g->edges[ei]; if(e->cap<=0 || done[e->to]) continue;
            int64_t rc=e->cost + pot[u] - pot[e->to];
            if(rc<0) return false; /* reduced-cost invariant failed */
            if(dist[u] > DR_INF-rc) continue;
            int64_t nd=dist[u]+rc;
            if(nd<dist[e->to]) {
                dist[e->to]=nd; parent[e->to]=ei;
                if(!heap_push_or_decrease(&h,e->to,nd)) return false;
            }
        }
    }
    if(dist[t]==DR_INF) return false;
    for(int v=0;v<g->n;++v) if(dist[v]<DR_INF) pot[v]+=dist[v];
    return true;
}

FlowResult min_cost_max_flow(Graph *g,int source,int sink) {
    FlowResult result={0,0,0,false};
    if(!g || source<0 || sink<0 || source>=g->n || sink>=g->n || source==sink) return result;
    int64_t pot[DR_MAX_NODES]={0};
    int parent[DR_MAX_NODES];
    for(;;) {
        if(!dijkstra(g,source,sink,pot,parent)) break;
        int64_t add=DR_INF;
        for(int v=sink;v!=source;) {
            int ei=parent[v]; if(ei<0) return result;
            if(g->edges[ei].cap<add) add=g->edges[ei].cap;
            v=g->edges[g->edges[ei].rev].to;
        }
        if(add<=0 || add==DR_INF) return result;
        int64_t path_cost=0;
        for(int v=sink;v!=source;) {
            int ei=parent[v], rev=g->edges[ei].rev;
            path_cost += g->edges[ei].cost;
            g->edges[ei].cap-=add; g->edges[ei].flow+=add;
            g->edges[rev].cap+=add; g->edges[rev].flow-=add;
            v=g->edges[rev].to;
        }
        if(add > (DR_INF-result.flow)/2) return result;
        result.flow+=add;
        result.cost+=add*path_cost;
        result.augmentations++;
    }
    result.feasible=graph_check_feasible(g,source,sink,result.flow);
    return result;
}
