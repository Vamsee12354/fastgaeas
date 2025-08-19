#include "common.h"
#include <fstream>
#include <vector>

namespace fg::io {
    using GraphData = struct GraphData {
        uint n, m;
        std::vector<UIntPair> edges;
    };

    GraphData read_gml(std::string);

    std::ostream& operator<<(std::ostream&, UIntPair&);
    std::ostream& operator<<(std::ostream&, std::vector<UIntPair>&);
} 
