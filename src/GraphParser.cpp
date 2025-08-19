#include "GraphParser.h"
#include <string>
#include <vector>
#include <iostream>

using namespace fg::io;

GraphData fg::io::read_gml(std::string path) {
    GraphData g = { 0, 0, {} };

    auto input = std::ifstream(path);
    
    std::string line;
    while(getline(input, line)) {
        if(line.find("node [") != std::string::npos) {
            g.n++;
            while(getline(input, line) && line.find("]") == std::string::npos); // read until ]
        } else if(line.find("edge [") != std::string::npos) {
            g.m++;
            uint u = 0, v = 0;
            while(getline(input, line) && line.find("]") == std::string::npos) {
                auto source_find = line.find("source");
                auto target_find = line.find("target");
                if(source_find != std::string::npos) {
                    // remove preceding text
                    line.erase(0, source_find + 7);
                    u = std::stoi(line);
                } else if(target_find != std::string::npos) {
                    // remove preceding text
                    line.erase(0, target_find + 7);
                    v = std::stoi(line);
                }
            }
            g.edges.emplace_back(u, v);
        }
    }
    
    input.close();

    return g;
}