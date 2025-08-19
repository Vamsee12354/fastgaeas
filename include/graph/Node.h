#ifndef _FG_GRAPH_NODE_H
#define _FG_GRAPH_NODE_H

#include "../common.h"
#include "GraphType.h"
#include "meta.h"
#include <cstddef>
#include <iterator>
#include <list>
#include <type_traits>
#include <vector>

namespace fg {
    // TODO standard index type for nodes. will need to be replaced for dynamic graphs 
    // using NodeIndex = IndexType<uint, NODE_DISCRIMINATOR>;
    // static constexpr NodeIndex NONE_V { NONE };

    // using FixedNodeId          = ::fg::IndexType<uint, NODE_ID_DISCRIMINATOR>; // TODO std::size_t?
    // static constexpr FixedNodeId NONE_V { NONE };

    // blob of data of proper size (possibly excluding tail padding) and aligned properly
    template<std::size_t data_size, std::size_t data_alignment>
    struct NodeData {
        alignas(data_alignment) std::byte data[data_size];

        // NodeData is explicitely trivially destructible
        ~NodeData() = default;
    };

    template<GraphType gt>
    struct NodeEntry {
        using StorageType = NodeData<gt::AllowedNodeTypes::size, gt::AllowedNodeTypes::alignment>;
        using NodeIndex   = typename gt::NodeIndex;
        using EdgeIndex   = typename gt::EdgeIndex;
        using DataType    = std::conditional_t<
            /* if   */ gt::vac == NodeAccess::V_DIRECT,
            /* then */ StorageType,
            // else case is gt::vac == V_INDIRECT
            /* else */ NodeIndex
        >;

        DataType  data;
        EdgeIndex first_neighbor; // TODO EdgeIndex, will probably put this into gt
        // TODO first_incident_edge

        NodeEntry() : data(), first_neighbor(NONE) { }
        explicit NodeEntry(const EdgeIndex first_neighbor) requires (gt::vac == NodeAccess::V_DIRECT) :
            data(), first_neighbor(first_neighbor) { }
        explicit NodeEntry(const EdgeIndex first_neighbor, const uint data_idx) requires (gt::vac == NodeAccess::V_INDIRECT) :
            data(data_idx), first_neighbor(first_neighbor) { }
        
        operator typename gt::NodeIndex() const requires (gt::vac == NodeAccess::V_INDIRECT) {
            return data;
        }

        // NodeEntry is explicitely trivially destructible
        ~NodeEntry() = default;
    };

    template<GraphType par>
    struct NodeContainer {
        using NodeEntryType = par::NodeEntry;

        template<typename T>
        using container = std::conditional_t<
            /* if   */ par::storage == StorageType::STATIC,
            /* then */ std::vector<T>,
            // otherwise its a dynamic graph
            /* else */ std::list<T>
        >;
        using data_container = std::conditional_t<
            /* if   */ par::vac == NodeAccess::V_INDIRECT,
            /* then */ container<typename par::NodeData>,
            /* else */ EmptyType
        >;
        
        container<NodeEntryType> _nodes;

        FG_COMPACT data_container node_data;

        NodeContainer(uint n) : _nodes(), node_data(n) {
            ifstorage(StorageType::STATIC) _nodes.reserve(n);
        }
    };

    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType, bool iterate_edges>
    struct Nodes {

    };

    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType, bool from_edges>
    struct NodeIterator {
        using Index       = std::conditional_t<
            /* if   */ from_edges,
            /* then */ typename par::EdgeIndex,
            /* else */ typename par::NodeIndex
        >;

        using NodeObj = typename par::template NodeInterpreter<NodeType, EdgeType>;
        using Graph   = par::DataStructure;

        // these are possibly required for legacy iterators.
        using iterator_category = std::random_access_iterator_tag; // TODO only for static graphs
        using difference_type   = int; // TODO long?
        using value_type        = NodeObj;
        using pointer           = void; // TODO
        using reference         = NodeObj;

        Graph*      g; // TODO
        Index       self;

