#include <iostream>
#include <ogdf/basic/Graph_d.h>
#include <ogdf/basic/internal/graph_iterators.h>
#include <string>

#include <igraph.h>
#include <ogdf/basic/Graph.h>
#include <ogdf/basic/simple_graph_alg.h>

#include "GraphParser.h"
#include "MeasureTime.h"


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
    igraph_erdos_renyi_game_gnm(&random, nodes, edges, true, false);
    auto   [n, m, e] = igraph_to_graphdata(random);

    graph G;
    std::vector<ogdf::node> V;
    for(uint i = 0; i < n; i++) V.emplace_back(G.newNode());
    for(auto& [u, v] : e) G.newEdge(V[u], V[v]);


    ogdf::NodeArray<int> components(G);
    components.fill(0);

    MeasureTime clock;
    ogdf::strongComponents(G, components);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    
    return 0;
}
