#include "c/graph.h"
#include "c/stack.h"
#include "stdio.h"
#include <stdlib.h>

#define nodes(v) getNodeData(g, v)
// #if defined(E_SEMI_INDIRECT)
// #define edges(e, s) getEdgeData(g, e, s)
// #else
// #define edges(e) getEdgeData(g, e)
// #endif

void dfs(Graph* g, Node v, int* count1, int* count2) {
    nodes(v)->dfsnum = ++(*count1);

    GraphIterator iter = iter_neighborhood(g, v);
    for(; iter.start != iter.end; iter.start++) {
        EdgeData e = g->edges[iter.start];
        Node w = e.target;
        if(nodes(w)->dfsnum == 0) {
            dfs(g, w, count1, count2);
        }
    }
    nodes(v)->compnum = ++(*count2);
}

void DFS_NUM(Graph* g) {
    int count1 = 0;
    int count2 = 0;

#ifdef DFS_ITERATIVE
    Stack* dfs_stack = mk_stack(2 * g->n);

    for(Node v = 0; v < g->n; v++) {
        if(nodes(v)->dfsnum != 0) continue;

        Edge neighbor_idx = nodes(v)->first_neighbour;
        push(dfs_stack, neighbor_idx);
        push(dfs_stack, v);
        while(!is_empty(dfs_stack)) {
            Node v = top(dfs_stack);
            Edge* e = top_n_ref(dfs_stack, 1);

            if(nodes(v)->dfsnum == 0) nodes(v)->dfsnum = ++count1;

            if(*e == nodes(v + 1)->first_neighbour) {
                pop_n(dfs_stack, 2);
                nodes(v)->compnum = ++count2;
                continue;
            }

            Node w = g->edges[*e].target;
            if(nodes(w)->dfsnum == 0) {
                Edge w_neighbor = nodes(w)->first_neighbour;
                push(dfs_stack, w_neighbor);
                push(dfs_stack, w);
            }
            ++(*e);
        }
    }

    free_stack(dfs_stack);
#else
    for(Node v = 0; v < g->n; v++) {
        if(nodes(v)->dfsnum == 0) {
            dfs(g, v, &count1, &count2);
        }
    }
#endif
}


#include <igraph.h>

typedef struct {
    uint n, m;
    IntPair* edges;
} GraphData;

GraphData igraph_to_graphdata(igraph_t* g) {
    GraphData data = { igraph_vcount(g), igraph_ecount(g), malloc(sizeof(IntPair) * igraph_ecount(g)) };
    
    igraph_eit_t iter;
    igraph_eit_create(g, igraph_ess_all(IGRAPH_EDGEORDER_ID), &iter);
    int emplace_index = 0;
    for(; !IGRAPH_EIT_END(iter); IGRAPH_EIT_NEXT(iter)) {
        igraph_integer_t e = IGRAPH_EIT_GET(iter);
        igraph_integer_t u, v;
        igraph_edge(g, e, &u, &v);
        data.edges[emplace_index].first  = u;
        data.edges[emplace_index].second = v;
        emplace_index++;
    }
    igraph_eit_destroy(&iter);

    return data;
}

int main(int argc, char** argv) {
    int nodes = atoi(argv[1]);
    int edges = atoi(argv[2]);
    int seed  = time(0);
    if(argc == 4) {
        seed  = atoi(argv[3]);
    }

    igraph_rng_seed(igraph_rng_default(), seed);

    igraph_t random;
    igraph_erdos_renyi_game_gnm(&random, nodes, edges, false, false);
    GraphData d = igraph_to_graphdata(&random);
    Graph _g = mk_graph(d.n, d.m, d.edges);

    clock_t start    = clock();
    DFS_NUM(&_g);
    clock_t end      = clock();
    double  time     = 1000000.0 * (end - start) / CLOCKS_PER_SEC;
    printf("%ldus\n", (long) time);

    Graph* g = &_g;
    free_graph(&_g);

    return 0;
}