        NodeIterator() = default; // TODO
        NodeIterator(Graph& g, const Index& self) : g(&g), self(self) {
            ifstorage(fg::StorageType::STATIC) {
                static_assert(std::random_access_iterator<NodeIterator>, "NodeIterator is not random_access_iterator");
            } else {
                static_assert(std::bidirectional_iterator<NodeIterator>, "NodeIterator is not bidirection_iterator");
            }
        }

        // TODO
        // NodeIterator(const NodeIterator& other) : g(other.g), self(other.self) { }
        NodeIterator(const NodeIterator& other) = default;
        NodeIterator(NodeIterator&& other) = default;

        // TODO
        NodeIterator& operator=(const NodeIterator& other) = default;
        NodeIterator& operator=(NodeIterator&& other) = default;


        // prefix
        NodeIterator& operator++() {
            ++self;
            return *this;
        }
        NodeIterator& operator--() {
            --self;
            return *this;
        }
        // postfix
        NodeIterator operator++(int) {
            NodeIterator tmp = *this;
            ++self;
            return tmp;
        }
        NodeIterator operator--(int) {
            NodeIterator tmp = *this;
            --self;
            return tmp;
        }

        NodeIterator operator+(const difference_type& n) const { // TODO requires random access
            return { g, self + n };
        }
        NodeIterator& operator+=(const difference_type& n) { // TODO requires random access
            self += n;
            return *this;
        }
        NodeIterator operator-(const difference_type& n) const { // TODO requires random access
            return { g, self - n };
        }
        NodeIterator& operator-=(const difference_type& n) { // TODO requires random access
            self -= n;
            return *this;
        }

        difference_type operator-(const NodeIterator& other) const { // TODO requires that self - other.self is actually distance
            return self - other.self;
        }

        auto operator<=>(const NodeIterator& other) const { // TODO requires comparability
            return self <=> other.self;
        }

        bool operator==(const NodeIterator& other) const { // TODO requires comparability
            return self == other.self;
        }
        
        NodeObj operator*() const {
            return NodeObj {
                *g,
                CONSTEXPR_IF(
                    from_edges,
                    (*g)[self].target,
                    self
                )
            };
        }
        NodeObj operator[](const difference_type n) const { // TODO requires random access
            return NodeObj {
                *g
                CONSTEXPR_IF(
                    from_edges,
                    g[self + n].target,
                    self + n
                )
            };
        }
        // the pointed-to elements are realised the moment we dereference the
        // iterator, so we cannot have pointers to them
        // TODO maybe this should just point to the data directly?
        auto operator->() const = delete;

    };
    // thanks c++ standard comittee
    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType, bool from_edges>
    NodeIterator<par, NodeType, EdgeType, from_edges> operator+(const typename NodeIterator<par, NodeType, EdgeType, from_edges>::difference_type n, const NodeIterator<par, NodeType, EdgeType, from_edges>& iter) {
        return { iter.g, iter.self + n };
    }


    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType>
    class NodeInterpreter {
    public:
        using Graph     = par::DataStructure;
        using Data      = par::NodeData;
        using NodeIndex = par::NodeIndex;
        using NodeIterT = NodeIter<par, NodeType, EdgeType>;
        using EdgeIterT = EdgeIter<par, NodeType, EdgeType>;
        
        using AdjacentIterator = NodeIterator<par, NodeType, EdgeType, true>; // TODO use GraphInfo instead
        using IncidentIterator = EdgeIterator<par, NodeType, EdgeType, true>;

        Graph&    g;
        Data&     node;
        NodeIndex self;

        // NodeInterpreter(Graph& g, Data& node, const NodeIndex& self) : g(g), node(node), self(self) { }
        NodeInterpreter(Graph& g, const NodeIndex& self) requires (par::vac == NodeAccess::V_DIRECT)
                       : g(g), node(g[self].data), self(self) { }
        NodeInterpreter(Graph& g, const NodeIndex& self) requires (par::vac == NodeAccess::V_INDIRECT)
                       : g(g), node(g.node_data[self]), self(self) { }

        // make nodeinterpreters copy-constructible
        NodeInterpreter(const NodeInterpreter& other) = default;
        // and move-constructible. there is nothing to move here, but some operations require a move constructor
        NodeInterpreter(NodeInterpreter&& other) = default;
        // we cannot copy assign because we hold references that cannot be reassigned
        NodeInterpreter& operator=(NodeInterpreter& other) = delete;
        // however, there should be no move semantics. they don't make a lot of sense here
        NodeInterpreter& operator=(NodeInterpreter&& other) = delete;


