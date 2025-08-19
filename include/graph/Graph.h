#ifndef _FASTGRAPH_GRAPH_H
#define _FASTGRAPH_GRAPH_H

#include "../common.h"
#include "GraphType.h"
#include "Node.h"
#include "Edge.h"
#include "meta.h"
#include <memory>
#include <span>
#include <type_traits>
#include <vector>

namespace fg {

    template<GraphType par>
    struct FG_EMPTY_BASE GraphDataStructure : NodeContainer<par>, EdgeContainer<par> {
        using EdgeList  = std::span<const UIntPair>;
        using NodeIndex = typename par::NodeIndex;
        using EdgeIndex = typename par::EdgeIndex;

        uint n, m;

        GraphDataStructure(const uint n, const uint m, EdgeList edgelist) requires (par::storage == StorageType::STATIC)
                          : NodeContainer<par>(n+1), EdgeContainer<par>(m), n(n), m(m) {
            std::vector<uint> nextFree(n);
            // compute degrees for each node first
            for(auto& [u, v] : edgelist) {
                nextFree[u]++;
                if constexpr (par::directed == Directed::UNDIRECTED) nextFree[v]++;
            }

            // calculate prefix-sum of nextFree, which currently only holds the degrees
            uint previousSum = 0;
            for(auto& prefix : nextFree) {
                auto degree = prefix;
                prefix = previousSum;
                previousSum += degree;
            }

            // make nodes first
            NodeIndex currentNode = 0;
            for(auto first_edge : nextFree) {
                if constexpr (par::vac == NodeAccess::V_DIRECT) {
                    this->_nodes.emplace_back(first_edge);
                } else {
                    this->_nodes.emplace_back(first_edge, currentNode++);
                }
            }
            // dummy node so we don't have to handle the last node differently
            if constexpr (par::vac == NodeAccess::V_DIRECT) {
                this->_nodes.emplace_back(previousSum);
            } else {
                this->_nodes.emplace_back(previousSum, n);
            }

            // enforce default destructability of values within this->edges, as we implicitely end some lifetimes
            static_assert(
                std::is_trivially_destructible_v<typename decltype(this->_edges)::value_type>,
                "Edge entries are not trivially destructible, thus constructing them in-palce without first \
                destroying the previous value is possibly UB. This should not have happened."
            );
            // nextFree tells us where to put an edge
            EdgeIndex next_edge_index = 0;
            for(auto& [u, v] : edgelist) {
                if constexpr (par::directed == Directed::DIRECTED) {
                    auto nextFree_u = nextFree[u]++;
                    std::construct_at(&(this->_edges[nextFree_u]), v);
                } else {
                    auto nextFree_u = nextFree[u]++;
                    auto nextFree_v = nextFree[v]++;
                    if constexpr (par::eac == EdgeAccess::E_DIRECT) {
                        std::construct_at(&this->_edges[nextFree_v], u);
                        std::construct_at(&this->_edges[nextFree_u], v);
                    } else if constexpr (par::eac == EdgeAccess::E_HALF_INDIRECT) {
                        std::construct_at(&this->_edges[nextFree_v], u, nextFree_u);
                        std::construct_at(&this->_edges[nextFree_u], v);
                    } else { // eac == EdgeAccess::EdgeAccess::E_INDIRECT
                        std::construct_at(&this->_edges[nextFree_v], u, next_edge_index   );
                        std::construct_at(&this->_edges[nextFree_u], v, next_edge_index++ );
                    }
                }
            }
        }

        GraphDataStructure(const uint n, const uint m, EdgeList edgelist) requires (par::storage == StorageType::DYNAMIC)
                          : NodeContainer<par>(n), EdgeContainer<par>(m), n(n), m(m) {
            // TODO
        }


