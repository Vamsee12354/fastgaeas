#include <assert.h>
#include <iostream>

#include "Graph.h"
#include "GraphParser.h"
#include "dfs.h"

// default to what was earlier known as "semi-consecutive layout", i.e. access nodes directly and edges indirectly
#if !defined(FG_VAC) || FG_VAC < 0 || FG_VAC > 1
#define FG_VAC fg::V_DIRECT
#endif
#if !defined(FG_EAC) || FG_EAC < 0 || FG_EAC > 2
#define FG_EAC fg::E_INDIRECT
#endif

std::ostream& operator<<(std::ostream& out, std::vector<fg::NodeIndex> vec) {
    out << "[";
    for(std::size_t i = 0; i < vec.size() - 1; i++) {
        out << vec[i] << ", ";
    }
    if(vec.size() > 0) {
        out << vec[vec.size() - 1];
    }
    out << "]";

    return out;
}

int main(int argc, char** argv) {
    if(argc == 2) {
        auto [n, m, e] = fg::io::read_gml(argv[1]);
        assert(e.size() == m);

        
        using node_types      = fg::TypeList<fg::node_dfs_data>;
        using edge_types      = fg::TypeList<fg::edge_dfs_data>;
        using GraphParameters = fg::GraphTypeDescriptor<
            static_cast<fg::EdgeAccess>(FG_EAC),
            static_cast<fg::NodeAccess>(FG_VAC),
            node_types, edge_types
        >;


        auto   g          = fg::GraphDataStructure<GraphParameters>(n, m, e);
        auto   dfs        = fg::WDfs(g);
        double weight_sum = 0;
        auto   dfsTree    = dfs(&weight_sum);
        dfs.check_certificate(dfsTree, dfsTree);
    } else {
        std::cout << "Usage: " << argv[0] << " [/path/to/graph.gml]" << std::endl;
        exit(1);
    }

    return 0;
}
