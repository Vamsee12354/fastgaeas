#ifndef FASTGRAPH_GRAPH_H
#define FASTGRAPH_GRAPH_H

#include <stdalign.h>

#if !defined(FG_VAC) || FG_VAC < 0 || FG_VAC > 1
#define V_DIRECT
#elif FG_VAC == 0
#define V_DIRECT
#elif FG_VAC == 1
#define V_INDIRECT
#endif

#if !defined(FG_EAC) || FG_EAC < 0 || FG_EAC > 2
#define E_INDIRECT
#elif FG_EAC == 0
#define E_DIRECT
#elif FG_EAC == 1
#define E_SEMI_INDIRECT
#elif FG_EAC == 2
#define E_INDIRECT
#endif

#define STOP -1
#define NONE -1

typedef unsigned int uint;
typedef unsigned int Node;
typedef unsigned int Edge;

typedef struct {
    Node parent;
    char visited;
} InnerNodeData;

typedef struct {
    Edge first_neighbour;
// #if defined(V_DIRECT)
    int dfsnum;
    int compnum;
// #endif
// #if defined(V_INDIRECT)
//     Node data_idx;
// #endif
} NodeData;

typedef struct {
    // double weight;
    // int priority;
} InnerEdgeData;

typedef struct {
// #if defined(E_DIRECT)
//     double weight;
//     int priority;
// #endif
// #if defined(E_SEMI_INDIRECT)
//     union {
//         Edge dataIndex;
//         InnerEdgeData data;
//     } data;
// #endif
// #if defined(E_INDIRECT)
//     Edge data_idx;
// #endif
    Node target;
} EdgeData;

typedef struct {
    int first;
    int second;
} IntPair;

typedef struct {
    const unsigned int n, m;
    NodeData* nodes;
    EdgeData* edges;
    // #if defined(V_INDIRECT)
    // InnerNodeData* node_data;
    // #endif
    // #if defined(E_INDIRECT)
    // InnerEdgeData* edge_data;
    // #endif
} Graph;

typedef struct {
    uint start;
    uint end;
} GraphIterator;

Graph mk_graph(uint, uint, IntPair*);
void free_graph(Graph*);

int empty(Graph*);

int numberOfNodes(Graph*);
int numberOfEdges(Graph*);

GraphIterator iter_nodes(Graph*);
GraphIterator iter_neighborhood(Graph*, Node);
GraphIterator iter_edges(Graph*);

int degree(Graph*, Node);

int hasEdge(Graph*, Node, Node);

#if defined(V_DIRECT)
NodeData* getNodeData(Graph*, Node);
#else
InnerNodeData* getNodeData(Graph*, Node);
#endif

#if defined(E_DIRECT)
EdgeData* getEdgeData(Graph*, Edge);
#elif defined(E_SEMI_INDIRECT)
InnerEdgeData* getEdgeData(Graph*, Edge, Node);
#else
InnerEdgeData* getEdgeData(Graph*, Edge);
#endif

#endif