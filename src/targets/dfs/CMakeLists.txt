add_executable(fastgraph_dfs "${fastgraph_sources};src/targets/dfs/dfs.cpp")
target_link_libraries(fastgraph_dfs igraph::igraph)

add_executable(leda_dfs "${fastgraph_sources};src/targets/dfs/leda_dfs.cpp")
target_link_libraries(leda_dfs igraph::igraph leda X11 Xft)

add_executable(ogdf_dfs "${fastgraph_sources};src/targets/dfs/ogdf_dfs.cpp")
target_include_directories(ogdf_dfs PUBLIC "${OGDF_INCLUDE_DIRS}")
target_link_libraries(ogdf_dfs igraph::igraph OGDF)

add_executable(bgl_dfs "${fastgraph_sources};src/targets/dfs/bgl_dfs.cpp")
target_link_libraries(bgl_dfs igraph::igraph Boost::boost)

add_executable(igraph_dfs "${fastgraph_sources};src/targets/dfs/igraph_dfs.cpp")
target_link_libraries(igraph_dfs igraph::igraph)

add_executable(c_dfs "include/c/graph.h;include/c/stack.h;include/c/utility.h;src/c/graph.c;src/c/stack.c;src/targets/dfs/c_dfs.c")
target_link_libraries(c_dfs igraph::igraph)

add_custom_target(dfs)
add_dependencies(dfs leda_dfs fastgraph_dfs ogdf_dfs bgl_dfs igraph_dfs c_dfs)