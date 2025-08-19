#include "c/graph.h"

#include <stdalign.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

Graph mk_graph(uint n, uint m, IntPair* edgelist) {
    Graph g = { n,
                m,
                aligned_alloc(alignof(NodeData), sizeof(NodeData) * (n + 1)),
                aligned_alloc(alignof(EdgeData), sizeof(EdgeData) * 2 * m),
                // #if defined(V_INDIRECT)
                // aligned_alloc(alignof(InnerNodeData), sizeof(InnerNodeData) * n),
                // #endif
                // #if defined(E_INDIRECT)
                // aligned_alloc(alignof(InnerEdgeData), sizeof(InnerEdgeData) * m)
                // #endif
              };

    // compute degrees for each node
    unsigned int* nextFree = malloc(sizeof(unsigned int) * n);
    memset(nextFree, 0, sizeof(unsigned int) * n);
    for(unsigned int i = 0; i < m; i++) {
        unsigned int u = edgelist[i].first;
        unsigned int v = edgelist[i].second;
        nextFree[u]++;
        nextFree[v]++;
    }

    // calculate shifted prefix-sum of nextFree
    unsigned int previousSum = 0;
    for(unsigned int i = 0; i < n; i++) {
        unsigned int degree = nextFree[i];
        nextFree[i] = previousSum;
        previousSum += degree;
    }

    // make nodes first
    for(unsigned int i = 0; i < n; i++) {
        g.nodes[i].first_neighbour = nextFree[i];
        #if defined(V_INDIRECT)
        g.nodes[i].data_idx = i;
        #endif
    }
    g.nodes[n].first_neighbour = previousSum;


    // nextFree tells us where to put an edge
    for(unsigned int i = 0; i < m; i++) {
        Node u = edgelist[i].first;
        Node v = edgelist[i].second;
        g.edges[nextFree[u]].target = v;
        g.edges[nextFree[v]].target = u;
        // #if defined(E_SEMI_INDIRECT)
        // g.edges[nextFree[v]].data.dataIndex = nextFree[u];
        // #elif defined(E_INDIRECT)
        // g.edges[nextFree[u]].data_idx = i;
        // g.edges[nextFree[v]].data_idx = i;
        // #endif
        nextFree[u]++;
        nextFree[v]++;
    }

    free(nextFree);
    return g;
}
void free_graph(Graph* g) {
    free(g->nodes);
    free(g->edges);
    // #if defined(V_INDIRECT)
    // free(g->node_data);
    // #endif
    // #if defined(E_INDIRECT)
    // free(g->edge_data);
    // #endif
}

int empty(Graph* g) {
    return g->n == 0;
}

int numberOfNodes(Graph* g) {
    return g->n;
}
int numberOfEdges(Graph* g) {
    return g->m;
}

GraphIterator iter_nodes(Graph* g) {
    GraphIterator iter = {0, g->n};
    return iter;
}
GraphIterator iter_neighborhood(Graph* g, Node v) {
    Edge first = g->nodes[v].first_neighbour;
    Edge last  = g->nodes[v+1].first_neighbour;
    GraphIterator iter = {first, last};
    return iter;
}
GraphIterator iter_edges(Graph* g) {
    GraphIterator iter = {0, g->m};
    return iter;
}

int degree(Graph* g, Node n) {
    return g->nodes[n+1].first_neighbour - g->nodes[n].first_neighbour;
}

int hasEdge(Graph* g, Node u, Node v) {
    // TODO
    return 0;
}


#if defined(V_DIRECT)
NodeData* getNodeData(Graph* g, Node v) {
    return &(g->nodes[v]);
}
#elif defined(V_INDIRECT)
InnerNodeData* getNodeData(Graph* g, Node v) {
    // return &(g->node_data[g->nodes[v].data_idx]);
    // the data_idx of a node should always be equal to its own index
    return &(g->node_data[v]);
}
#endif

// #if defined(E_DIRECT)
// EdgeData* getEdgeData(Graph* g, Edge e) {
//     return &(g->edges[e]);
// }
// #elif defined(E_SEMI_INDIRECT)
// InnerEdgeData* getEdgeData(Graph* g, Edge e, Node source) {
//     Edge data_idx = source < g->edges[e].target ? e : g->edges[e].data.dataIndex;
//     return &(g->edges[data_idx].data.data);
// }
// #elif defined(E_INDIRECT)
// InnerEdgeData* getEdgeData(Graph* g, Edge e) {
//     return &(g->edge_data[g->edges[e].data_idx]);
// }
// #endif