        void swap(GraphDataStructure& other) noexcept {
            this->_nodes.swap(other.nodes);
            this->edges.swap(other.edges);
            std::swap(n, other.n);
            std::swap(m, other.m);
            if constexpr (par::vac == NodeAccess::V_INDIRECT) { this->node_data.swap(other.node_data); }
            if constexpr (par::eac == EdgeAccess::E_INDIRECT) { this->edge_data.swap(other.edge_data); }
        }

        typename par::NodeEntry& operator[](typename par::NodeIndex idx) {
            ifstorage(StorageType::STATIC) return this->_nodes[static_cast<uint>(idx)];
            else                           return *(idx.idx);
        }
        typename par::EdgeEntry& operator[](typename par::EdgeIndex idx) {
            ifstorage(StorageType::STATIC) return this->_edges[static_cast<uint>(idx)];
            else                           return *(idx.idx);
        }
        // typename par::NodeData& operator[](typename par::NodeDataIndex idx)
        typename par::EdgeData& operator[](typename par::EdgeDataIndex idx) {
            ifstorage(StorageType::STATIC) return this->edge_data[static_cast<uint>(idx)];
            else                           return *(idx.idx);
        }

    };


    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType>
    class Graph : public GraphTraits<Graph<par, NodeType, EdgeType>> {
        // friend other graph classes for conversion operators 
        template<GraphType otherPar, node_attachable<otherPar> otherNodeType, edge_attachable<otherPar> otherEdgeType>
        friend class Graph;

        using Data     = par::DataStructure;
        // using NodeIter = typename par::template NodeIter<NodeType, EdgeType>;
        // // using EdgeIter = typename par::template EdgeIter<NodeType, EdgeType>;
        // using EdgeIter = typename par::template NodeIter<NodeType, EdgeType, true>; // TODO make this an EdgeIter specialization

        using NodeIter = NodeIterator<par, NodeType, EdgeType, false>;
        using EdgeIter = EdgeIterator<par, NodeType, EdgeType, false>;

        using StaticGraph = Graph<typename par::template set_storage_type<fg::StorageType::STATIC>, NodeType, EdgeType>;

        std::shared_ptr<Data> g; // TODO i would like to handle ownership differently.
                                // TODO there should be a graph that is the "owner" from which others "borrow"
        // std::unique_ptr<Data>* previous;

    public:
        using GraphParameters = par;
        using Node = typename par::template NodeInterpreter<NodeType, EdgeType>;
        using Edge = typename par::template EdgeInterpreter<NodeType, EdgeType>;
        using NodeIndex = typename par::NodeIndex;
        using EdgeIndex = typename par::EdgeIndex;

        // construct graph by stealing the underlying graph from other
        template<typename otherNodeType, typename otherEdgeType>
        requires (std::is_default_constructible_v<NodeType> && std::is_default_constructible_v<EdgeType>) // TODO constructor without this restriction
        Graph(Graph<par, otherNodeType, otherEdgeType>& other) : g(other.g), V(this), E(this)
        {
            // do not start the lifetime of a NoneType object. this should allow us to cast
            // Graph<par, S, T> to Graph<par, NoneType, T> and back in certain scenarios
            if constexpr (!IsNone<NodeType>) {
                for(auto v : V) {
                    std::construct_at(static_cast<NodeType*>(v));
                }
            }

            if constexpr (!IsNone<EdgeType>) {
                for(auto e : E) {
                    std::construct_at(static_cast<EdgeType*>(e));
                    // TODO gcc correctly warns that _fg_data_pad is only 12 bytes and sizeof(e_type)=16 in
                    // TODO the case of e_type = edge_dfs_data. however, e_type only contains 12 byte of 
                    // TODO data and 4 byte of tail-padding so we should make gcc assume that what we are 
                    // TODO doing here is correct
                }
            }
        }