        uint degree() {
            return g._nodes[self.next()].first_neighbor - g._nodes[self].first_neighbor;
        }
        bool belongs_to(Graph& g) {
            // TODO it might be possible to be little more lenient here. if multiple graph objects are able to share the
            // TODO same vertex set and data, it might be enough to compare those
            return &(this->g) == &g;
        }

        IterWrapper<IncidentIterator> incident_edges() {
            return {
                /* begin */ IncidentIterator { g, self, g[self].first_neighbor },
                /* end   */ IncidentIterator { g, self, g[self.next()].first_neighbor }
            };
        }

        // iterates of all nodes that are adjacent to this node
        IterWrapper<AdjacentIterator> adjacent_nodes() {
            // TODO i dont know if i like this
            return {
                /* begin */ AdjacentIterator { g, g[self].first_neighbor },
                /* end   */ AdjacentIterator { g, g[self.next()].first_neighbor }
            };
        }

        // NodeIterT iter_successor_nodes() {
        //     // TODO dynamic graphs might need to do this differently
        //     return { g, self.next(), g.n };
        // }
        IterWrapper<IncidentIterator> out_edges() {
            static_assert(par::directed == fg::Directed::DIRECTED, "This operation is not allowed on undirected graphs. Please mark any graph that requires iter_out_edges on any codepath as directed.");
            return {
                /* begin */ IncidentIterator { g, self, g[self].first_neighbor },
                /* end   */ IncidentIterator { g, self, g[self.next()].first_neighbor }
            };
        }
        IncidentIterator first_out_edge() {
            static_assert(par::directed == fg::Directed::DIRECTED, "This operation is not allowed on undirected graphs. Please mark any graph that requires iter_out_edges on any codepath as directed.");
            return { g, self, g[self].first_neighbor };
        }
        IncidentIterator last_out_edge() {
            static_assert(par::directed == fg::Directed::DIRECTED, "This operation is not allowed on undirected graphs. Please mark any graph that requires iter_out_edges on any codepath as directed.");
            return { g, self, g[self.next()].first_neighbor };
        }
        // EdgeIterT iter_in_edges() {
        //     static_assert(par::directed == fg::Directed::DIRECTED, "This operation is not allowed on undirected graphs. Please mark any graph that requires iter_in_edges on any codepath as directed.");
        //     return 0;
        // }
        // TODO add backward iter
        // uint /* TODO change return type to something useful */ iter_predecessor_nodes() {
        //     return 0;
        // }

        // These operations need to be disabled if NodeType is NoneType, since they don't hold any information. This allows
        // NodeInterpreter<par, NoneType, EdgeType> to alias other NodeInterpreter types in some scenarios, as we do not
        // reinterpret cast anything that is not a NoneType object as NoneType
        operator NodeType&() requires (!IsNone<NodeType>) {
            return *std::launder(reinterpret_cast<NodeType*>(node.data));
        }
        NodeType& operator*() requires (!IsNone<NodeType>) {
            return *std::launder(reinterpret_cast<NodeType*>(node.data));
        }
        NodeType* operator->() requires (!IsNone<NodeType>) {
            return  std::launder(reinterpret_cast<NodeType*>(node.data));
        }
        operator NodeType*() requires (!IsNone<NodeType>) {
            return  std::launder(reinterpret_cast<NodeType*>(node.data));
        }

        // this is either ugly but fine, or ugly and really bad
        // NoneType can be anything. conversion is implicit. requires NodeType and EdgeType to be the active type for g.
        // UB otherwise
        template <typename NewNodeType, typename NewEdgeType>
        requires IsNone<NodeType> && IsNone<EdgeType>
        operator NodeInterpreter<par, NewNodeType, NewEdgeType>() {
            return { g, self };
        }
        // anything can become NoneType
        explicit operator NodeInterpreter<par, NoneType, NoneType>() {
            return { g, node, self };
        }
        
        operator NodeIndex() const {
            return self;
        }

        NodeIndex operator&() const {
            return self;
        }

        ~NodeInterpreter() = default;
    };
}

#endif