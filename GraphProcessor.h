#pragma once
#include <vector>
#include <string>

using AdjacencyList = std::vector<std::vector<int>>;

class GraphProcessor {
    AdjacencyList graph;
    int numVertices = 0;
public:
    void LoadFromFile(const std::string& filename);
    AdjacencyList FindSpanningTree() const;
    void SaveToFile(const std::string& filename, const AdjacencyList& mst) const;
};