        // move constructor
        Graph(Graph&& other) noexcept requires (std::is_default_constructible_v<NodeType> && std::is_default_constructible_v<EdgeType>) : g(std::move(other.g)) {
            for(auto v : V) {
                new(static_cast<NodeType*>(v)) NodeType;
            }
            for(auto e : E) {
                new(static_cast<EdgeType*>(e)) EdgeType;
            }
        }

        // constructs a graph directly
        Graph(int n, int m, std::span<const UIntPair> edgelist) : g(std::make_shared<Data>(n, m, edgelist)), V(this), E(this) {
            if constexpr (!IsNone<NodeType>) {
                for(auto v : V) {
                    new(static_cast<NodeType*>(v)) NodeType;
                }
            }
            if constexpr (!IsNone<EdgeType>) {
                for(auto e : E) {
                    new(static_cast<EdgeType*>(e)) EdgeType;
                }
            }
        }

        const bool empty()         const { return g->n == 0; }
        const uint numberOfNodes() const { return g->n; }
        const uint n() const { return g->n; }
        const uint numberOfEdges() const { return g->m; }

        // // iterates over all nodes in the graph
        // NodeIter iter_nodes() {
        //     ifstorage (fg::StorageType::STATIC) return { *g, 0, g->n };
        //     else                   return { *g, g->_nodes.begin(), g->_nodes.end() };
        // }
        // // iterates over all edges in the graph
        // EdgeIter iter_edges() {
        //     ifstorage (fg::StorageType::STATIC) {
        //         ifdirected return { *g, 0, g->m };     // TODO is this correct?
        //         else       return { *g, 0, 2 * g->m }; // TODO can we skip already iterated half-edges?

        //     } else return { *g, g->edges.begin(), g->edges.end() };
        // }

        // TODO
        // EdgeIter iter_undirected_edges() requires (par::directed == fg::UNDirected::DIRECTED) { }

        Node firstNode() {
            ifstorage(StorageType::STATIC) return V[NodeIndex { 0 }];
            else                           return V[NodeIndex { g->_nodes.begin() }];
        }
        NodeIndex firstNodeIndex() {
            ifstorage(fg::StorageType::STATIC) return { 0 };
            else                               return { g->_nodes.begin() };
            
        }
        Node lastNode() {
            return V[NodeIndex { this->numberOfNodes() - 1 }];
        }

        Edge firstEdge() {
            return V[EdgeIndex { 0 }];
        }
        Edge lastEdge() {
            return V[EdgeIndex { this->numberOfEdges() - 1 }];
        }

        // Node operator[](const FixedNodeId idx) requires (par::storage == StorageType::STATIC) {
        //     return { *g, static_cast<uint>(idx) };
        // }
        // Node operator[](const NodeIndex idx) {
        //     return { *g, idx };
        // }
        // // TODO NodeArrayFunctor
        // Edge operator[](const EdgeIndex idx) {
        //     // TODO get source
        //     return { *g, 0, idx };
        // }

        const uint degree(NodeIndex v) const {
            ifstorage(StorageType::STATIC) {
                return static_cast<const uint>(g->_nodes[v.next()].first_neighbor) - static_cast<const uint>(g->_nodes[v].first_neighbor);
            } else {
                static_assert(false, "Not set implemented"); // TODO
            }
        }

        const bool hasEdge(NodeIndex u, NodeIndex v) {
            // find node with smaller neighborhood
            if(degree(u) > degree(v)) std::swap(u, v);

            // iterate neighborhood until t is found
            for(auto n : (*this)[u].iter_adjacent_nodes()) {
                if(static_cast<NodeIndex>(n) == v) {
                    return true;
                }
            }
            // t not found, thus no edge {u, v}
            return false;
        }

        // freezes this graph and turns it into a static graph.
        StaticGraph finalize() const requires (par::storage == fg::StorageType::DYNAMIC) {
            static_assert(false, "Not yet implemented");
            return { };
        }

        operator Data& () {
            return *g;
        }

        struct Nodes {
            const Graph* self;

            Nodes(Graph* self) : self(self) { }

