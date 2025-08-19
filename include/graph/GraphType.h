#ifndef _FG_GRAPHTYPE_H
#define _FG_GRAPHTYPE_H

#include "common.h"
#include "meta.h"
#include <list>
#include <type_traits>

namespace fg {

    // enum GraphTypeDescriptorKeys {
    //     storage,
    //     eac,
    //     vac,
    //     allowed_node_types,
    //     allowed_edge_types
    // };

    enum class StorageType {
        STATIC,
        DYNAMIC
    };

    enum class EdgeAccess {
        E_DIRECT,
        E_HALF_INDIRECT,
        E_INDIRECT
    };

    enum class NodeAccess {
        V_DIRECT,
        V_INDIRECT
    };

    enum class Directed {
        DIRECTED,
        UNDIRECTED
    };

    enum class Operation {
        CONTRACT
    };

    // TODO tree for operations and their dependencies

    template<typename T>
    concept OperationList = TListT<T> && std::is_same_v<Operation, typename T::ElementType>;

    // TODO somehow split type and field name, so both can be reused
    #define GraphTypeDescriptorParameters \
        StorageType   _storage, \
        Directed      _directed, \
        NodeAccess    _vac, \
        EdgeAccess    _eac, \
        TypeListT     _AllowedNodeTypes, \
        TypeListT     _AllowedEdgeTypes, \
        OperationList _AllowedOperations

    // forward declaration
    template<GraphTypeDescriptorParameters>
    struct GraphTypeDescriptor;

    template<typename T>
    struct graph_parameters_helper : std::false_type { };

    template<GraphTypeDescriptorParameters>
    struct graph_parameters_helper<GraphTypeDescriptor<
        _storage,
        _directed,
        _vac,
        _eac,
        _AllowedEdgeTypes,
        _AllowedNodeTypes,
        _AllowedOperations
    >> : std::true_type { };

    // tests whether a given type T is a template instantiation of GraphTypeDescriptor
    template<typename T>
    concept GraphType = graph_parameters_helper<T>::value;

    // checks wether a given type T may be attached to nodes of a Graph with type parameters par
    template<typename T, typename par>
    concept node_attachable = GraphType<par> && par::template attachable_node<T>;

    // checks wether a given type T may be attached to edges of a Graph with type parameters par
    template<typename T, typename par>
    concept edge_attachable = GraphType<par> && par::template attachable_edge<T>;

    // some more forward decls so we can have the GraphTypeDescriptor compute these types for us
    // ----------------------------------------------------------------------------------------------------------------
    
    template<GraphType>
    struct GraphDataStructure;

    template<GraphType par, node_attachable<par> = NoneType, edge_attachable<par> = NoneType>
    class Graph;

    template<std::size_t, std::size_t>
    struct NodeData;

    template<GraphType>
    struct NodeEntry;

    template<GraphType par, node_attachable<par>, edge_attachable<par>, bool = false>
    struct NodeIter;

    template<GraphType par, node_attachable<par>, edge_attachable<par>, bool = false>
    struct NodeIterator;

    template<GraphType par, node_attachable<par>, edge_attachable<par>>
    class NodeInterpreter;

    template<std::size_t, std::size_t>
    struct EdgeData;

    template<GraphType>
    struct EdgeEntry;

    template<GraphType par, node_attachable<par>, edge_attachable<par>, bool = false>
    struct EdgeIter;

    template<GraphType par, node_attachable<par>, edge_attachable<par>, bool = false>
    struct EdgeIterator;

    template<GraphType par, node_attachable<par>, edge_attachable<par>>
    class EdgeInterpreter;

    
    // ----------------------------------------------------------------------------------------------------------------


    template<GraphTypeDescriptorParameters>
    struct GraphTypeDescriptor {
        using Self = GraphTypeDescriptor;

        // These objects should not be constructed. Their only purpose is to hold type-data for meta-programming
        GraphTypeDescriptor() = delete;
        
        static constexpr StorageType storage  = _storage;
        static constexpr Directed    directed = _directed;
        static constexpr NodeAccess  vac      = _vac;
        static constexpr EdgeAccess  eac      = _eac;
        using            AllowedNodeTypes     = _AllowedNodeTypes;
        using            AllowedEdgeTypes     = _AllowedEdgeTypes;
        using            AllowedOperations    = _AllowedOperations;

        // precompute some types
        using DataStructure   = GraphDataStructure<Self>;
        
        using NodeData        = ::fg::NodeData<AllowedNodeTypes::size, AllowedNodeTypes::alignment>;
        using NodeEntry       = ::fg::NodeEntry<Self>;

        template<typename NodeType, typename EdgeType>
        using NodeInterpreter = ::fg::NodeInterpreter<Self, NodeType, EdgeType>;
        
