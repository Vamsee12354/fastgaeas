
#include <cstddef>
#include <ctime>
#include <igraph_components.h>
#include <igraph_constants.h>
#include <igraph_interface.h>
#include <igraph_iterators.h>
#include <igraph_types.h>
#include <igraph_vector.h>
#include <iostream>

#include <igraph.h>
#include <string>

#include "GraphParser.h"
#include "MeasureTime.h"

int main(int argc, char** argv) {

    int nodes = std::stoi(argv[1]);
    int edges = std::stoi(argv[2]);
    int seed  = time(0);
    if(argc == 4) {
        seed  = std::stoi(argv[3]);
    }

    igraph_rng_seed(igraph_rng_default(), seed);

    igraph_t G;
    igraph_erdos_renyi_game_gnm(&G, nodes, edges, true, false);
    
    igraph_vector_int_t membership;
    igraph_vector_int_init(&membership, nodes);

    MeasureTime clock;
    igraph_connected_components(&G, &membership, NULL, NULL, IGRAPH_STRONG);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;

    igraph_vector_int_destroy(&membership);
    igraph_destroy(&G);

    return 0;
}
