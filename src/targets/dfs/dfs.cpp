
#include <ctime>
#include <iostream>

#include <igraph.h>
#include <string>

#include "Graph.h"
#include "GraphParser.h"
#include "MeasureTime.h"
#include "graph/GraphType.h"
#include "algorithms/dfs.h"

// default to what was earlier known as "semi-consecutive layout", i.e. access nodes directly and edges indirectly
#if !defined(FG_VAC) || FG_VAC < 0 || FG_VAC > 1
#define FG_VAC fg::V_DIRECT
#endif
#if !defined(FG_EAC) || FG_EAC < 0 || FG_EAC > 2
#define FG_EAC fg::E_INDIRECT
#endif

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
    using GT = fg::DefaultGraphType::add_node_type<dfs_node>
                                   ::add_edge_type<dfs_edge>
                                   ::allow_operation<fg::Operation::CONTRACT>
                                   ::set_node_access<fg::NodeAccess::V_DIRECT>
                                   ::set_edge_access<fg::EdgeAccess::E_INDIRECT>;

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
    auto   g         = fg::Graph<GT>(n, m, e);
    auto   dfs       = Dfs(g);
    
    MeasureTime clock;
    dfs.run();
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    // dfs.certify(g.firstNode(), dfs_tree);

    return 0;
}
