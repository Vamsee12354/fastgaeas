add_executable(fastgraph_scc "${fastgraph_sources};src/targets/scc/scc.cpp")
target_link_libraries(fastgraph_scc igraph::igraph)

add_executable(leda_scc "${fastgraph_sources};src/targets/scc/leda_scc.cpp")
target_link_libraries(leda_scc igraph::igraph leda X11 Xft)

add_executable(ogdf_scc "${fastgraph_sources};src/targets/scc/ogdf_scc.cpp")
target_include_directories(ogdf_scc PUBLIC "${OGDF_INCLUDE_DIRS}")
target_link_libraries(ogdf_scc igraph::igraph OGDF)

add_executable(bgl_scc "${fastgraph_sources};src/targets/scc/bgl_scc.cpp")
target_link_libraries(bgl_scc igraph::igraph Boost::boost)

add_executable(igraph_scc "${fastgraph_sources};src/targets/scc/igraph_scc.cpp")
target_link_libraries(igraph_scc igraph::igraph)

add_executable(c_scc "include/c/graph.h;include/c/stack.h;include/c/utility.h;src/c/graph_d.c;src/c/stack.c;src/targets/scc/c_scc.c")
target_link_libraries(c_scc igraph::igraph)

add_custom_target(scc)
add_dependencies(scc fastgraph_scc leda_scc ogdf_scc bgl_scc igraph_scc c_scc)