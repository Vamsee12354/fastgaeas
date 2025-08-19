
#include <ctime>
#include <igraph_constants.h>
#include <igraph_interface.h>
#include <igraph_iterators.h>
#include <igraph_types.h>
#include <iostream>

#include <igraph.h>
#include <string>


#include "GraphParser.h"
#include "MeasureTime.h"

struct dfs_data {
    int dfsnum;
    int compnum;
};

struct dfs_stack_pair {
    igraph_integer_t v;
    igraph_eit_t it;

    dfs_stack_pair(igraph_integer_t& v, igraph_eit_t& it) : v(v), it(it) { }
};

void dfs(igraph_t& G, igraph_integer_t v,
                int& count1, int& count2,
                std::vector<int>& dfsnum, std::vector<int>& compnum) {
    dfsnum[v] = ++count1;

    igraph_es_t neighbors;
    igraph_es_incident(&neighbors, v, IGRAPH_ALL);
    igraph_eit_t eit;
    igraph_eit_create(&G, neighbors, &eit);
    for(; !IGRAPH_EIT_END(eit); IGRAPH_EIT_NEXT(eit)) {
        auto e = IGRAPH_EIT_GET(eit);
        auto w = IGRAPH_OTHER(&G, e, v);
        if(dfsnum[w] == 0) {
            dfs(G, w, count1, count2, dfsnum, compnum);
        }
    }

    compnum[v] = ++count2;
}


auto DFS_NUM(igraph_t& G, std::vector<int>& dfsnum, std::vector<int>& compnum) {
    int count1 = 0;
    int count2 = 0;

#ifdef DFS_ITERATIVE
    std::vector<dfs_stack_pair> dfs_stack;

    igraph_vit_t vit;
    igraph_vit_create(&G, igraph_vss_all(), &vit);
    for(; !IGRAPH_VIT_END(vit); IGRAPH_VIT_NEXT(vit)) {
        auto v = IGRAPH_VIT_GET(vit);
        if(dfsnum[v] != 0) continue;

        igraph_es_t neighbors;
        igraph_es_incident(&neighbors, v, IGRAPH_ALL);
        igraph_eit_t eit;
        igraph_eit_create(&G, neighbors, &eit);
        dfs_stack.emplace_back(v, eit);
        while(!dfs_stack.empty()) {
            auto& [v, it] = dfs_stack.back();
            if(dfsnum[v] == 0) dfsnum[v] = ++count1;

            if(IGRAPH_EIT_END(it)) {
                dfs_stack.pop_back();
                compnum[v] = ++count2;
                continue;
            }

            auto e = IGRAPH_EIT_GET(it);
            auto w = IGRAPH_OTHER(&G, e, v);
            IGRAPH_EIT_NEXT(it);
            if(dfsnum[w] == 0) {
                igraph_es_incident(&neighbors, v, IGRAPH_ALL);
                igraph_eit_t w_it;
                igraph_eit_create(&G, neighbors, &w_it);
                dfs_stack.emplace_back(w, w_it);
            }
        }
    }
#else
    igraph_vit_t vit;
    igraph_vit_create(&G, igraph_vss_all(), &vit);
    for(; !IGRAPH_VIT_END(vit); IGRAPH_VIT_NEXT(vit)) {
        auto v = IGRAPH_VIT_GET(vit);
        if(dfsnum[v] == 0) {
            dfs(G, v, count1, count2, dfsnum, compnum);
        }
    }
#endif
}

int main(int argc, char** argv) {

    int nodes = std::stoi(argv[1]);
    int edges = std::stoi(argv[2]);
    int seed  = time(0);
    if(argc == 4) {
        seed  = std::stoi(argv[3]);
    }

    igraph_rng_seed(igraph_rng_default(), seed);

    igraph_t G;
    igraph_erdos_renyi_game_gnm(&G, nodes, edges, false, false);
    
    std::vector<int> dfsnum(igraph_vcount(&G), 0);
    std::vector<int> compnum(igraph_vcount(&G), 0);
    MeasureTime clock;
    DFS_NUM(G, dfsnum, compnum);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    // dfs.certify(g.firstNode(), dfs_tree);

    return 0;
}
