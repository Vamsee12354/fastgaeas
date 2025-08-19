#ifndef _FG_ALGORITHM_H
#define _FG_ALGORITHM_H

#include <tuple>

#ifdef FG_NO_INLINE_ALGORITHM
#define FG_NO_INLINE __attribute__((noinline))
#else
#define FG_NO_INLINE 
#endif

#define _FG_INTERNAL_SECOND_ARG_(a, b, ...) b
#define _FG_VA_OR_(IF_VA, ELSE, ...) _FG_INTERNAL_SECOND_ARG_(__VA_OPT__(,) IF_VA, ELSE) 

#if defined(FG_CLANGD_AUTOCOMPLETE_FLAG) || defined(__INTELLISENSE__)
#define FG_AUTOCOMPLETE(real, completed) completed
#else
#define FG_AUTOCOMPLETE(real, completed) real
#endif

#define _FG_ALGORITHM_AUTOCOMPLETE_GRAPHPARAMETER_TYPE(NodeType, EdgeType) fg::DefaultGraphType::add_node_type<NodeType>::add_edge_type<EdgeType>

// an algorithm class is just a class that is parameterized by the types of the graphs used internally
#define FG_ALGORITHM_CLASS template<fg::GraphType... T> class

// helper for parameter pack indexing
namespace fg::detail {
    template<int index, typename... Ts>
    using get_t = std::tuple_element_t<index, std::tuple<Ts...>>;

    template<typename T>
    struct argument_type;
    template<typename T, typename U>
    struct argument_type<T(U)> { using type = U; };
    template<typename T>
    using remove_parens = typename argument_type<T>::type;
}

#define _FG_REMOVE_PARENS_FROM_TYPE_(...) fg::detail::remove_parens<void(__VA_ARGS__)>

// TODO expansion of __VA_ARGS__ in _FG_VA_OR_ does not work if __VA_ARGS__ contains more than 1 arg
#define FG_INIT_ALGORITHM_CLASS_WITH_DEFAULT_TYPES(NodeType, EdgeType, ...) \
    using _fg_internal_assumed_graph_type = _FG_VA_OR_( \
        _FG_REMOVE_PARENS_FROM_TYPE_(__VA_ARGS__) ::add_node_type<NodeType>::add_edge_type<EdgeType>, \
        _FG_ALGORITHM_AUTOCOMPLETE_GRAPHPARAMETER_TYPE(NodeType, EdgeType), \
        __VA_OPT__(, true) \
    ); \
    \
    template<int index> \
    using par = fg::detail::get_t<0, T...>; \
    template<int index, typename node_t = NodeType, typename edge_t = EdgeType> \
    using _fg_internal_graph = fg::Graph<FG_AUTOCOMPLETE(\
        par<index>,\
        _fg_internal_assumed_graph_type\
    ), node_t, edge_t>; \
    using Graph = _fg_internal_graph<0>;\
    \
    template<int index, typename node_t = NodeType, typename edge_t = EdgeType> \
    using _fg_internal_node_object = _fg_internal_graph<index, node_t, edge_t>::Node; \
    using NodeObj = _fg_internal_node_object<0>; \
    using NodeObj2 = std::conditional_t<sizeof...(T) >= 2, _fg_internal_node_object<1>, fg::EmptyType>; \
    using NodeObj3 = std::conditional_t<sizeof...(T) >= 3, _fg_internal_node_object<2>, fg::EmptyType>; \
    using NodeObj4 = std::conditional_t<sizeof...(T) >= 4, _fg_internal_node_object<3>, fg::EmptyType>; \
    using NodeObj5 = std::conditional_t<sizeof...(T) >= 5, _fg_internal_node_object<4>, fg::EmptyType>; \
    using NodeObj6 = std::conditional_t<sizeof...(T) >= 6, _fg_internal_node_object<5>, fg::EmptyType>; \
    using NodeObj7 = std::conditional_t<sizeof...(T) >= 7, _fg_internal_node_object<6>, fg::EmptyType>; \
    using NodeObj8 = std::conditional_t<sizeof...(T) >= 8, _fg_internal_node_object<7>, fg::EmptyType>; \
    using NodeObj9 = std::conditional_t<sizeof...(T) >= 9, _fg_internal_node_object<8>, fg::EmptyType>; \
    template<typename GraphT> \
    using NodeObjOfGraph = typename GraphT::GraphParameters::template NodeInterpreter<NodeType, EdgeType>; \
    \
    template<int index, typename node_t = NodeType, typename edge_t = EdgeType> \
    using _fg_internal_edge_object = _fg_internal_graph<index, node_t, edge_t>::Edge; \
    using EdgeObj = _fg_internal_edge_object<0>; \
    using EdgeObj2 = _fg_internal_edge_object<1>; \
    using EdgeObj3 = _fg_internal_edge_object<2>; \
    using EdgeObj4 = _fg_internal_edge_object<3>; \
    using EdgeObj5 = _fg_internal_edge_object<4>; \
    using EdgeObj6 = _fg_internal_edge_object<5>; \
    using EdgeObj7 = _fg_internal_edge_object<6>; \
    using EdgeObj8 = _fg_internal_edge_object<7>; \
    using EdgeObj9 = _fg_internal_edge_object<8>; \
    template<typename Graph> \
    using EdgeObjOfGraph = typename Graph::GraphParameters::template Edgeinterpreter<NodeType, EdgeType>; \
    \
    template<int index, typename node_t = NodeType, typename edge_t = EdgeType> \
    using _fg_internal_node = _fg_internal_graph<index, node_t, edge_t>::NodeIndex; \
    using Node = _fg_internal_node<0>; \
    using Node2 = _fg_internal_node<1>; \
    using Node3 = _fg_internal_node<2>; \
    using Node4 = _fg_internal_node<3>; \
    using Node5 = _fg_internal_node<4>; \
    using Node6 = _fg_internal_node<5>; \
    using Node7 = _fg_internal_node<6>; \
    using Node8 = _fg_internal_node<7>; \
    using Node9 = _fg_internal_node<8>; \
    template<typename Graph> \
    using NodeOfGraph = typename Graph::GraphParameters::NodeIndex; \
    \
    template<int index, typename node_t = NodeType, typename edge_t = EdgeType> \
    using _fg_internal_edge = _fg_internal_graph<index, node_t, edge_t>::EdgeIndex; \
    using Edge = _fg_internal_edge<0>; \
    using Edge2 = _fg_internal_edge<1>; \
    using Edge3 = _fg_internal_edge<2>; \
    using Edge4 = _fg_internal_edge<3>; \
    using Edge5 = _fg_internal_edge<4>; \
    using Edge6 = _fg_internal_edge<5>; \
    using Edge7 = _fg_internal_edge<6>; \
    using Edge8 = _fg_internal_edge<7>; \
    using Edge9 = _fg_internal_edge<8>; \
    template<typename Graph> \
    using EdgeOfGraph = typename Graph::GraphParameters::EdgeIndex; 

#define NodeObjOf(g) NodeObjOfGraph<decltype(g)>
#define EdgeObjOf(g) EdgeObjOfGraph<decltype(g)>
#define NodeOf(g) NodeOfGraph<decltype(g)>
#define EdgeOf(g) EdgeOfGraph<decltype(g)>

#define FG_INIT_ALGORITHM_CLASS FG_INIT_ALGORITHM_CLASS_WITH_DEFAULT_TYPES(fg::NoneType, fg::NoneType)
#endif