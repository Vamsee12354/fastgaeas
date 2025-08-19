#include <iostream>

#include <igraph.h>

#include <algorithms/scc.h>
#include "graph/GraphType.h"
#include <MeasureTime.h>
#include <GraphParser.h>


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
    using GT = fg::DefaultGraphType::set_directed<fg::Directed::DIRECTED>
                                   ::add_node_type<scc_node>
                                   ::add_edge_type<scc_edge>
                                   ::allow_operation<fg::Operation::CONTRACT>
                                   ::set_node_access<fg::NodeAccess::V_DIRECT>
                                   ::set_edge_access<fg::EdgeAccess::E_DIRECT>; // TOOD fg::Directed should imply E_DIRECT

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
    auto   g         = fg::Graph<GT>(n, m, e);
    auto   scc       = Scc(g);
    
    MeasureTime clock;
    scc.tarjan();
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    assert(scc.check());
    // dfs.certify(g.firstNode(), dfs_tree);

    return 0;
}