#include "Graph.h"
#include <iostream>
#include <iomanip>
#include <queue>
using namespace std;

Graph::Graph(int vertices, bool isDirected)
{
    numVertices = vertices;
    numEdges = 0;
    directed = isDirected;
    adjList.resize(vertices);
}

bool Graph::addEdge(int source, int destination)
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;
    if (source == destination)
        return false;
    for (int w : adjList[source])
        if (w == destination)
            return false;

    adjList[source].push_back(destination);
    if (!directed)
        adjList[destination].push_back(source);
    numEdges++;
    return true;
}

int Graph::outDegree(int v) const
{
    if (v < 0 || v >= numVertices)
        return 0;
    return (int)adjList[v].size();
}

int Graph::inDegree(int v) const
{
    if (v < 0 || v >= numVertices)
        return 0;

    int count = 0;
    for (int u = 0; u < numVertices; u++)
        for (int w : adjList[u])
            if (w == v)
                count++;
    return count;
}

vector<vector<int>> Graph::toMatrix() const
{
    vector<vector<int>> m(numVertices, vector<int>(numVertices, 0));
    for (int u = 0; u < numVertices; u++)
        for (int v : adjList[u])
            m[u][v] = 1;
    return m;
}

bool Graph::hasEdge(int source, int destination) const
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;

    for (int w : adjList[source])
        if (w == destination)
            return true;
    return false;
}

bool Graph::cycleFromDirected(int v, vector<bool>& visited,
    vector<bool>& onStack) const
{
    visited[v] = true;
    onStack[v] = true;

    for (int w : adjList[v]) {
        if (onStack[w])
            return true;
        if (!visited[w] && cycleFromDirected(w, visited, onStack))
            return true;
    }

    onStack[v] = false;
    return false;
}

bool Graph::hasCycle() const
{
    vector<bool> visited(numVertices, false);
    vector<bool> onStack(numVertices, false);

    for (int v = 0; v < numVertices; v++)
        if (!visited[v] && cycleFromDirected(v, visited, onStack))
            return true;
    return false;
}

bool Graph::isDAG() const
{
    return directed && !hasCycle();
}

bool Graph::cycleFromUndirected(int v, int parent,
    vector<bool>& visited) const
{
    visited[v] = true;

    for (int w : adjList[v]) {
        if (w == parent)
            continue;
        if (visited[w])
            return true;
        if (cycleFromUndirected(w, v, visited))
            return true;
    }
    return false;
}

bool Graph::hasCycleUndirected() const
{
    vector<bool> visited(numVertices, false);

    for (int v = 0; v < numVertices; v++)
        if (!visited[v] && cycleFromUndirected(v, -1, visited))
            return true;
    return false;
}

bool Graph::topologicalSort(vector<int>& order) const
{
    order.clear();
    if (!directed)
        return false;

    vector<int> in(numVertices, 0);
    for (int u = 0; u < numVertices; u++)
        for (int v : adjList[u])
            in[v]++;

    queue<int> ready;
    for (int v = 0; v < numVertices; v++)
        if (in[v] == 0)
            ready.push(v);

    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();
        order.push_back(u);

        for (int v : adjList[u]) {
            in[v]--;
            if (in[v] == 0)
                ready.push(v);
        }
    }

    return (int)order.size() == numVertices;
}

bool Graph::removeEdge(int source, int destination)
{
    if (!hasEdge(source, destination))
        return false;

    adjList[source].remove(destination);
    if (!directed)
        adjList[destination].remove(source);
    numEdges--;
    return true;
}

int Graph::vertexCount() const
{
    return numVertices;
}

int Graph::edgeCount() const
{
    return numEdges;
}

bool Graph::isDirected() const
{
    return directed;
}

void Graph::display() const
{
    for (int v = 0; v < numVertices; v++) {
        cout << setw(4) << v << ":";
        for (int w : adjList[v])
            cout << " " << w;
        cout << endl;
    }
}

void Graph::printDegrees() const
{
    cout << "  vertex  out  in  out+in" << endl;
    for (int v = 0; v < numVertices; v++) {
        int out = outDegree(v);
        int in = inDegree(v);
        cout << setw(8) << v << setw(5) << out << setw(4) << in
            << setw(8) << out + in << endl;
    }
}

void Graph::printMatrix() const
{
    vector<vector<int>> m = toMatrix();
    cout << "     ";
    for (int v = 0; v < numVertices; v++)
        cout << setw(3) << v;
    cout << endl;
    for (int u = 0; u < numVertices; u++) {
        cout << setw(4) << u << ":";
        for (int v = 0; v < numVertices; v++) {
            bool inside = u < (int)m.size() && v < (int)m[u].size();
            cout << setw(3) << (inside ? m[u][v] : 0);
        }
        cout << endl;
    }
}
