#include "pch.h"
#include "GraphProcessor.h"
#include <fstream>
#include <sstream>
#include <queue>
#include <stdexcept>
#include <algorithm>

void GraphProcessor::LoadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Could not open file");

    std::string line;
    if (!std::getline(file, line)) throw std::runtime_error("File is empty");

    numVertices = std::stoi(line);
    graph.assign(numVertices, std::vector<int>());

    int linesRead = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        if (linesRead >= numVertices) {
            throw std::runtime_error("Error: more vertex definitions than declared");
        }

        std::stringstream ss(line);
        int vertexIndex;
        ss >> vertexIndex;

        if (vertexIndex < 0 || vertexIndex >= numVertices) {
            throw std::runtime_error("Vertex index " + std::to_string(vertexIndex) + " is out of range");
        }

        int v;
        while (ss >> v) {
            if (v < 0 || v >= numVertices) {
                throw std::runtime_error("Vertex " + std::to_string(vertexIndex) + " references invalid neighbor " + std::to_string(v));
            }
            graph[vertexIndex].push_back(v);
        }
        linesRead++;
    }

    if (linesRead < numVertices) {
        throw std::runtime_error("Error: fewer vertex definitions than declared (expected " + std::to_string(numVertices) + ", found " + std::to_string(linesRead) + ")");
    }
}



AdjacencyList GraphProcessor::FindSpanningTree() const {
    if (numVertices == 0) return {};

    AdjacencyList mst(numVertices);
    std::vector<bool> visited(numVertices, false);
    std::queue<int> q;

    q.push(0);
    visited[0] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (const auto& v : graph[u]) {
            if (!visited[v]) {
                visited[v] = true;
                mst[u].push_back(v);
                mst[v].push_back(u);
                q.push(v);
            }
        }
    }
    return mst;
}

void GraphProcessor::SaveToFile(const std::string& filename, const AdjacencyList& mst) const {
    std::ofstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Error writing of file");

    file << mst.size() << "\n";
    for (size_t i = 0; i < mst.size(); ++i) {
        file << i;
        for (const auto& neighbor : mst[i]) {
            file << " " << neighbor;
        }
        file << "\n";
    }
}