            NodeIter begin() {
                return NodeIter {
                    *(self->g),
                    constexpr_if<par::template has_storage<fg::StorageType::STATIC>>(
                        0u, // <- fixes narrowing conversion warning
                        self->g->_nodes.begin()
                    )
                };
            }
            NodeIter end() {
                return NodeIter {
                    *(self->g),
                    constexpr_if<par::template has_storage<fg::StorageType::STATIC>>(
                        self->g->n,
                        self->g->_nodes.end()
                    )
                };
            }

            NodeIter from(NodeIndex v) {
                return NodeIter {
                    *self,
                    v
                };
            }
            NodeIter to(NodeIndex v) {
                return NodeIter {
                    *self,
                    // iterating withing from(v) and to(v) requires to(v) to be
                    // one past the end
                    std::next(v)
                };
            }

            Node operator[](const NodeIndex idx) {
                return { *(self->g), idx };
            }
        };
        struct Edges {
            Graph* self;
            
            Edges(Graph* self) : self(self) { }

            // TODO either pass real source node or no source node at all
            EdgeIter begin() {
                ifstorage(fg::StorageType::STATIC) {
                    return EdgeIter(*self, 0, 0);
                } else {
                    return EdgeIter(*self, self->g->_nodes.begin(), self->g->_edges.begin());
                }
            }
            EdgeIter end() {
                ifstorage(fg::StorageType::STATIC) {
                    ifdirected return EdgeIter(*self, 0, self->g->m);
                    else       return EdgeIter(*self, 0, self->g->m * 2);
                } else {
                    return EdgeIter(*self, self->g->_nodes.begin(), self->g->_edges.end());
                }
            }
        };

        Nodes V;
        Edges E;


        ~Graph() {
            // since we constructed those things previously, we should also destroy them
            if constexpr (!IsNone<NodeType>) {
                for(auto v : V) {
                    std::destroy_at(static_cast<NodeType*>(v));
                }
            }
            if constexpr (!IsNone<EdgeType>) {
                for(auto e : E) {
                    std::destroy_at(static_cast<EdgeType*>(e));
                }
            }

            // move ownership of the datastructure back to its previous owner
            // if(previous) previous->swap(g);
        }
    };

    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType>
    struct GraphTraits<Graph<par, NodeType, EdgeType>> {
        using GraphParameters = par;
        using Node      = NodeInterpreter<par, NodeType, EdgeType>;
        using NodeIndex = typename par::NodeIndex;
        using NodeIter  = NodeIterator<par, NodeType, EdgeType, false>;
        
        using Edge      = EdgeInterpreter<par, NodeType, EdgeType>;
        using EdgeIndex = typename par::EdgeIndex;
        using EdgeIter  = EdgeIterator<par, NodeType, EdgeType, false>;

        using AdjacentNodeIter = NodeIterator<par, NodeType, EdgeType, true>;
        using IncidentEdgeIter = EdgeIterator<par, NodeType, EdgeType, true>;
    };


    template<typename t, GraphType gt>
    class NodeArray {
        // since vector<bool> is not actually a vector of bools, its operator[] does not return bool&, so we need this:
        using t_ref = typename std::vector<t>::reference;

        std::vector<t> data;

    public:
        NodeArray(GraphDataStructure<gt>& g) : data(g.n) { }

        t_ref operator[](typename gt::NodeIndex v) {
            return data[v];
        }
    };

    template<typename t, GraphType gt>
    class EdgeArray {
        // since vector<bool> is not actually a vector of bools, its operator[] does not return bool&, so we need this:
        using t_ref = typename std::vector<t>::reference;

        std::vector<t> data;

    public:
        EdgeArray(GraphDataStructure<gt>& g) : data(g.m) { }

        t_ref operator[](gt::EdgeIndex e) {
            return data[e];
        }
    };

}

#endif // ifndef FASTGRAPH_GRAPH_H
