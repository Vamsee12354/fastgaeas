cmake_minimum_required(VERSION 3.20)
project(fastgraph C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_C_STANDARD 23)

set(OPT_FLAG "2" CACHE STRING "Optimization level. Valid values: 0, 1, 2, 3, fast, g, s. z. Default: 2")
set(ARCH_FLAG "native" CACHE STRING "Architecture to compile for. Valid values: many. Default: native")
set(TUNE_FLAG "native" CACHE STRING "Architecture to tune for. Valid values: many. Default: native")
set(NODE_ACCESS "0" CACHE STRING "Access type for nodes. Valid values: 0 (direct), 1 (indirect). Default: 0 (direct)")
set(EDGE_ACCESS "2" CACHE STRING "Access type for edges. Valid values: 0 (direct), 1 (half-indirect), 2 (indirect). Default: 2 (indirect)")

set(CMAKE_CXX_FLAGS "-frecord-gcc-switches -flto -march=${ARCH_FLAG} -mtune=${TUNE_FLAG} -DFG_VAC=${NODE_ACCESS} -DFG_EAC=${EDGE_ACCESS} -fdiagnostics-color=always -fno-common -Wall -Wextra -Wconversion -Wpedantic -Wstrict-aliasing=1 -Winit-self -Wfloat-equal -Wundef -Wshadow -Wpointer-arith -Wcast-align -Wstrict-prototypes -Wstrict-overflow=5 -Wwrite-strings -Wswitch-default -pedantic-errors")
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -gdwarf -DFG_NO_INLINE_ALGORITHM -DFG_DEBUG -Wall")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O${OPT_FLAG} -Wall -Wno-invalid-offsetof -gdwarf -DFG_NO_INLINE_ALGORITHM")
set(CMAKE_CXX_FLAGS_RELEASE "-O${OPT_FLAG} -Wall -Wno-invalid-offsetof")

set(CMAKE_C_FLAGS "-march=${ARCH_FLAG} -mtune=${TUNE_FLAG} -DFG_VAC=${NODE_ACCESS} -DFG_EAC=${EDGE_ACCESS}")
set(CMAKE_C_FLAGS_DEBUG "-O0 -gdwarf-5 -DFG_NO_INLINE_ALGORITHM")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-O${OPT_FLAG} -Wall -Wno-invalid-offsetof -gdwarf -DFG_NO_INLINE_ALGORITHM")
set(CMAKE_C_FLAGS_RELEASE "-O${OPT_FLAG} -Wall -Wno-invalid-offsetof")

option(DFS_ITERATIVE "Whether to use the iterative implementation for the dfs numbering")
if(DFS_ITERATIVE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DDFS_ITERATIVE")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DDFS_ITERATIVE")
endif()
option(FAST_MATH "Whether to use -ffast-math")
if(FAST_MATH)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -ffast-math")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ffast-math")
endif()

# this file can be used for environment-specific configuration 
include("cmake.local" OPTIONAL)

find_package(igraph)
find_package(OGDF)
find_package(Boost CONFIG) # see CMake Policy CMP0167

include_directories(fastgraph PUBLIC "include")
# include_directories(fastgraph PUBLIC "${OGDF_INCLUDE_DIRS}")
# TODO include leda somehow


file(GLOB_RECURSE fastgraph_headers include/*.h)
file(GLOB_RECURSE fastgraph_sources src/*.cpp)
list(FILTER fastgraph_sources EXCLUDE REGEX ".*main.cpp")
list(FILTER fastgraph_sources EXCLUDE REGEX ".*runtime.cpp")
list(FILTER fastgraph_sources EXCLUDE REGEX ".*random_run.cpp")
list(FILTER fastgraph_sources EXCLUDE REGEX ".*scc.cpp")
list(FILTER fastgraph_sources EXCLUDE REGEX "src/targets/.*.cpp")
set(fastgraph_sources "${fastgraph_sources};${fastgraph_headers}")

# add_executable(fastgraph "${fastgraph_sources};src/main.cpp")
# target_include_directories(fastgraph PUBLIC "${OGDF_INCLUDE_DIRS}")
# target_link_libraries(fastgraph OGDF)

include("src/targets/dfs/CMakeLists.txt")
include("src/targets/scc/CMakeLists.txt")

include_directories(fastgraph PUBLIC "include")


