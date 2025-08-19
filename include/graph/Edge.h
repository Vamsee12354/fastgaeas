#ifndef _FG_GRAPH_EDGE_H
#define _FG_GRAPH_EDGE_H

#include "../common.h"
#include "GraphType.h"
#include "meta.h"
#include <cstddef>
#include <iterator>
#include <list>
#include <type_traits>
#include <vector>

namespace fg {
    // TODO standard index type for edges. will need to be replaced for dynamic graphs 
    // using EdgeIndex = IndexType<uint, EDGE_DISCRIMINATOR>;
    // static constexpr EdgeIndex NONE_E { NONE };
    // using EdgeId = ::fg::IndexType<uint, NODE_ID_DISCRIMINATOR>; // TODO std::size_t?
    // static constexpr EdgeId NONE_E { NONE };

    // blob of data of proper size (possibly excluding tail padding) and aligned properly
    template<std::size_t data_size, std::size_t data_alignment>
    struct EdgeData {
        alignas(data_alignment) std::byte data[data_size];

        // EdgeData is explicitely trivially destructible
        ~EdgeData() = default;
    };

    template<GraphType gt>
    struct EdgeEntry {
        using EdgeIndex = typename gt::EdgeIndex;

        union HalfDirectStorage {
            EdgeIndex    data_idx;
            gt::EdgeData data;
        };
        using DataType = std::conditional_t<
            /* if   */ (gt::eac == EdgeAccess::E_DIRECT),
            /* then */ typename gt::EdgeData,
            /* else */ std::conditional_t<
                /* if   */ (gt::eac == EdgeAccess::E_INDIRECT),
                /* then */ typename gt::EdgeDataIndex,
                // else case is gt::eac == E_HALF_INDIRECT
                /* else */ HalfDirectStorage
            >
        >;
        using TargetType = const gt::NodeIndex;

        DataType   data;
        TargetType target;

        EdgeEntry() : data(), target() { }
        explicit EdgeEntry(const uint target) requires (gt::eac == EdgeAccess::E_DIRECT) :
            data(), target(target) { }
        explicit EdgeEntry(const uint target, const uint data_idx) requires (gt::eac == EdgeAccess::E_INDIRECT) :
            data(data_idx), target(target) { }
        explicit EdgeEntry(const uint target, const uint data_idx = -1) requires (gt::eac == EdgeAccess::E_HALF_INDIRECT) :
            data(data_idx), target(target) { }

        // EdgeEntry is explicitely trivially destructible
        ~EdgeEntry() = default;
    };

    template<GraphType par>
    struct EdgeContainer {
        using EdgeEntryType = par::EdgeEntry;
        
        template<typename T>
        using container = std::conditional_t<
            /* if   */ par::storage == StorageType::STATIC,
            /* then */ std::vector<T>,
            // otherwise its a dynamic graph
            /* else */ std::list<T>
        >;
        using data_container = std::conditional_t<
            /* if   */ par::eac == EdgeAccess::E_INDIRECT,
            /* then */ container<typename par::EdgeData>,
            /* else */ EmptyType
        >;

        container<EdgeEntryType> _edges;
        
        // // TODO test the following
        // // these should not incur any additional runtime cost except for during construction
        // container<NodeIndex> source_nodes; // TODO maybe save in edge
        // container<EdgeIndex> opposites;    // TODO maybe save directly at edge
        
        FG_COMPACT data_container edge_data;

        EdgeContainer(uint m) : _edges(constexpr_if<par::directed == Directed::UNDIRECTED>(2*m, m)), edge_data(m) {//, source_nodes(m), opposites(m), edge_data(m) {
            // if constexpr (par::storage == STATIC) edges.reserve(m);
        }
    };

    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType, bool from_node>
    struct EdgeIterator {
        using NodeIndex = typename par::NodeIndex;
        using EdgeIndex = typename par::EdgeIndex;

        using EdgeObj = typename par::template EdgeInterpreter<NodeType, EdgeType>;
        using Graph   = par::DataStructure;

        // iterator typedefs
        using iterator_category = std::random_access_iterator_tag; // TODO
        using value_type        = EdgeObj;
        using difference_type   = int; // TODO long?
        using pointer           = void; // TODO
        using reference         = EdgeObj; // TODO

        Graph*    g; // TODO
        EdgeIndex self;
        NodeIndex source_node; // TODO only if this is required
        
        EdgeIterator() { } // TODO
        EdgeIterator(Graph& g, NodeIndex source_node, const EdgeIndex start_idx) : g(&g), self(start_idx), source_node(source_node) {
            ifstorage(fg::StorageType::STATIC) {
                static_assert(std::random_access_iterator<EdgeIterator>, "EdgeIterator is not random_access_iterator");
            } else {
                static_assert(std::bidirectional_iterator<EdgeIterator>, "EdgeIterator is not bidirection_iterator");
            }
        }

        EdgeIterator(const EdgeIterator& other) = default; // TODO
        EdgeIterator(EdgeIterator&& other) = default;

        EdgeIterator& operator=(const EdgeIterator& other) = default; // TODO
        EdgeIterator& operator=(EdgeIterator&& other) = default; // TODO

