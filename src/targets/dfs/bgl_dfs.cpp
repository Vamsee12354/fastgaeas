
#include <ctime>
#include <iostream>

#include <igraph.h>
#include <string>

#include <boost/graph/undirected_graph.hpp>

#include "GraphParser.h"
#include "MeasureTime.h"

struct dfs_data {
    int dfsnum;
    int compnum;
};

using Graph = boost::undirected_graph<dfs_data>;
using Node  = boost::graph_traits<Graph>::vertex_descriptor;
using Edge  = boost::graph_traits<Graph>::edge_descriptor;
using Iter = std::pair<boost::graph_traits<Graph>::out_edge_iterator, boost::graph_traits<Graph>::out_edge_iterator>;

struct dfs_stack_pair {
    Node v;
    Iter it;

    dfs_stack_pair(Node& v, Iter& it) : v(v), it(it) { }
};

void dfs(Graph& G, Node v, int& count1, int& count2) {
    G[v].dfsnum = ++count1;
    for(auto adj = boost::incident_edges(v, G); adj.first != adj.second; adj.first++) {
        auto e = *adj.first;
        auto w = boost::target(e, G);
        if(G[w].dfsnum == 0) {
            dfs(G, w, count1, count2);
        }
    }

    G[v].compnum = ++count2;
} 


auto DFS_NUM(Graph& G) {
    int count1 = 0;
    int count2 = 0;

#ifdef DFS_ITERATIVE
    std::vector<dfs_stack_pair> dfs_stack;

    for(auto vp = boost::vertices(G); vp.first != vp.second; vp.first++) {
        auto start = *vp.first;
        if(G[start].dfsnum != 0) continue;

        auto it = boost::incident_edges(start, G);
        dfs_stack.emplace_back(start, it);
        while(!dfs_stack.empty()) {
            auto& [v, it] = dfs_stack.back();
            if(G[v].dfsnum == 0) G[v].dfsnum = ++count1;

            if(it.first == it.second) {
                dfs_stack.pop_back();
                G[v].compnum = ++count2;
                continue;
            }

            auto e = *it.first;
            auto w = boost::target(e, G);
            ++it.first;
            if(G[w].dfsnum == 0) {
                auto w_it = boost::incident_edges(w, G);
                dfs_stack.emplace_back(w, w_it);
            }
        }
    }
#else
    for(auto vp = boost::vertices(G); vp.first != vp.second; vp.first++) {
        if(G[*vp.first].dfsnum == 0) {
            dfs(G, *vp.first, count1, count2);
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

    Graph G(e.begin(), e.end(), n, m);
    
    MeasureTime clock;
    DFS_NUM(G);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    // dfs.certify(g.firstNode(), dfs_tree);

    return 0;
}
