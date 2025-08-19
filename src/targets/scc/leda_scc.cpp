// #include <LEDA/graph/node_array.h>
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
#include <LEDA/graph/node_slot.h>
#include <LEDA/graph/graph_alg.h>
#include <LEDA/core/b_stack.h>

#include <LEDA/graph/graph_alg.h>

LEDA_BEGIN_NAMESPACE

using scc_graph = static_graph<directed_graph,data_slots<1>,data_slots<0>>;
using scc_node = scc_graph::node;
using scc_edge = scc_graph::edge;

static void scc_dfs(const scc_graph& G, scc_node v, node_slot<int, scc_graph, 0>& compnum, b_stack<scc_node>& unfinished,
                    b_stack<int>& roots, int& count1, int& count2 )
{ int cv = --count1;
  compnum[v] = cv;
  unfinished.push(v);
  roots.push(cv);

  scc_edge e;
  forall_out_edges(e,v)
  { scc_node w = G.target(e);
    int cw = compnum[w];
    if (cw == -1)
      scc_dfs(G,w,compnum,unfinished,roots,count1,count2);
    else
      if (cw < -1)
         while (roots.top() < cw)  roots.pop();
   }

  if (roots.top() == cv)
  { scc_node u;
    do { u = unfinished.pop(); // u is a node of the scc with root v
         compnum[u] = count2;
        } while (v != u);
    roots.pop();
    count2++;
   }
}

int STATIC_STRONG_COMPONENTS(const scc_graph& G, node_slot<int, scc_graph, 0>& compnum)
{
  int n = G.number_of_nodes();

  b_stack<int>  roots(n);
  b_stack<scc_node> unfinished(n);

  int count1 = -1;
  int count2 = 0;

  scc_node v;
  forall_nodes(v,G) compnum[v] = -1;

  forall_nodes(v,G)
    if (compnum[v] == -1)
       scc_dfs(G,v,compnum,unfinished,roots,count1,count2);

  return count2;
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

using graph = leda::scc_graph;
using node_arr = leda::node_array<int, graph>;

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
    igraph_erdos_renyi_game_gnm(&random, nodes, edges, true, false);
    auto   [n, m, e] = igraph_to_graphdata(random);

    // since we consider undirected graphs, but LEDA only provides directed graphs, we need to add for each edge the
    // reverse edge
    for(uint i = 0; i < m; i++) e.emplace_back(e[i].second, e[i].first);
    // G.new_edge(u, v) requires that each edge (x, y) with x < u is already added
    std::sort(e.begin(), e.end(), [](auto x, auto y) { return x.first < y.first; });

    graph G;
    G.start_construction(n, 2*m);

    V.reserve(n);
    E.reserve(2*m);
    
    for(uint i = 0; i < n; i++) V.emplace_back(G.new_node());
    for(auto& [u, v] : e) E.emplace_back(G.new_edge(V[u], V[v]));


    G.finish_construction();
    auto compnum = leda::node_slot<int, graph, 0>(G, 0);

    MeasureTime clock;
    leda::STATIC_STRONG_COMPONENTS(G, compnum);
    auto time  = clock.elapsedCPUTime();
    std::cout << time << std::endl;
    
    return 0;
}