        // prefix
        EdgeIterator& operator++() {
            ++self;
            return *this;
        }
        EdgeIterator& operator--() {
            --self;
            return *this;
        }
        // postfix
        EdgeIterator operator++(int) {
            auto tmp = *this;
            ++self;
            return tmp; 
        }
        EdgeIterator operator--(int) {
            auto tmp = *this;
            --self;
            return tmp;
        }
        auto operator<=>(const EdgeIterator& other) const {
            return self <=> other.self;
        }
        // operator== needs to be explicitely defined, since operator<=> is not defaulted
        bool operator==(const EdgeIterator& other) const {
            return self == other.self;
        }

        EdgeIterator operator+(const difference_type& n) const {
            return { g, self + n };
        }
        EdgeIterator& operator+=(const difference_type& n) {
            self += n;
            return *this;
        }
        EdgeIterator operator-(difference_type n) const {
            return { g, self - n };
        }
        EdgeIterator& operator-=(const difference_type& n) {
            self -= n;
            return *this;
        }

        difference_type operator-(const EdgeIterator& other) const {
            return self - other.self;
        }

        EdgeObj operator*() const {
            return { *g, source_node, self };
        }
        EdgeObj operator[](const difference_type& n) const {
            return { *g, source_node, self + n };
        } 

        // TODO I should do something about operator->()
        // EdgeObj operator->() const {
        //     return { g, source_node, self };
        // }
    };
    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType, bool from_edges>
    EdgeIterator<par, NodeType, EdgeType, from_edges> operator+(const typename EdgeIterator<par, NodeType, EdgeType, from_edges>::difference_type n, const EdgeIterator<par, NodeType, EdgeType, from_edges>& iter) {
        return { iter.g, iter.source_node, iter.self + n };
    }


    // EdgeInterpreter is the internal name for EdgeObject. This is to avoid
    // name-clashes as well as to give a better name to what the EdgeObjects
    // actually are internally
    template<GraphType par, node_attachable<par> NodeType, edge_attachable<par> EdgeType>
    class EdgeInterpreter {
    public:
        using NodeIndex = typename par::NodeIndex;
        using EdgeIndex = typename par::EdgeIndex;
        using Data  = par::EdgeData;
        using Graph = par::DataStructure;
        using Node  = par::template NodeInterpreter<NodeType, EdgeType>;

        Graph& g;
        Data& data;
        const NodeIndex source;
        const NodeIndex& target;
        EdgeIndex  self;

        EdgeInterpreter(Graph& g, Data& data, const NodeIndex& source, const NodeIndex& target, EdgeIndex self)
                       : g(g), data(data), source(source), target(target), self(self) {}
        EdgeInterpreter(Graph& g, const NodeIndex& source, EdgeIndex self) requires (par::eac == EdgeAccess::E_DIRECT)
                       : g(g), data(g._edges[self].data), source(source), target(g._edges[self].target), self(self) { }
        EdgeInterpreter(Graph& g, const NodeIndex& source, EdgeIndex self) requires (par::eac == EdgeAccess::E_HALF_INDIRECT)
                       : g(g), data(
                            /* if   */ source < g._edges[self].target ?
                            /* then */ g.edges[self].data.data :
                            /* else */ g.edges[g._edges[self].data.data_idx].data.data // TODO make this less ugly
                        ), source(source), target(g._edges[self].target), self(self) { }
        EdgeInterpreter(Graph& g, const NodeIndex& source, EdgeIndex self) requires (par::eac == EdgeAccess::E_INDIRECT)
                       : g(g), data(g[g[self].data]),
                         source(source), target(g[self].target), self(self) { }
        
        operator EdgeType&() {
            return *std::launder(reinterpret_cast<EdgeType*>(data.data));
        }
        EdgeType& operator*() {
            return *std::launder(reinterpret_cast<EdgeType*>(data.data));
        }
        EdgeType* operator->() {
            return  std::launder(reinterpret_cast<EdgeType*>(data.data));
        }
        operator EdgeType*() {
            return  std::launder(reinterpret_cast<EdgeType*>(data.data));
        }

        Node source_node() const {
            return { g, source };
        }
        Node target_node() const {
            return { g, target };
        }
        NodeIndex u() const {
            return source;
        }
        NodeIndex v() const {
            return target;
        }
        NodeIndex opposite(NodeIndex v) const {
            if(v == source) {
                return target;
            } else {
                return source;
            }
        }
        bool isSame(EdgeInterpreter& other) const {
            return &data == &(other.data);
        }
        bool isAdjacent(EdgeInterpreter& other) const {
            return source == other.source || source == other.target || target == other.source || target == other.target;
        }
        // TODO find the edge going into the other direction, if possible
        EdgeInterpreter reversed() requires (par::d == Directed::UNDIRECTED) {
            static_assert(false, "reversed() is not yet implemented");
            return {};
        }
        bool isIncident(Node& node) {
            return source == node.self || target == node.self;
        }

        void contract() {
            static_assert(par::allow_contract, "This graph does not allow contraction. Contraction is only defined for dynamic graphs or static graphs with explicit contraction. You either need to convert the graph to a dynamic graph or explicitly enable contraction. Explicit contraction on static graph requires \\Theta(n) time, since a copy will of the underlying data wil be constructed where the edge is contracted");
            static_assert(false, "Not yet implemented");
            // TODO contract in g
        }

        operator EdgeIndex() const {
            return self;
        }

        EdgeIndex operator&() {
            return self;
        }

        ~EdgeInterpreter() = default;
    };
}

#endif