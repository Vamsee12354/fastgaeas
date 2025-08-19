
#include <ctime>
#include <iostream>

#include <igraph.h>
#include <string>

#include <boost/graph/directed_graph.hpp>
#include <boost/graph/strong_components.hpp>

#include "GraphParser.h"
#include "MeasureTime.h"

struct dfs_data {
    int dfsnum;
    int compnum;
};

using Graph = boost::adjacency_list<boost::vecS, boost::vecS, boost::directedS, boost::no_property, boost::no_property, boost::no_property, boost::vecS>;
using Node  = boost::graph_traits<Graph>::vertex_descriptor;
using Edge  = boost::graph_traits<Graph>::edge_descriptor;
using Iter = std::pair<boost::graph_traits<Graph>::out_edge_iterator, boost::graph_traits<Graph>::out_edge_iterator>;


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
    igraph_erdos_renyi_game_gnm(&random, nodes, edges, true, false);
    auto   [n, m, e] = igraph_to_graphdata(random);

    Graph G(e.begin(), e.end(), n);
    boost::vector_property_map<int> components;
    MeasureTime clock;
    boost::strong_components(G, components);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;

    return 0;
}
