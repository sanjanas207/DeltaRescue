#include "deltarescue.h"

static void swap_nodes(MinHeap *h, int i, int j) {
    HeapNode t=h->a[i]; h->a[i]=h->a[j]; h->a[j]=t;
    h->pos[h->a[i].vertex]=i; h->pos[h->a[j].vertex]=j;
}
void heap_init(MinHeap *h) {
    h->size=0;
    for (int i=0;i<DR_MAX_NODES;++i) h->pos[i]=-1;
}
static void up(MinHeap *h,int i) {
    while(i>0) { int p=(i-1)/2; if(h->a[p].key<=h->a[i].key) break; swap_nodes(h,p,i); i=p; }
}
static void down(MinHeap *h,int i) {
    for (;;) {
        int l=2*i+1,r=l+1,m=i;
        if(l<h->size && h->a[l].key<h->a[m].key) m=l;
        if(r<h->size && h->a[r].key<h->a[m].key) m=r;
        if (m == i) break;
        swap_nodes(h, i, m);
        i = m;
    }
}
bool heap_push_or_decrease(MinHeap *h,int v,int64_t key) {
    if(v<0 || v>=DR_MAX_NODES) return false;
    int i=h->pos[v];
    if(i>=0) { if(key>=h->a[i].key) return true; h->a[i].key=key; up(h,i); return true; }
    if(h->size>=DR_MAX_NODES) return false;
    i=h->size++; h->a[i]=(HeapNode){v,key}; h->pos[v]=i; up(h,i); return true;
}
bool heap_pop(MinHeap *h,HeapNode *out) {
    if(!h || !out || h->size==0) return false;
    *out=h->a[0]; h->pos[out->vertex]=-1;
    --h->size;
    if(h->size) { h->a[0]=h->a[h->size]; h->pos[h->a[0].vertex]=0; down(h,0); }
    return true;
}
