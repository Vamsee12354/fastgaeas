#ifndef _FG_DFS_H
#define _FG_DFS_H
#include "../Graph.h"
#include "../algorithm.h"
#include "graph/GraphType.h"
using namespace fg;

// defines the type of a single entry of the NodeArray
struct dfs_node {
    int dfsnum;
    int compnum;
    
    dfs_node() : dfsnum(0), compnum(0) { }

    auto operator<=>(const dfs_node& other) const = default;
};

// defines the type of a single entry of the EdgeArray
struct dfs_edge {
    auto operator<=>(const dfs_edge& other) const = default;
};

FG_ALGORITHM_CLASS Dfs {
    FG_INIT_ALGORITHM_CLASS_WITH_DEFAULT_TYPES(dfs_node, dfs_edge);

public:
    Graph g;
    int dfsnumCount;
    int compnum_count;

    struct dfs_stack_element {
        using EdgeIter = GraphTraits<Graph>::IncidentEdgeIter;
        
        NodeOf(g) v;
        EdgeIter  it;

        dfs_stack_element(NodeOf(g) v, EdgeIter& it) : v(v), it(it) { }
    };

    Dfs(fg::Graph<T>&... g) : g(g...), dfsnumCount(0), compnum_count(0) { }

    auto FG_NO_INLINE run() {
#ifdef DFS_ITERATIVE
        std::vector<dfs_stack_element> dfs_stack;
        // TODO NodeIter<0>, EdgeIter<0>, HalfEdgeIter<0>, sourceNode(), Graph, Node, camelCase?
        // TODO iter_nodes() -> nodes()
        for(auto start : g.V) {
            if(start->dfsnum != 0) continue; // already explored
            
            auto e = start.incident_edges().begin();
            // TODO is this faster?
            // if(it == it.end()) continue;

            dfs_stack.emplace_back(start, e);
            while(!dfs_stack.empty()) {
                auto& [v_idx, it] = dfs_stack.back();
                auto v = g.V[v_idx];
                if(v->dfsnum == 0) v->dfsnum = ++dfsnumCount;

                if(it == v.incident_edges().end()) { // we visited all edges from v
                    dfs_stack.pop_back();
                    v->compnum = ++compnum_count;
                } else {
                    auto w = (*it).target_node();
                    ++it;
                    if(w->dfsnum == 0) { // w was not already visited
                        auto w_it = w.incident_edges().begin();
                        dfs_stack.emplace_back(w, w_it);
                    }
                }

            }
        }
#else
        for(auto v : g.V) {
            if(v->dfsnum == 0) {
                dfs_internal(v);
            }
        }
#endif
    }
private:
    void dfs_internal(NodeObjOf(g)& v) {
        v->dfsnum = ++dfsnumCount;
        for(auto e : v.incident_edges()) {
            auto w = e.target_node();
            if(w->dfsnum == 0) {
                dfs_internal(w);
            }
        }
        v->compnum = ++compnum_count;
    }

    // auto find (std::vector<std::optional<Node<0>>>& certificate, const std::vector<int>& children, const  query) {
    //     // find root of set
    //     NodeIndex current = query;
    //     // the root is either a "real" root or a node whose parent still has unexplored children
    //     while(
    //         certificate[current]
    //         && certificate[current].transform([&](auto x) { return children[static_cast<NodeIndex>(x)]; })
    //                                .value_or(1) == 0
    //     ) {
    //         current = *certificate[current];
    //     }

    //     const NodeIndex root = current;
    //     current = query;

    //     // compress path
    //     while(current != root) {
    //         NodeIndex next = *certificate[current];
    //         certificate[current].emplace(g[root]);
    //         current = next;
    //     }

    //     return root;
    // };

    // bool certify(Node<0> input, std::vector<std::optional<Node<0>>> certificate) {
    //     // the certificate describes a subgraph of G:
    //     // all parents are nodes of G
    //     for(auto& v : certificate) if(v.has_value()) assert(v->belongs_to(g));
    //     // {v, parent[v]} is an edge of G.
    //     for(auto v : g.iter_nodes()) {
    //         assert(certificate[static_cast<NodeIndex>(v)].transform([&](auto x) { return g.hasEdge(v, x); }).value_or(true));
    //     }
    //     // the certificate describes a forest of dfs-tress of G:
    //     auto children  = std::vector<int>(g.numberOfNodes(), 0);
    //     auto leafs     = std::vector<NodeIndex>();
    //     leafs.reserve(this->g.numberOfNodes());
        
    //     // count children for each node
    //     for(auto& v : certificate) v.transform([&children](auto x) { ++children[static_cast<NodeIndex>(x)]; return 0; });
    //     // filter for leafs. leafs dont have children.
    //     for(auto v : g.iter_nodes()) if(children[static_cast<NodeIndex>(v)] == 0) leafs.push_back(v);

    //     for(auto current : leafs) {
    //         while(children[current] == 0) {
    //             for(auto w : g[current].iter_adjacent_nodes()) {
    //                 // if w still has unexplored children left then we see this edge for the first time and it is not yet
    //                 // decided if v and w are on the same leaf-root-path
    //                 if(children[static_cast<NodeIndex>(w)] > 0) continue;
    //                 // if v and w are in the same set then (v, w) is a back-edge, otherwise the edge either connects
    //                 // two distinct trees or two distinct branches of the same tree. both cases should not happen if
    //                 // the certificate desribes a forest of dfs-trees
    //                 assert(find(certificate, children, current) == find(certificate, children, w));
    //             }

    //             auto& next = certificate[current];
    //             if(!next) break; // reached a root
    //             assert(children[static_cast<NodeIndex>(*next)] > 0); // otherwise we've run in a circle
    //             --children[static_cast<NodeIndex>(*next)];
    //             current = *next;
    //         }
    //     }

    //     // there are no tree-edges that were not considered, so there is also no circle which we were unable to enter
    //     for(auto num_children : children) assert(num_children == 0);

    //     // the certificate is a valid dfs-tree/-forest
    //     return true;
    // }
};

#endif