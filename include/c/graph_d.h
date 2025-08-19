#ifndef FASTGRAPH_GRAPH_H
#define FASTGRAPH_GRAPH_H

#include <stdalign.h>

#define STOP -1
#define NONE -1

typedef unsigned int uint;
typedef unsigned int Node;
typedef unsigned int Edge;

typedef struct {
    Edge first_neighbour;
    int compnum;
} NodeData;

typedef struct {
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

NodeData* getNodeData(Graph*, Node);

#endif