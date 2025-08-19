
#include <LEDA/numbers/vector.h>
#include <algorithm>
#include <iostream>

#include <igraph.h>
#include <string>

#include "Graph.h"
#include "GraphParser.h"
#include "LEDA/graph/graph.h"
#include "MeasureTime.h"

#include <LEDA/graph/graph_category.h>
#include <LEDA/graph/static_graph.h>
#include <LEDA/graph/graph_alg.h>

#include <LEDA/graph/graph_alg.h>

LEDA_BEGIN_NAMESPACE


struct dfs_data : public data_slots<0> {
    int dfsnum;
    int compnum;

    dfs_data() : dfsnum(0), compnum(0) { }
};
using dfs_graph = static_graph<directed_graph,dfs_data,data_slots<0>>;

struct dfs_stack_pair {
  dfs_graph::node v;
  dfs_graph::edge e;

  dfs_stack_pair(dfs_graph::node& v, dfs_graph::edge& e) : v(v), e(e) {}
};

static int count1;
static int count2;

static void dfs(dfs_graph::node v) {
  v->dfsnum = ++count1;
  // iterating the neighborhood of e is broken in LEDA
  for(auto e = v->first_out_edge(); e != v->stop_out_edge(); e = e->next_out_edge()) {
    auto w = static_cast<dfs_graph::node>(e->target(e));
    if(w->dfsnum == 0) {
      dfs(w);
    }
  }

  v->compnum = ++count2;
} 


void DFS_NUM(const dfs_graph& G)
{ 
  count1 = 0;
  count2 = 0;

#ifdef DFS_ITERATIVE
  leda::stack<dfs_stack_pair> dfs_stack;
  dfs_graph::node start;
  forall_nodes(start, G) {
    if(start->dfsnum != 0) continue;

    auto e = start->first_out_edge();
    dfs_stack.push({start, e});
    while(!dfs_stack.empty()) {
      auto [v, e] = dfs_stack.pop();
      if(v->dfsnum == 0) v->dfsnum = ++count1;

      if(e == v->stop_out_edge()) { // we visited all edges from v
        v->compnum = ++count2;
        continue;
      } else { // we need to put v back on the stack for backtracking
        auto next_e = e->next_out_edge();
        dfs_stack.push({ v, next_e });
      }

      auto w = static_cast<dfs_graph::node>(e->target(e));
      if(w->dfsnum == 0) { // w was already visited
        auto w_e = w->first_out_edge();
        dfs_stack.push({w, w_e});
      }
    }
  }
#else
  dfs_graph::node v;
  forall_nodes(v, G)
    if (v->dfsnum == 0)
      dfs(v);
#endif
}

LEDA_END_NAMESPACE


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

using graph = leda::dfs_graph;
std::vector<graph::node> V;
std::vector<graph::edge> E;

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

    // since we consider undirected graphs, but LEDA only provides directed graphs, we need to add for each edge the
    // reverse edge
    for(int i = 0; i < m; i++) e.emplace_back(e[i].second, e[i].first);
    // G.new_edge(u, v) requires that each edge (x, y) with x < u is already added
    std::sort(e.begin(), e.end(), [](auto x, auto y) { return x.first < y.first; });

    graph G;
    G.start_construction(n, 2*m);

    V.reserve(n);
    E.reserve(2*m);
    
    for(int i = 0; i < n; i++) V.emplace_back(G.new_node());
    for(auto& [u, v] : e) E.emplace_back(G.new_edge(V[u], V[v]));


    G.finish_construction();

    MeasureTime clock;
    DFS_NUM(G);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    
    return 0;
}
