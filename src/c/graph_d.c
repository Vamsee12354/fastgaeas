#include "c/graph_d.h"

#include <stdalign.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

Graph mk_graph(uint n, uint m, IntPair* edgelist) {
    Graph g = { n,
                m,
                aligned_alloc(alignof(NodeData), sizeof(NodeData) * (n + 1)),
                aligned_alloc(alignof(EdgeData), sizeof(EdgeData) * m),
              };

    // compute degrees for each node
    unsigned int* nextFree = malloc(sizeof(unsigned int) * n);
    memset(nextFree, 0, sizeof(unsigned int) * n);
    for(unsigned int i = 0; i < m; i++) {
        unsigned int u = edgelist[i].first;
        nextFree[u]++;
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
        g.nodes[i].compnum = 0;
    }
    g.nodes[n].first_neighbour = previousSum;


    // nextFree tells us where to put an edge
    for(unsigned int i = 0; i < m; i++) {
        Node u = edgelist[i].first;
        Node v = edgelist[i].second;
        g.edges[nextFree[u]].target = v;
        nextFree[u]++;
    }

    free(nextFree);
    return g;
}
void free_graph(Graph* g) {
    free(g->nodes);
    free(g->edges);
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


NodeData* getNodeData(Graph* g, Node v) {
    return &(g->nodes[v]);
}