        using EdgeData        = ::fg::EdgeData<AllowedEdgeTypes::size, AllowedEdgeTypes::alignment>;
        using EdgeEntry       = ::fg::EdgeEntry<Self>;

        template<typename NodeType, typename EdgeType>
        using EdgeInterpreter = ::fg::EdgeInterpreter<Self, NodeType, EdgeType>;
        
        using NodeIndex       = ::fg::IndexType<std::conditional_t<
            /* if   */ storage == StorageType::STATIC,
            /* then */ uint,
            /* else */ typename std::list<NodeEntry>::iterator
        >, NODE_DISCRIMINATOR>;
        using NodeDataIndex   = ::fg::IndexType<std::conditional_t<
            /* if   */ storage == StorageType::STATIC,
            /* then */ uint,
            /* else */ typename std::list<NodeEntry>::iterator
        >, NODE_DATA_DISCRIMINATOR>;
        using EdgeIndex       = ::fg::IndexType<std::conditional_t<
            /* if   */ storage == StorageType::STATIC,
            /* then */ uint,
            /* else */ typename std::list<EdgeEntry>::iterator
        >, EDGE_DISCRIMINATOR>;
        using EdgeDataIndex   = ::fg::IndexType<std::conditional_t<
            /* if   */ storage == StorageType::STATIC,
            /* then */ uint,
            /* else */ typename std::list<EdgeData>::iterator
        >, EDGE_DATA_DISCRIMINATOR>;


        template <StorageType new_storage>
        using set_storage_type = GraphTypeDescriptor<
            new_storage,                                // <-- change is happening here
            directed, vac, eac, AllowedNodeTypes, AllowedEdgeTypes, AllowedOperations
        >;

        template <Directed new_directed>
        using set_directed = GraphTypeDescriptor<
            storage,
            new_directed,                               // <-- change is happening here
            vac, eac, AllowedNodeTypes, AllowedEdgeTypes, AllowedOperations
        >;

        template <NodeAccess new_vac>
        using set_node_access = GraphTypeDescriptor<
            storage, directed,
            new_vac,                                    // <-- change is happening here
            eac, AllowedNodeTypes, AllowedEdgeTypes, AllowedOperations
        >;

        template <EdgeAccess new_eac>
        using set_edge_access = GraphTypeDescriptor<
            storage, directed, vac,
            new_eac,                                    // <-- change is happening here
            AllowedNodeTypes, AllowedEdgeTypes, AllowedOperations
        >;

        // adds a type for pre-computation of node storage requirements
        template<typename T>
        using add_node_type = GraphTypeDescriptor<
            storage, directed, vac, eac,
            typename AllowedNodeTypes::template add<T>, // <-- change is happening here
            AllowedEdgeTypes, AllowedOperations
        >;

        // checks wether a given type T was previously declared as attachable
        template<typename T>
        static constexpr inline bool attachable_node = AllowedNodeTypes::template contains<T> || std::is_same_v<T, NoneType>;

        template<typename T>
        using add_edge_type = GraphTypeDescriptor<
            storage, directed, vac, eac, AllowedNodeTypes,
            typename AllowedEdgeTypes::template add<T>, // <-- change is happening here
            AllowedOperations
        >;
        
        template<typename T>
        static constexpr inline bool attachable_edge = AllowedEdgeTypes::template contains<T> || std::is_same_v<T, NoneType>;

        template<Operation o>
        using allow_operation = GraphTypeDescriptor<
            storage, directed, vac, eac, AllowedNodeTypes, AllowedEdgeTypes,
            typename AllowedOperations::template add<o> // <-- change is happening here
        >;

        template<Operation o>
        static constexpr inline bool is_allowed = AllowedOperations::contains(o);

        template<StorageType st>
        static constexpr inline bool has_storage = st == storage;
    };

    // use this to reexpose using delarations
    template<GraphType T>
    struct _INTERNAL_GraphInfo {
        using DataStructure   = T::DataStructure;
        
        using NodeData  = T::NodeData;
        using NodeEntry = T::NodeEntry;
        using NodeIndex = T::NodeIndex;
        
        using EdgeData  = T::EdgeData;
        using EdgeEntry = T::EdgeEntry;
    };

    template<typename T>
    struct _INTERNAL_GraphInfoHelper;

    template<typename T>
    struct GraphTraits : std::enable_if<false, std::false_type> { }; // never enabled by default

    using DefaultGraphType = GraphTypeDescriptor<
        StorageType::STATIC,
        Directed::UNDIRECTED,
        NodeAccess::V_DIRECT,
        EdgeAccess::E_INDIRECT,
        fg::TypeList<>,
        fg::TypeList<>,
        fg::TList<Operation>
    >;

}

#endif