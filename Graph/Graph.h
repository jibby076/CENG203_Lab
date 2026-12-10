#pragma once
#include <vector>
#include <list>

class Graph
{
private:
    int  numVertices;
    int  numEdges;
    bool directed;
    std::vector<std::list<int>> adjList;

    bool cycleFromDirected(int v, std::vector<bool>& visited,
        std::vector<bool>& onStack) const;
    bool cycleFromUndirected(int v, int parent,
        std::vector<bool>& visited) const;

public:
    Graph(int vertices, bool isDirected = true);

    bool addEdge(int source, int destination);

    int  outDegree(int v) const;
    int  inDegree(int v) const;

    std::vector<std::vector<int>> toMatrix() const;
    bool hasEdge(int source, int destination) const;

    bool hasCycle() const;
    bool isDAG() const;
    bool hasCycleUndirected() const;

    bool topologicalSort(std::vector<int>& order) const;
    bool removeEdge(int source, int destination);

    int  vertexCount() const;
    int  edgeCount() const;
    bool isDirected() const;
    void display() const;
    void printDegrees() const;
    void printMatrix() const;
};
