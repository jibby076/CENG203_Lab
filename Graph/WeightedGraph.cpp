#include "WeightedGraph.h"
#include <iostream>
#include <iomanip>
#include <queue>                    // std::queue and std::priority_queue
#include <functional>               // std::greater: makes a MIN-heap
#include <algorithm>                // std::reverse
using namespace std;

WeightedGraph::WeightedGraph(int vertices, bool isDirected)
{
    numVertices = vertices;
    numEdges = 0;
    directed = isDirected;
    adjList.resize(vertices);       // one empty list per vertex
}

// ============================ Q1 ============================
PathResult WeightedGraph::bfs(int source) const
{
    PathResult result = emptyResult();
    if (source < 0 || source >= numVertices)
        return result;

    queue<int> q;
    result.dist[source] = 0;
    q.push(source);
    result.pushes++;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        result.order.push_back(u);

        for (const Edge& e : adjList[u]) {
            if (result.dist[e.to] == INF) {
                result.dist[e.to] = result.dist[u] + 1;
                result.parent[e.to] = u;
                q.push(e.to);
                result.pushes++;
            }
        }
    }

    return result;
}

// ============================ Q2 ============================
vector<int> WeightedGraph::pathTo(const PathResult& result,
                                  int destination) const
{
    vector<int> path;
    if (destination < 0 || destination >= numVertices)
        return path;
    if (result.dist[destination] == INF)
        return path;

    for (int v = destination; v != -1; v = result.parent[v])
        path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// ============================ Q3 ============================
int WeightedGraph::countComponents() const
{
    vector<bool> seen(numVertices, false);
    int components = 0;

    for (int start = 0; start < numVertices; start++) {
        if (seen[start])
            continue;
        components++;
        PathResult r = bfs(start);
        for (int v : r.order)
            seen[v] = true;
    }

    return components;
}

// ============================ Q4 ============================
int WeightedGraph::pathCost(const vector<int>& path) const
{
    if (path.empty())
        return INF;

    int total = 0;
    for (int i = 0; i + 1 < (int)path.size(); i++) {
        int w = 0;
        if (!getWeight(path[i], path[i + 1], w))
            return INF;
        total += w;
    }
    return total;
}

// ============================ Q5 ============================
// (distance, vertex): pairs are compared by the distance first
typedef pair<int, int> Entry;

PathResult WeightedGraph::dijkstra(int source, int stopAt) const
{
    PathResult result = emptyResult();
    if (source < 0 || source >= numVertices)
        return result;

    // MIN-heap: greater<> puts the SMALLEST entry on top
    priority_queue<Entry, vector<Entry>, greater<Entry>> heap;
    vector<bool> finished(numVertices, false);

    result.dist[source] = 0;
    heap.push(Entry(0, source));
    result.pushes++;

    while (!heap.empty()) {
        Entry top = heap.top();
        heap.pop();
        int u = top.second;

        if (finished[u])
            continue;
        finished[u] = true;
        result.order.push_back(u);
        if (u == stopAt)
            break;

        for (const Edge& e : adjList[u]) {
            int v = e.to;
            int viaU = result.dist[u] + e.weight;
            if (!finished[v] && viaU < result.dist[v]) {
                result.dist[v] = viaU;
                result.parent[v] = u;
                heap.push(Entry(viaU, v));
                result.pushes++;
            }
        }
    }

    return result;
}

// ============================ Q7 ============================
bool WeightedGraph::hasNegativeWeight() const
{
    for (int u = 0; u < numVertices; u++) {
        for (const Edge& e : adjList[u]) {
            if (e.weight < 0)
                return true;
        }
    }
    return false;
}

// ============================ given ============================
bool WeightedGraph::addEdge(int source, int destination, int weight)
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;               // no such vertex
    if (source == destination)
        return false;               // no loops
    int old = 0;
    if (getWeight(source, destination, old))
        return false;               // the edge is already there
    adjList[source].push_back({ destination, weight });
    if (!directed)
        adjList[destination].push_back({ source, weight }); // and back
    numEdges++;
    return true;
}

bool WeightedGraph::getWeight(int source, int destination,
                              int& weight) const
{
    if (source < 0 || source >= numVertices)
        return false;
    for (const Edge& e : adjList[source]) {
        if (e.to == destination) {
            weight = e.weight;
            return true;
        }
    }
    return false;                   // no edge source -> destination
}

int WeightedGraph::vertexCount() const
{
    return numVertices;
}

int WeightedGraph::edgeCount() const
{
    return numEdges;
}

void WeightedGraph::display() const
{
    for (int u = 0; u < numVertices; u++) {
        cout << setw(4) << u << ":";
        for (const Edge& e : adjList[u])
            cout << " " << e.to << "(" << e.weight << ")";
        cout << endl;
    }
}

PathResult WeightedGraph::emptyResult() const
{
    PathResult result;
    result.dist.assign(numVertices, INF);       // nothing is reached yet
    result.parent.assign(numVertices, -1);      // nobody has a parent
    result.pushes = 0;
    return result;
}
