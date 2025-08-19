#ifndef _FG_DFS_H
#define _FG_DFS_H
#include "../Graph.h"
#include "../algorithm.h"
#include "../common.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace fg;

struct scc_node {
    int compNum;

    scc_node() : compNum(0) { }

    auto operator<=>(const scc_node& other) const = default;
};

struct scc_edge {
    auto operator<=>(const scc_edge& other) const = default;
};

using GT = fg::DefaultGraphType::set_directed<fg::Directed::DIRECTED>
                               ::allow_operation<fg::Operation::CONTRACT>
                               ::set_node_access<fg::NodeAccess::V_DIRECT>
                               ::set_edge_access<fg::EdgeAccess::E_DIRECT>;

template <typename V, typename Iter>
struct dfs_stack_element {
    V v;
    Iter it;
    int dfsnum;

    dfs_stack_element(V v, Iter it, int dfsnum) : v(v), it(it), dfsnum(dfsnum) { }
};

FG_ALGORITHM_CLASS Scc {
  FG_INIT_ALGORITHM_CLASS_WITH_DEFAULT_TYPES(scc_node, scc_edge, GT);

  Graph g;
  int dfs_count;
  int scc_count;

public:
    Scc(fg::Graph<T>&... g) : g(g...), dfs_count(0), scc_count(0) { }

    int tarjan_rec(NodeObjOf(g)& v, std::vector<NodeOf(g)>& dfs_stack, std::vector<NodeOf(g)>& open_stack) {
        int dfs_num    = dfs_count--;
        int low_point  = dfs_num;
        v->compNum     = dfs_num; // TODO -dfs_num
        open_stack.emplace_back(&v);

        int sz = dfs_stack.size();

        for(auto e : v.out_edges()) dfs_stack.emplace_back(e.target_node());

        while(sz < dfs_stack.size()) {
            auto current = g.V[dfs_stack.back()];
            dfs_stack.pop_back();
            auto d = current->compNum;
            if(d > 0) continue;
            if(d == 0) d = tarjan_rec(current, dfs_stack, open_stack);
            // since d is negative (i think) this gives the lower absolute value
            if(d > low_point) low_point = d;
        }

        if(dfs_num == low_point) {
            auto u = open_stack.back(); // TODO migh need to copy
            do {
                u = open_stack.back();
                open_stack.pop_back();
                g.V[u]->compNum = scc_count;
            } while(u != v);
            scc_count++;
        }

        return low_point;
    }

    auto FG_NO_INLINE tarjan() {
        // scc_count needs to start at 1, since 0 is reserved for undiscovered nodes
        scc_count = 1;
        // same for dfs_count, except negative numbers signify open nodes
        dfs_count = -1;

        auto open_stack = std::vector<NodeOf(g)>();
        
        #ifdef DFS_ITERATIVE
        auto dfs_stack  = std::vector<dfs_stack_element<NodeOf(g), typename GraphTraits<Graph>::IncidentEdgeIter>>();

        for(auto start : g.V) {
            if(start->compNum != 0) continue;
            // start with first edge from start node
            dfs_stack.emplace_back(start, start.first_out_edge(), dfs_count);

            while(!dfs_stack.empty()) {
                auto& [v_ptr, it, dfs_num] = dfs_stack.back();
                auto v = g.V[v_ptr];

                if(v->compNum == 0) {
                    v->compNum = dfs_count;
                    open_stack.emplace_back(v);
                    dfs_count--;
                }

                //         v-- was out_edges().end()
                if(it == v.last_out_edge()) {
                    // we are done with v
                    dfs_stack.pop_back();
                    if(dfs_num == g.V[v]->compNum) {
                        // v is a root
                        Node w;
                        do {
                            w = open_stack.back();
                            g.V[w]->compNum = scc_count;
                            open_stack.pop_back();
                        } while(v != w);
                        scc_count++;
                    }
                } else {
                    // continue iterating over out-edges
                    auto w = (*it).target_node();
                    auto w_ptr = static_cast<Node>(w);

                    if(w->compNum == 0) {
                        // we see w for the first time, continue dfs there
                        dfs_stack.emplace_back(w_ptr, w.first_out_edge(), dfs_count);
                    } else if(w->compNum < 0) {
                        // w was already visited, but is still open
                        // since compnum is negative, max gives the lower absolute value
                        v->compNum = std::max(v->compNum, w->compNum);
                        ++it;
                    } else {
                        // w was visited and is not open, i.e. w is already done
                        ++it; // since we did not pop from the dfs_stack this will advance the loop
                    }
                }
            }
        }
        #else
        auto dfs_stack  = std::vector<NodeOf(g)>();
        dfs_stack.reserve(g.numberOfEdges()); // TODO maybe use something else

        for(auto start : g.V) {
            if(start->compNum == 0) tarjan_rec(start, dfs_stack, open_stack);
        }
        #endif
    }


    auto cmg_internal(Node& v, std::vector<Node>& dfs_stack, std::vector<Node>& open_stack, std::vector<int>& root_stack) {
        int dfsNum = --dfs_count;
        g.V[v]->compNum = dfsNum;
        root_stack.emplace_back(dfsNum);
        open_stack.emplace_back(v);

        auto sz = dfs_stack.size();
        
        for(auto e : g.V[v].out_edges()) dfs_stack.emplace_back(e.target_node());

        while(dfs_stack.size() > sz) {
            auto w = g.V[dfs_stack.back()];
            dfs_stack.pop_back();
            auto d = w->compNum;
            if(d > 0) continue; // TODO
            if(d == 0) cmg_internal(w, dfs_stack, open_stack, root_stack);
            else while(root_stack.back() < d) root_stack.pop_back(); // TODO
        }

        if(root_stack.back() == dfsNum) {
            auto u = open_stack.back(); // TODO migh need to copy
            do {
                u = open_stack.back();
                g.V[u]->compNum = scc_count;
            } while(v != u);
            root_stack.pop_back();
            scc_count++;
        }
    }

    auto cmg() {
        // TODO these three are probably something different
        auto open_stack = std::vector<Node>();
        auto root_stack = std::vector<int>();
        #ifdef DFS_ITERATIVE
        auto dfs_stack  = std::vector<dfs_stack_element<Node, typename NodeObj::IncidentIterator>>();
        
        for(auto start : g.V) {
            // already explored
            if(start->compNum != 0) continue;
            auto start_ptr = &start;
            dfs_stack.emplace_back(start_ptr, start.out_edges().begin(), dfs_count); // TODO is this correct?

            while(!dfs_stack.empty()) {
                auto& [v_ptr, it, dfs_num] = dfs_stack.back();
                auto v = g.V[v_ptr];
                
                if(v->compNum == 0) {
                    // v was newly discovered in the previous iteration
                    v->compNum = dfs_count;
                    root_stack.emplace_back(dfs_count);
                    open_stack.emplace_back(v);
                    dfs_count--;
                }

                if(it == v.out_edges().end()) {
                    // we have backtracked from all neighbours of v, so we are done
                    if(root_stack.back() == dfs_num) {
                        auto u = open_stack.back();
                        do {
                            u = open_stack.back();
                            open_stack.pop_back();
                            g.V[u]->compNum = scc_count;
                        } while(v != u);
                        root_stack.pop_back();
                        scc_count++;
                    }
                    // we can finaly pop v from the stack now
                    dfs_stack.pop_back();
                } else {
                    auto w = (*it).target_node();
                    auto w_ptr = &w;

                    if(w->compNum == 0) {
                        // we see w for the first time, continue dfs there
                        dfs_stack.emplace_back(w_ptr, w.out_edges().begin(), dfs_count);
                    } else if(w->compNum > 0) {
                        // w was already visited but is still open
                        // since compnum is negative, max gives the lower absolute value
                        v->compNum = std::max(v->compNum, w->compNum);
                        // go to next neighbor of v in next iteration
                        ++it;
                    } else {
                        // w was visited and is not open, i.e. w is already done
                        ++it; // since we did not pop from the dfs_stack this will advance the loop
                    }
                }
            }
        }
        #else
        auto dfs_stack  = std::vector<NodeOf(g)>();

        for(auto start : g.iter_nodes()) {
            if(start->compNum == 0) cmg_internal(start, dfs_stack, open_stack, root_stack);
        }
        #endif
    }
    auto ks() {
        // TODO requires other datastructure than what we are using right now
    }

    bool check() {
        // if constexpr (fg::DEBUG) {
            for(auto v : g.V) {
                std::cout << static_cast<NodeOf(g)>(v) << ": " << v->compNum << std::endl;
            }
        // }

        int scc_count = 0;
        for(auto v : g.V) {
            // each node is assigned an scc
            assert(v->compNum > 0);
            // compute number of scc
            if(v->compNum > scc_count) scc_count = v->compNum;
        }

        // each scc in [1, scc_count] contains at least one node
        auto exists = std::vector<bool>(scc_count, false);
        for(auto v : g.V) exists[v->compNum - 1] = true;
        for(auto e : exists) assert(e);

        // pick an arbitrary (in this case the first according to index ordering) node as root for each scc
        auto scc_roots = std::vector<Node>();
        for(auto v : g.V) {
            if(exists[v->compNum - 1]) {
                scc_roots.emplace_back(static_cast<Node>(v));
                exists[v->compNum - 1] = false;
            }
        }
        
        // each root of an scc can reach all other nodes of that scc
        auto reached = std::vector<bool>(g.numberOfNodes(), false); 
        for(auto root : scc_roots) {
            std::vector<Node> dfs_stack;
            dfs_stack.emplace_back(root);
            while(!dfs_stack.empty()) {
                auto v = dfs_stack.back();
                dfs_stack.pop_back();
                if(reached[v]) continue;
                else {
                    reached[v] = true;
                    for(auto w : g.V[v].adjacent_nodes()) {
                        if(w->compNum != g.V[root]->compNum) continue;
                        dfs_stack.emplace_back(w);
                    }
                }
            }
        }
        assert(std::all_of(reached.cbegin(), reached.cend(), [](auto b) { return b; }));

        // each node of an scc can reach the root node of its scc.

        // first, compute for each node its predecessors within the same scc
        using PredList = std::vector<std::vector<Node>>;
        PredList preds(g.numberOfNodes());
        for(auto v : g.V) {
            for(auto w : v.adjacent_nodes()) {
                if(v->compNum == w->compNum) {
                    preds[static_cast<Node>(w)].emplace_back(v);
                }
            }
        }
        
        auto can_reach_root = std::vector<bool>(g.numberOfNodes(), false); 
        auto reached_back = std::queue<Node>();
        // roots can reach roots (duh!)
        for(auto v : scc_roots) {
            reached_back.emplace(v);
            can_reach_root[v] = true;
        }
        // every (recursive) predecessor of any node that can reach root can reach root as well
        while(!reached_back.empty()) {
            auto current = reached_back.front();
            reached_back.pop();
            // every predecessor of current can reach root
            for(auto p : preds[current]) {
                if(can_reach_root[p]) continue;
                reached_back.emplace(p);
                can_reach_root[p] = true;
            }
        }
        assert(std::all_of(can_reach_root.cbegin(), can_reach_root.cend(), [](auto b) { return b; }));

        // there are no inter-scc cycles
        // since sccs are numbered in a very specific order, we can just check
        // if an edge can reach into an earlier scc

        return true;
    }
};

#endif