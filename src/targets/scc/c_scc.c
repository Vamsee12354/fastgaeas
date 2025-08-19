#define FG_DIRECTED

#include "c/graph_d.h"
#include "c/stack.h"
#include "stdio.h"
#include <stdlib.h>

#define nodes(v) getNodeData(g, v)
#define MAX(a, b) a > b ? a : b

int tarjan_internal(Graph* g, Node v, int* dfs_count, int* scc_count, Stack* dfs_stack, Stack* open_stack) {
    int dfs_num = (*dfs_count)++;
    int low_point = dfs_num;
    nodes(v)->compnum = dfs_num;
    push(open_stack, v);

    int sz = stack_size(dfs_stack);

    GraphIterator iter = iter_neighborhood(g, v); // TODO maybe iter in reverse
    for(; iter.start != iter.end; iter.start++) {
        EdgeData e = g->edges[iter.start];
        Node w = e.target;
        push(dfs_stack, w);
    }

    while(stack_size(dfs_stack) > sz) {
        Node w = pop(dfs_stack);
        int d = nodes(w)->compnum;
        if(d == -1) d = tarjan_internal(g, w, dfs_count, scc_count, dfs_stack, open_stack);
        if(d < low_point) low_point = d;
    }

    if(dfs_num == low_point) {
        Node u;
        do {
            u = pop(open_stack);
            nodes(u)->compnum = *scc_count;
        } while (u != v);
        (*scc_count)++;
    }

    return low_point;
}

void TARJAN(Graph* g) {
    int dfs_count = -1;
    int scc_count = 1;

    Stack* open_stack = mk_stack(g->n);

#ifdef DFS_ITERATIVE
    Stack* dfs_stack = mk_stack(3 * g->n);

    for(Node v = 0; v < g->n; v++) {
        if(nodes(v)->compnum != 0) continue;

        Edge neighbor_idx = nodes(v)->first_neighbour;
        push(dfs_stack, dfs_count);
        push(dfs_stack, neighbor_idx);
        push(dfs_stack, v);
        while(!is_empty(dfs_stack)) {
            Node v = top(dfs_stack);
            Edge* e = (unsigned int*) top_n_ref(dfs_stack, 1);
            int dfs_num = *top_n_ref(dfs_stack, 2);

            if(nodes(v)->compnum == 0) {
                nodes(v)->compnum = dfs_count;
                push(open_stack, v);
                dfs_count--;
            }

            if(*e == nodes(v + 1)->first_neighbour) {
                pop_n(dfs_stack, 3);
                if(dfs_num == nodes(v)->compnum) {
                    Node w;
                    do {
                        w = top(open_stack);
                        nodes(w)->compnum = scc_count;
                        pop(open_stack);
                    } while(v != w);
                    scc_count++;
                }
            } else {
                Node w = g->edges[*e].target;
                
                if(nodes(w)->compnum == 0) {
                    push(dfs_stack, dfs_count);
                    push(dfs_stack, nodes(w)->first_neighbour);
                    push(dfs_stack, w);
                } else if(nodes(w)->compnum < 0) {
                    nodes(v)->compnum = MAX(nodes(v)->compnum, nodes(w)->compnum);
                    ++(*e);
                } else {
                    ++(*e);
                }
            }
        }
    }

    free_stack(dfs_stack);
#else
    Stack* dfs_stack = mk_stack(g->m);

    for(Node v = 0; v < g->n; v++) {
        if(nodes(v)->compnum == 0) {
            tarjan_internal(g, v, &dfs_count, &scc_count, dfs_stack, open_stack);
        }
    }

    free_stack(dfs_stack);
#endif
    free_stack(open_stack);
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
    igraph_erdos_renyi_game_gnm(&random, nodes, edges, true, false);
    GraphData d = igraph_to_graphdata(&random);
    Graph _g = mk_graph(d.n, d.m, d.edges);
    Graph* g = &_g;

    clock_t start    = clock();
    TARJAN(&_g);
    clock_t end      = clock();
    double  time     = 1000000.0 * (end - start) / CLOCKS_PER_SEC;
    printf("%ldus\n", (long) time);

    free_graph(&_g);

    return 0;
}


