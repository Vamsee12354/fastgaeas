#include <iostream>
#include <ogdf/basic/Graph_d.h>
#include <ogdf/basic/internal/graph_iterators.h>
#include <string>

#include <igraph.h>
#include <ogdf/basic/Graph.h>

#include "GraphParser.h"
#include "MeasureTime.h"

using Iter = ogdf::Graph::adjEntry_iterator;

struct dfs_stack_pair {
    ogdf::node v;
    Iter it;

    dfs_stack_pair(ogdf::node& v, Iter& it) : v(v), it(it) { }
};

static void dfs(ogdf::node v, ogdf::NodeArray<int>& dfsnums, ogdf::NodeArray<int>& compnums, int& count1, int& count2){
    dfsnums[v] = ++count1;
    for(auto e : v->adjEntries) {
        auto w = e->twinNode();
        if(dfsnums[w] == 0) {
            dfs(w, dfsnums, compnums, count1, count2);
        }
    }

    compnums[v] = ++count2;
} 


auto DFS_NUM(const ogdf::Graph& G, ogdf::NodeArray<int>& dfsnums, ogdf::NodeArray<int>& compnums) {
    int count1 = 0;
    int count2 = 0;
#ifdef DFS_ITERATIVE
    std::vector<dfs_stack_pair> dfs_stack;
    for(auto start : G.nodes) {
        if(dfsnums[start] != 0) continue;

        auto it = start->adjEntries.begin();
        dfs_stack.emplace_back(start, it);
        while(!dfs_stack.empty()) {
            auto& [v, it] = dfs_stack.back();
            if(dfsnums[v] == 0) dfsnums[v] = ++count1;

            if(it == v->adjEntries.end()) {
                dfs_stack.pop_back();
                compnums[v] = ++count2;
                continue;
            }

            auto e = (*it)->theEdge();
            auto w = (*it)->twinNode();
            ++it;
            if(dfsnums[w] == 0) {
                auto w_it = w->adjEntries.begin();
                dfs_stack.emplace_back(w, w_it);
            }
        }
    }
#else
    for(auto v : G.nodes) {
        if(dfsnums[v] == 0) {
            dfs(v, dfsnums, compnums, count1, count2);
        }
    }
#endif
}


std::ostream& operator<<(std::ostream& out, std::vector<long> times) {
    if(times.size() == 0) { return out; }
    for(std::size_t i = 0; i < times.size() - 1; i++) {
        out << times[i] << ",";
    }
    out << times[times.size() - 1];

    return out;
}

fg::io::GraphData igraph_to_graphdata(igraph_t& g) {
    fg::io::GraphData data { static_cast<uint>(igraph_vcount(&g)), static_cast<uint>(igraph_ecount(&g)), {} };
    
    igraph_eit_t iter;
    igraph_eit_create(&g, igraph_ess_all(IGRAPH_EDGEORDER_ID), &iter);
    for(; !IGRAPH_EIT_END(iter); IGRAPH_EIT_NEXT(iter)) {
        igraph_integer_t e = IGRAPH_EIT_GET(iter);
        igraph_integer_t u, v;
        igraph_edge(&g, e, &u, &v);
        data.edges.emplace_back(static_cast<uint>(u), static_cast<uint>(v));
    }
    igraph_eit_destroy(&iter);

    return data;
}

using graph = ogdf::Graph;

int main(int argc, char** argv) {

    int nodes = std::stoi(argv[1]);
    int edges = std::stoi(argv[2]);
    int seed  = time(0);
    if(argc == 4) {
        seed  = std::stoi(argv[3]);
    }

    igraph_rng_seed(igraph_rng_default(), seed);

    igraph_t random;
    igraph_erdos_renyi_game_gnm(&random, nodes, edges, false, false);
    auto   [n, m, e] = igraph_to_graphdata(random);

    graph G;
    std::vector<ogdf::node> V;
    for(uint i = 0; i < n; i++) V.emplace_back(G.newNode());
    // we iterate edges through adjEntries, which contains both out and in edges
    for(auto& [u, v] : e) G.newEdge(V[u], V[v]);


    ogdf::NodeArray<int> dfsnums(G);
    dfsnums.fill(0);
    ogdf::NodeArray<int> compnums(G);
    compnums.fill(0);

    MeasureTime clock;
    DFS_NUM(G, dfsnums, compnums);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    
    return 0;
}
